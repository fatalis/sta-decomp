#include "game/gfx.h"
#include "game/texture.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"

#ifdef __clang__
/* Vram_FreeBlock is old-style: its callers pass an int, the callee makes the s16. */
#pragma clang diagnostic ignored "-Wdeprecated-non-prototype"
#endif

/* One entry of the frame's upload queue (Tex_QueueUpload): the texture to send to VRAM, if any,
 * and the DMA tag the layer's packets continue from. */
typedef struct TexUpload {
    Texture *tex; /* 0x0 */
    struct TexUpload *next; /* 0x4 */
    DmaTag *tag; /* 0x8 */
    u8 pad_0C[4];
} TexUpload;

/* The queue of one packet layer. */
typedef struct {
    TexUpload *head;
    TexUpload *tail;
} TexUploadList;

/* A texture's VRAM footprint as Tex_CalcVramSize works it out; sizes in quadwords. */
typedef struct {
    u32 image_size; /* 0x00 mip levels included */
    u32 level0_size; /* 0x04 */
    u32 palette_size; /* 0x08 */
    u16 width; /* 0x0C */
    u16 height; /* 0x0E */
    u16 palette_width; /* 0x10 */
    u16 palette_height; /* 0x12 */
    s32 bpp; /* 0x14 */
    u8 pad_18[8];
} TexSize;

static void Tex_CalcVramSize(GsTexture0 t0, GsTexture1 t1);
void Vram_FreeBlock(); /* old-style: Vram_ReleaseBlock passes an int as is */
/* Not in gfx.h: vram_init.c passes an s16 untouched, this unit an s32. */
s16 Vram_ReleaseBlock(s32);

s32 tex_upload_flag;
TexManager tex_mgr;
Texture tex_slots[256];
VramBlock vram_blocks[256];
TtixFile tex_archives[8];
TexUpload tex_uploads[16384];
TexUploadList tex_upload_lists[3266];
u8 tex_upload_groups[64];
TexSize tex_calc_size;
u64 tex_last_queued;
s32 tex_upload_count;

void Tex_Upload(TexUpload *entry) {
    s32 level_qwc;
    s32 reloc;
    Texture *tex;
    s32 table;
    TtixEntry *ent;
    s32 dbp;
    u32 dbw;
    s32 i;
    u32 vram;
    s16 block;
    s16 head;
    u16 new_block;
    GsBitbltbuf image_bitbltbuf;
    GsBitbltbuf level_bitbltbuf;
    GsBitbltbuf palette_bitbltbuf;
    DmaTag tag;
    DmaTag *dst;

    tex = entry->tex;
    if (tex == NULL) {
        return;
    }

    if (tex->tex1.MXL != 0 && game_settings.tex_lod_k != -1) {
        tex->tex1.LCM = 1;
        tex->tex1.K = game_settings.tex_lod_k << 4;
    } else {
        tex->tex1.LCM = 0;
        tex->tex1.K = 0;
    }

    if (tex->kind == TEX_KIND_FILE) {
        if (tex->block != -1) {
            tex_mgr.binds++;
            tex_mgr.binds_total++;
            GsPkt_BeginADDirect();
            GsPkt_AddRegData(0x14, tex->tex1_word);
            GsPkt_AddRegData(6, tex->tex0_word);
            GsPkt_EndADDirect();
            block = tex->block;
            if (block != tex_mgr.busy_head) {
                tex_mgr.busy_count--;
                if (block == vram_blocks[block].ring_next) {
                    tex_mgr.busy_head = -1;
                } else {
                    vram_blocks[vram_blocks[block].ring_next].ring_prev =
                            vram_blocks[block].ring_prev;
                    vram_blocks[vram_blocks[block].ring_prev].ring_next =
                            vram_blocks[block].ring_next;
                    if (tex_mgr.busy_head == block) {
                        tex_mgr.busy_head = vram_blocks[block].ring_next;
                    }
                }

                tex_mgr.busy_count++;
                head = tex_mgr.busy_head;
                if (head == -1) {
                    tex_mgr.busy_head = block;
                    vram_blocks[block].ring_next = block;
                    vram_blocks[block].ring_prev = block;
                } else {
                    vram_blocks[block].ring_next = head;
                    vram_blocks[block].ring_prev = vram_blocks[head].ring_prev;
                    vram_blocks[vram_blocks[block].ring_next].ring_prev = block;
                    vram_blocks[vram_blocks[block].ring_prev].ring_next = block;
                    tex_mgr.busy_head = block;
                }
            }
        } else {
            new_block = Vram_AllocForTex(tex, (u32)(tex->image_size + tex->palette_size + 15) >> 4);
            tex->block = new_block;
            vram = vram_blocks[new_block].off;
            table = (sptr)tex->file->addr + tex->offset;
            ent = (TtixEntry *)(tex->index * sizeof(TtixEntry) +
                                ((sptr)tex->file->addr + tex->offset) + 0x10);
            reloc = tex->file->dest - tex->file->addr;
            level_qwc = (tex->level0_size + 15) >> 4;
            dbp = vram + ((tex->palette_size + 15) >> 4);
            image_bitbltbuf = ent->image_bitbltbuf;
            GsPkt_BeginADDirect();
            image_bitbltbuf.DBP = dbp;
            dbw = image_bitbltbuf.DBW;
            GsPkt_AddRegData(0x50, image_bitbltbuf.word);
            GsPkt_EndADDirect();
            dst = GsPkt_AllocDirect(1);
            tag.s.id = 0x50000000;
            tag.s.addr = reloc + (table + ent->level_off[0]);
            tag.d[1] = 0;
            *dst = tag;
            GsPkt_Nop();
            for (i = 0; ent->level_off[i + 1] != 0; i++) {
                dbp += level_qwc;
                level_qwc >>= 2;
                if (level_qwc == 0) {
                    level_qwc = 1;
                }

                dbw >>= 1;
                if (dbw == 0) {
                    dbw = 1;
                }

                level_bitbltbuf = ent->image_bitbltbuf;
                GsPkt_BeginADDirect();
                level_bitbltbuf.DBP = dbp;
                level_bitbltbuf.DBW = dbw;
                GsPkt_AddRegData(0x50, level_bitbltbuf.word);
                GsPkt_EndADDirect();
                dst = GsPkt_AllocDirect(1);
                tag.s.id = 0x50000000;
                tag.s.addr = reloc + (table + ent->level_off[i + 1]);
                tag.d[1] = 0;
                *dst = tag;
                GsPkt_Nop();
            }

            if (ent->palette_off != 0) {
                palette_bitbltbuf = ent->palette_bitbltbuf;
                GsPkt_BeginADDirect();
                palette_bitbltbuf.DBP = vram;
                GsPkt_AddRegData(0x50, palette_bitbltbuf.word);
                GsPkt_EndADDirect();
                dst = GsPkt_AllocDirect(1);
                tag.s.id = 0x50000000;
                tag.s.addr = reloc + (table + ent->palette_off);
                tag.d[1] = 0;
                *dst = tag;
                GsPkt_Nop();
            }

            GsPkt_BeginADDirect();
            GsPkt_AddRegData(0x14, tex->tex1_word);
            tex->tex0.TBP0 = vram + ((tex->palette_size + 15) >> 4);
            tex->tex0.CBP = vram;
            if (ent->palette_off != 0) {
                tex->tex0.CLD = 2;
                GsPkt_AddRegData(6, tex->tex0_word);
                tex->tex0.CLD = 4;
            } else {
                tex->tex0.CLD = 0;
                GsPkt_AddRegData(6, tex->tex0_word);
            }

            GsPkt_EndADDirect();
            tex_mgr.binds++;
            tex_mgr.binds_total++;
            tex_mgr.uploads++;
            tex_mgr.uploads_total++;
        }
    }

    GsPkt_PushTag(entry->tag);
}

void Tex_UploadQueued(void) {
    u32 i;
    u32 j;
    TexUpload *entry;

    GsPkt_CloseChain();
    for (i = 0; i < 51; i++) {
        if (tex_upload_groups[i] != 0) {
            for (j = i * 64; j < i * 64 + 64; j++) {
                entry = tex_upload_lists[j].head;
                while (entry != NULL) {
                    Tex_Upload(entry);
                    entry = entry->next;
                }
            }
        }
    }
}

void Tex_QueueUpload(Texture *tex) {
    u32 layer = GsPkt_GetLayerCount();
    u64 key = (u64)(u8 *)tex + ((u64)layer << 32);
    TexUpload *entry;
    TexUpload **tail;
    TexUploadList *list;
    DmaTag *dst;
    DmaTag tag;

    if (tex_last_queued != key) {
        tex_last_queued = key;
        list = &tex_upload_lists[layer];
        tail = &list->tail;
        entry = &tex_uploads[tex_upload_count];
        tex_upload_groups[layer >> 6] = 1;
        GsPkt_CloseChain();
        dst = GsPkt_Alloc(1);
        tag.q = 0;
        tag.d[0] = 0x10000000;
        *dst = tag;
        entry->tex = tex;
        entry->tag = dst;
        if (*tail) {
            (*tail)->next = entry;
        }

        *tail = entry;
        if (list->head == 0) {
            list->head = entry;
        }

        tex_upload_count++;
    }
}

void Tex_SetTex0(Texture *tex, TtixTable *tbl, TtixEntry *ent) {
    tex->tex0 = ent->tex0;
    tex->tex1 = ent->tex1;
    Tex_CalcVramSize(tex->tex0, tex->tex1);
    if (ent->palette_off == 0) {
        tex_calc_size.palette_size = 0;
    }

    tex->image_size = tex_calc_size.image_size;
    tex->level0_size = tex_calc_size.level0_size;
    tex->palette_size = tex_calc_size.palette_size;
    ent->tex = (u32)(uptr)tex;
    ent->image_bitbltbuf.DBW = tex_calc_size.width >> 6;
    if (ent->image_bitbltbuf.DBW <= 0) {
        ent->image_bitbltbuf.DBW = 1;
    }

    if (tex->tex0.PSM == 0x13 || tex->tex0.PSM == 0x14) {
        if (ent->image_bitbltbuf.DBW < 2) {
            ent->image_bitbltbuf.DBW = 2;
        }
    }

    tex->tex0.TBW = tex_calc_size.width >> 6;
    if (tex->tex0.TBW == 0) {
        tex->tex0.TBW = 1;
    }

    if (tex->tex0.PSM == 0x13 || tex->tex0.PSM == 0x14) {
        if (tex->tex0.TBW < 2) {
            tex->tex0.TBW = 2;
        }
    }
}

static void Tex_CalcVramSize(GsTexture0 t0, GsTexture1 t1) {
    u32 size;
    u32 levels;

    tex_calc_size.height = t0.TH;
    tex_calc_size.height = 1 << tex_calc_size.height;
    tex_calc_size.width = 1 << t0.TW;
    switch (t0.PSM) {
    case 0:
    case 0x30:
        tex_calc_size.bpp = 32;
        break;
    case 1:
    case 0x31:
        tex_calc_size.bpp = 24;
        break;
    case 2:
    case 0xA:
    case 0x32:
    case 0x3A:
        tex_calc_size.bpp = 16;
        break;
    case 0x13:
        tex_calc_size.bpp = 8;
        break;
    case 0x1B:
    case 0x14:
        tex_calc_size.bpp = 4;
        break;
    case 0x24:
    case 0x2C:
        break;
    }

    tex_calc_size.level0_size =
            (tex_calc_size.bpp * (tex_calc_size.width * tex_calc_size.height) / 8 + 15) / 16;
    size = tex_calc_size.level0_size;
    tex_calc_size.image_size = size;
    if (t1.MXL != 0) {
        levels = t1.MXL;
        while (levels--) {
            size >>= 2;
            tex_calc_size.image_size += size;
        }
    }

    if (tex_calc_size.bpp == 4) {
        if (t0.CPSM == 0) {
            tex_calc_size.palette_size = 4;
        } else {
            tex_calc_size.palette_size = 2;
        }

        tex_calc_size.palette_width = 8;
        tex_calc_size.palette_height = 2;
    } else if (tex_calc_size.bpp == 8) {
        if (t0.CPSM == 0) {
            tex_calc_size.palette_size = 0x40;
        } else {
            tex_calc_size.palette_size = 0x20;
        }

        tex_calc_size.palette_width = 16;
        tex_calc_size.palette_height = 16;
    } else {
        tex_calc_size.palette_size = 0;
        tex_calc_size.palette_width = 0;
        tex_calc_size.palette_height = 0;
    }
}

void Vram_Reset(void) {
    s32 block;

    tex_mgr.binds = 0;
    tex_mgr.uploads = 0;
    block = tex_mgr.busy_head;
    if (block != -1) {
        do {
            vram_blocks[block].owner->block = -1;
            Vram_ReleaseBlock(block);
        } while ((block = tex_mgr.busy_head) != -1);
    }
}

void Tex_UploadQueuedWrap(void) {
    tex_mgr.unk_30 = 0;
    tex_mgr.last_bind = 0;
    Tex_UploadQueued();
}

void Tex_BeginFrame(void) {
    tex_mgr.last_bind = 0;
    tex_mgr.unk_30 = 1;
    FlushCache(0);
    Dma_SprInit();
    Dma_SprClear(tex_upload_lists, sizeof(tex_upload_lists));
    Dma_SprClear(tex_uploads, sizeof(tex_uploads));
    tex_upload_count = 0;
    tex_last_queued = 0;
    memset(tex_upload_groups, 0, 0x33);
}

void Tex_FlushAll(void) {
    Tex_QueueUpload(NULL);
    GsPkt_CloseChain();
}

void Tex_Bind(Texture *tex) {
    if (!tex) {
        return;
    }

    if (tex->kind == TEX_KIND_RESIDENT) {
        tex_mgr.binds++;
        tex_mgr.binds_total++;
        GsPkt_BeginAD();
        GsPkt_SetReg(0x14, tex->tex1_word);
        GsPkt_SetReg(6, tex->tex0_word);
        GsPkt_EndAD();
        tex_last_queued = 0;
        tex_mgr.last_bind = 1;
    } else {
        tex_mgr.last_bind = 2;
        Tex_QueueUpload(tex);
    }
}

void Tex_BindFlush(Texture *tex) {
    Tex_Bind(tex);
    GsPkt_CloseChain();
}

u16 Vram_AllocForTex(Texture *tex, u16 qwc) {
    u16 size;
    s32 block;
    s16 first;
    s16 freed;
    s16 cur;
    s32 rec;
    s16 head;

    size = (qwc + 0x1F) & ~0x1F;
    block = tex_mgr.hole_head;
    first = block;
    if (first != -1) {
        do {
            if (!(vram_blocks[block].size < size)) {
                goto found;
            }

            block = vram_blocks[block].ring_next;
        } while (block != first);
    }

    block = tex_mgr.busy_head;
    if (block != -1) {
        do {
            cur = block;
            block = vram_blocks[block].ring_prev;
            if ((vram_blocks[block].owner->kind) != TEX_KIND_RESIDENT) {
                freed = Vram_ReleaseBlock((s16)block);
                block = vram_blocks[cur].ring_prev;
                if (size < vram_blocks[freed].size) {
                    block = freed;
                    goto found;
                }
            }

            if (tex_mgr.busy_head == -1) {
                break;
            }
        } while (block != tex_mgr.busy_head ||
                 (vram_blocks[block].owner->kind) != TEX_KIND_RESIDENT);
    }

found:
    rec = tex_mgr.spare_head;
    tex_mgr.spare_count--;
    if (rec == vram_blocks[rec].next) {
        tex_mgr.spare_head = -1;
    } else {
        vram_blocks[vram_blocks[rec].next].prev = vram_blocks[rec].prev;
        vram_blocks[vram_blocks[rec].prev].next = vram_blocks[rec].next;
        if (tex_mgr.spare_head == rec) {
            tex_mgr.spare_head = vram_blocks[rec].next;
        }
    }

    tex_mgr.chain_count++;
    head = tex_mgr.chain_head;
    if (head == -1) {
        tex_mgr.chain_head = rec;
        vram_blocks[rec].next = rec;
        vram_blocks[rec].prev = rec;
    } else {
        vram_blocks[rec].next = block;
        vram_blocks[rec].prev = vram_blocks[block].prev;
        vram_blocks[vram_blocks[rec].next].prev = rec;
        vram_blocks[vram_blocks[rec].prev].next = rec;
        if (head == block) {
            tex_mgr.chain_head = rec;
        }
    }

    vram_blocks[rec].off = vram_blocks[block].off;
    vram_blocks[rec].size = size;
    vram_blocks[block].off += size;
    vram_blocks[block].size -= size;
    tex_mgr.busy_count++;
    head = tex_mgr.busy_head;
    if (head == -1) {
        tex_mgr.busy_head = rec;
        vram_blocks[rec].ring_next = rec;
        vram_blocks[rec].ring_prev = rec;
    } else {
        vram_blocks[rec].ring_next = head;
        vram_blocks[rec].ring_prev = vram_blocks[head].ring_prev;
        vram_blocks[vram_blocks[rec].ring_next].ring_prev = rec;
        vram_blocks[vram_blocks[rec].ring_prev].ring_next = rec;
        tex_mgr.busy_head = rec;
    }

    vram_blocks[rec].owner = tex;

    return rec;
}

static inline Texture *Vram_BlockOwner(s16 block) {
    return vram_blocks[block].owner;
}

static inline void Vram_BlockGrow(s16 dst, s16 src) {
    vram_blocks[dst].size += vram_blocks[src].size;
}

/* Releases a block: takes it off the used list, then merges it with a free
 * neighbour (prev, next or both) or puts it on the free list; returns the
 * block that now holds its space. */
s16 Vram_ReleaseBlock(s32 block_in) {
    s16 block;
    u32 self;
    Texture *owner;
    s32 prev_blk;
    Texture *prev_owner;
    s16 head;

    block = block_in;
    self = block_in;
    owner = Vram_BlockOwner(block);
    tex_mgr.busy_count--;
    if (block == vram_blocks[block].ring_next) {
        tex_mgr.busy_head = -1;
    } else {
        vram_blocks[vram_blocks[block].ring_next].ring_prev = vram_blocks[block].ring_prev;
        vram_blocks[vram_blocks[block].ring_prev].ring_next = vram_blocks[block].ring_next;
        if (tex_mgr.busy_head == block) {
            tex_mgr.busy_head = vram_blocks[block].ring_next;
        }
    }

    prev_blk = vram_blocks[block].prev;
    prev_owner = Vram_BlockOwner(prev_blk);
    if ((prev_owner != NULL || prev_blk == 0) &&
            (Vram_BlockOwner(vram_blocks[block].next) != NULL ||
                    block == vram_blocks[block].next)) {
        tex_mgr.hole_count++;
        head = tex_mgr.hole_head;
        if (head == -1) {
            tex_mgr.hole_head = self;
            vram_blocks[block].ring_next = self;
            vram_blocks[block].ring_prev = self;
        } else {
            vram_blocks[block].ring_next = head;
            vram_blocks[block].ring_prev = vram_blocks[head].ring_prev;
            vram_blocks[vram_blocks[block].ring_next].ring_prev = self;
            vram_blocks[vram_blocks[block].ring_prev].ring_next = self;
            tex_mgr.hole_head = self;
        }

        vram_blocks[block].owner = NULL;
        block = self;
    } else if (prev_owner == NULL && prev_blk != 0 &&
               Vram_BlockOwner(vram_blocks[block].next) == NULL &&
               block != vram_blocks[block].next) {
        vram_blocks[vram_blocks[block].next].off -= vram_blocks[block].size;
        vram_blocks[vram_blocks[block].next].size += vram_blocks[block].size;
        vram_blocks[vram_blocks[block].next].off -= vram_blocks[prev_blk].size;
        vram_blocks[vram_blocks[block].next].size += vram_blocks[prev_blk].size;
        block = vram_blocks[block].next;
        Vram_FreeBlock(prev_blk);
        Vram_FreeBlock(self);
    } else if (prev_owner == NULL && prev_blk != 0) {
        Vram_BlockGrow(prev_blk, block);
        /* the successor is read through a byte offset: retail recomputes this
         * address here instead of reusing the one `prev_blk` was read from */
        block = *(s16 *)((char *)&vram_blocks->prev + block * 16);
        Vram_FreeBlock(self);
    } else if (Vram_BlockOwner(vram_blocks[block].next) == NULL &&
               block != vram_blocks[block].next) {
        vram_blocks[vram_blocks[block].next].off -= vram_blocks[block].size;
        vram_blocks[vram_blocks[block].next].size += vram_blocks[block].size;
        block = vram_blocks[block].next;
        Vram_FreeBlock(self);
    }

    owner->block = -1;

    return block;
}

/* An old-style definition: its callers pass an int with no sign extension
 * (no prototype), and the s16 is made here. */
void Vram_FreeBlock(i) s16 i;
{
    if (vram_blocks[i].owner == NULL) {
        tex_mgr.hole_count--;
        if (i == vram_blocks[i].ring_next) {
            tex_mgr.hole_head = -1;
        } else {
            vram_blocks[vram_blocks[i].ring_next].ring_prev = vram_blocks[i].ring_prev;
            vram_blocks[vram_blocks[i].ring_prev].ring_next = vram_blocks[i].ring_next;
            if (tex_mgr.hole_head == i) {
                tex_mgr.hole_head = vram_blocks[i].ring_next;
            }
        }
    }

    tex_mgr.chain_count--;
    if (i == vram_blocks[i].next) {
        tex_mgr.chain_head = -1;
    } else {
        vram_blocks[vram_blocks[i].next].prev = vram_blocks[i].prev;
        vram_blocks[vram_blocks[i].prev].next = vram_blocks[i].next;
        if (tex_mgr.chain_head == i) {
            tex_mgr.chain_head = vram_blocks[i].next;
        }
    }

    tex_mgr.spare_count++;
    if (tex_mgr.spare_head == -1) {
        tex_mgr.spare_head = i;
        vram_blocks[i].next = i;
        vram_blocks[i].prev = i;
    } else {
        vram_blocks[i].next = tex_mgr.spare_head;
        vram_blocks[i].prev = vram_blocks[tex_mgr.spare_head].prev;
        vram_blocks[vram_blocks[i].next].prev = i;
        vram_blocks[vram_blocks[i].prev].next = i;
        tex_mgr.spare_head = i;
    }

    vram_blocks[i].owner = NULL;
}

s16 Tex_Release(Texture *tex) {
    s16 idx = tex - tex_slots;
    TtixEntry *ent;

    if (tex->kind == TEX_KIND_FILE) {
        {
            u32 off = tex->index * sizeof(TtixEntry);

            ent = (TtixEntry *)(off + (sptr)(tex->file->addr + tex->offset) + 0x10);
        }
        ent->refs--;
        if (ent->refs > 0) {
            return ent->refs;
        }
    }

    tex_mgr.used_count--;
    if (idx == tex_slots[idx].next) {
        tex_mgr.used_head = -1;
    } else {
        tex_slots[tex_slots[idx].next].prev = tex_slots[idx].prev;
        tex_slots[tex_slots[idx].prev].next = tex_slots[idx].next;
        if (tex_mgr.used_head == idx) {
            tex_mgr.used_head = tex_slots[idx].next;
        }
    }

    tex_mgr.free_count++;
    if (tex_mgr.free_head == -1) {
        tex_mgr.free_head = idx;
        tex_slots[idx].next = idx;
        tex_slots[idx].prev = idx;
    } else {
        tex_slots[idx].next = tex_mgr.free_head;
        tex_slots[idx].prev = tex_slots[tex_mgr.free_head].prev;
        tex_slots[tex_slots[idx].next].prev = idx;
        tex_slots[tex_slots[idx].prev].next = idx;
    }

    tex->kind = TEX_KIND_NONE;
    if (tex->block != -1) {
        Vram_ReleaseBlock(tex->block);
    }

    return 0;
}

Texture *Tex_Resident(u16 size, const GsTexture0 *tex0, const GsTexture1 *tex1) {
    s16 idx;
    Texture *slot;
    u16 block;

    idx = tex_mgr.free_head;
    size = (size + 0x1F) & ~0x1F;
    tex_mgr.free_count--;
    if (idx == tex_slots[idx].next) {
        tex_mgr.free_head = -1;
    } else {
        tex_slots[tex_slots[idx].next].prev = tex_slots[idx].prev;
        tex_slots[tex_slots[idx].prev].next = tex_slots[idx].next;
        if (tex_mgr.free_head == idx) {
            tex_mgr.free_head = tex_slots[idx].next;
        }
    }

    tex_mgr.used_count++;
    if (tex_mgr.used_head == -1) {
        tex_mgr.used_head = idx;
        tex_slots[idx].next = idx;
        tex_slots[idx].prev = idx;
    } else {
        tex_slots[idx].next = tex_mgr.used_head;
        tex_slots[idx].prev = tex_slots[tex_mgr.used_head].prev;
        tex_slots[tex_slots[idx].next].prev = idx;
        tex_slots[tex_slots[idx].prev].next = idx;
        tex_mgr.used_head = idx;
    }

    tex_upload_flag = 0;
    slot = &tex_slots[idx];
    slot->kind = TEX_KIND_RESIDENT;
    tex_slots[idx].image_size = size << 4;
    tex_slots[idx].palette_size = 0;
    tex_slots[idx].size = size << 4;
    block = Vram_AllocForTex(
            slot, (u32)(tex_slots[idx].image_size + tex_slots[idx].palette_size + 15) >> 4);
    tex_slots[idx].block = block;
    tex_slots[idx].vram_base = vram_blocks[block].off;
    if (tex0) {
        slot->tex0 = *tex0;
    }

    if (tex1) {
        tex_slots[idx].tex1 = *tex1;
    }

    tex_slots[idx].tex0.TBP0 = tex_slots[idx].vram_base;
    tex_slots[idx].tex0.CBP = tex_slots[idx].vram_base;
    tex_upload_flag = 0;

    return &tex_slots[idx];
}
