#include "game/texture.h"
#include "sdk/string.h"
#include "game/gfx.h"

/* Not in gfx.h: this unit passes an s16 untouched, texture.c an s32. */
s16 Vram_ReleaseBlock(s16);

void Vram_Init(s32 base, s32 size) {
    s32 i;
    s16 j;
    s16 k;

    memset(&tex_mgr, 0, sizeof(tex_mgr));
    tex_mgr.vram_base = (base + 0x1F) & ~0x1F;
    tex_mgr.vram_size = (size + 0x1F) & ~0x1F;
    memset(tex_archives, 0, sizeof(tex_archives));
    memset(tex_slots, 0, sizeof(tex_slots));
    for (i = 0xFF; i >= 0; i--) {
        tex_slots[i].block = -1;
    }

    memset(vram_blocks, 0, sizeof(vram_blocks));
    tex_mgr.used_count = 0;
    tex_mgr.used_head = -1;
    tex_mgr.free_count = 0x100;
    tex_mgr.chain_count = 0;
    tex_mgr.chain_head = -1;
    tex_mgr.hole_count = 0;
    tex_mgr.hole_head = -1;
    tex_mgr.busy_head = -1;
    tex_mgr.busy_count = 0;
    tex_mgr.free_head = 0;
    for (j = 0; j < 0x100; j++) {
        tex_slots[j].next = j + 1;
        tex_slots[j].prev = j - 1;
    }

    tex_slots[0xFF].next = 0;
    tex_slots[0].prev = 0xFF;
    tex_mgr.spare_count = 0x100;
    tex_mgr.spare_head = 0;
    for (k = 0; k < 0x100; k++) {
        vram_blocks[k].next = k + 1;
        vram_blocks[k].prev = k - 1;
    }

    vram_blocks[0xFF].next = 0;
    vram_blocks[0].prev = 0xFF;
    tex_mgr.spare_count--;
    if (vram_blocks[0].next == 0) {
        tex_mgr.spare_head = -1;
    } else {
        vram_blocks[vram_blocks[0].next].prev = vram_blocks[0].prev;
        vram_blocks[vram_blocks[0].prev].next = vram_blocks[0].next;
        if (tex_mgr.spare_head == 0) {
            tex_mgr.spare_head = vram_blocks[0].next;
        }
    }

    tex_mgr.chain_count++;
    if (tex_mgr.chain_head == -1) {
        tex_mgr.chain_head = 0;
        vram_blocks[0].next = 0;
        vram_blocks[0].prev = 0;
    } else {
        vram_blocks[0].next = tex_mgr.chain_head;
        vram_blocks[0].prev = vram_blocks[tex_mgr.chain_head].prev;
        vram_blocks[vram_blocks[0].next].prev = 0;
        vram_blocks[vram_blocks[0].prev].next = 0;
        tex_mgr.chain_head = 0;
    }

    tex_mgr.hole_count++;
    if (tex_mgr.hole_head == -1) {
        tex_mgr.hole_head = 0;
        vram_blocks[0].ring_next = 0;
        vram_blocks[0].ring_prev = 0;
    } else {
        vram_blocks[0].ring_next = tex_mgr.hole_head;
        vram_blocks[0].ring_prev = vram_blocks[tex_mgr.hole_head].ring_prev;
        vram_blocks[vram_blocks[0].ring_next].ring_prev = 0;
        vram_blocks[vram_blocks[0].ring_prev].ring_next = 0;
        tex_mgr.hole_head = 0;
    }

    tex_mgr.binds = 0;
    tex_mgr.uploads = 0;
    vram_blocks[0].off = tex_mgr.vram_base;
    vram_blocks[0].size = tex_mgr.vram_size;
    for (k = tex_mgr.busy_head; k != -1; k = tex_mgr.busy_head) {
        vram_blocks[k].owner->block = -1;
        Vram_ReleaseBlock(k);
    }
}
