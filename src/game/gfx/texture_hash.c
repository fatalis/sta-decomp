#include "sdk/ctype.h"
#include "game/gfx.h"
#include "game/texture.h"

const s8 tex_magic_ttix[0x8] = "TTIX";
const s8 tex_prefix_txmi[0x10] = "TXMI";

static Texture *Tex_Lookup(u64 key, MemPoolBlock *file, s32 off);

Texture *Tex_Find(u64 hash, MemPoolBlock *file) {
    Texture *tex = Tex_Lookup(hash, file, -1);

    if (tex) {
        return tex;
    }

    return NULL;
}

Texture *Tex_FindByHash(u64 hash) {
    s32 i;
    Texture *tex = NULL;

    if (hash == (u64)-1) {
        return tex;
    }

    for (i = 0; i < 8; i++) {
        if (tex_archives[i].file != NULL &&
                (tex = Tex_Lookup(hash, tex_archives[i].file, tex_archives[i].offset)) != NULL) {
            break;
        }
    }

    return tex;
}

static inline s32 Tex_TableOffset(s32 *data) {
    StamChunk *chunk;

    if (*data == (tex_magic_ttix[0] | (tex_magic_ttix[1] << 8) | (tex_magic_ttix[2] << 16) |
                         (tex_magic_ttix[3] << 24))) {
        return 0;
    }

    chunk = Stam_FindChunk((StamChunk *)data, tex_chunk_tag);
    if (chunk != NULL) {
        return (sptr)Stam_GetChunkData(chunk) - (sptr)data;
    }

    return -1;
}

/* Texture.next of each texture, as an array of its own: Tex_Lookup only matches through a
   second symbol. */
/* tex_slots[i].next as an s16 array indexed i * 24 (config/linker_syms.txt). */
extern s16 tex_slots_next[];

#define TEX_SLOT_NEXT(idx) (sizeof(uptr) == 4 ? tex_slots_next[(idx) * 24] : tex_slots[idx].next)

static inline void Tex_LinkUsed(s16 idx) {
    s16 head;

    tex_mgr.used_count++;
    head = tex_mgr.used_head;
    if (head == -1) {
        tex_mgr.used_head = idx;
        TEX_SLOT_NEXT(idx) = idx;
        tex_slots[idx].prev = idx;
    } else {
        TEX_SLOT_NEXT(idx) = head;
        tex_slots[idx].prev = tex_slots[head].prev;
        tex_slots[TEX_SLOT_NEXT(idx)].prev = idx;
        TEX_SLOT_NEXT(tex_slots[idx].prev) = idx;
        tex_mgr.used_head = idx;
    }
}

static inline Texture *Tex_TakeFree(s16 idx) {
    s16 *next;
    Texture *tex;

    tex = &tex_slots[idx];
    tex_mgr.free_count--;
    next = &TEX_SLOT_NEXT(idx);
    if (idx == *next) {
        tex_mgr.free_head = -1;
    } else {
        tex_slots[*next].prev = tex_slots[idx].prev;
        TEX_SLOT_NEXT(tex_slots[idx].prev) = *next;
        if (tex_mgr.free_head == idx) {
            tex_mgr.free_head = *next;
        }
    }

    return tex;
}

static Texture *Tex_Lookup(u64 key, MemPoolBlock *file, s32 off) {
    TtixEntry *entries;
    TtixTable *table;
    u32 i;
    Texture *tex;
    s32 idx;
    s32 anim_id;
    union {
        u64 d;
        struct {
            s32 w;
            u8 c[4];
        } s;
    } name;

    if (off == -1) {
        off = Tex_TableOffset((s32 *)file->addr);
    }

    if (off == -1) {
        return 0;
    }

    table = (TtixTable *)(file->addr + off);
    entries = table->entries;
    for (i = 0; i < table->count; i++) {
        if (key == entries[i].hash) {
            break;
        }
    }

    name.d = key;
    if (name.s.w == (tex_prefix_txmi[0] | (tex_prefix_txmi[1] << 8) | (tex_prefix_txmi[2] << 16) |
                            (tex_prefix_txmi[3] << 24)) &&
            name.s.c[0] == 'X') {
        anim_id = (name.s.c[1] - '0') * 100 + (name.s.c[2] - '0') * 10;
        anim_id += name.s.c[3] - '0';
        tex = TexAnim_GetFrame(anim_id);
    } else {
        entries = &entries[i];
        if (i != table->count) {
            if (entries->refs) {
                entries->refs++;
                tex = (Texture *)(uptr)entries->tex;
            } else {
                idx = tex_mgr.free_head;
                tex = Tex_TakeFree(idx);
                Tex_LinkUsed(idx);
                tex->file = file;
                tex->offset = off;
                tex->index = i;
                tex->kind = 1;
                Tex_SetTex0(tex, table, entries);
                entries->refs++;
            }
        } else {
            return 0;
        }
    }

    return tex;
}

u64 Tex_HashName(const char *s) {
    u64 h = 0;
    const u8 *p = (const u8 *)s;

    while (*p) {
        p++;
    }

    p--;
    while (*p) {
        h = ((h << 8) | (h >> 56)) ^ toupper(*p);
        if (p == (const u8 *)s) {
            break;
        }

        p--;
    }

    return h;
}

void Tex_ReleaseList(MemPoolBlock *file) {
    s32 i;

    if (!file) {
        return;
    }

    for (i = 0; i < 8; i++) {
        if (tex_archives[i].file == file) {
            tex_archives[i].file = NULL;

            return;
        }
    }
}

static inline s32 Tex_TableOffsetB(s32 *data) {
    StamChunk *chunk;

    if (*data == (tex_magic_ttix[0] | (tex_magic_ttix[1] << 8) | (tex_magic_ttix[2] << 16) |
                         (tex_magic_ttix[3] << 24))) {
        return 0;
    }

    chunk = Stam_FindChunk((StamChunk *)data, tex_chunk_tag);
    if (chunk != NULL) {
        return (sptr)Stam_GetChunkData(chunk) - (sptr)data;
    }

    return -1;
}

void Tex_RegisterTtix(MemPoolBlock *file) {
    s32 off;
    s32 i;

    off = Tex_TableOffsetB((s32 *)file->addr);
    if (off != -1) {
        for (i = 0; i < 8; i++) {
            if (tex_archives[i].file == NULL) {
                tex_archives[i].file = file;
                tex_archives[i].offset = off;

                return;
            }
        }
    }
}

s32 tex_chunk_tag = TAG_TDIC;
/* sfx_chunk_tag (fx.h) shares this unit's .sdata so its retail address stays put. */
s32 sfx_chunk_tag = TAG_SFXM;
