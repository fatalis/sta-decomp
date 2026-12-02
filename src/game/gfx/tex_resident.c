#include "game/texture.h"
#include "game/core.h"
#include "game/gfx_types.h"
#include "game/gfx.h"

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
    tex_resident_sbss_00202018 = 0;
    slot = &tex_slots[idx];
    slot->kind = 3;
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
    tex_resident_sbss_00202018 = 0;
    return &tex_slots[idx];
}

s32 tex_resident_sbss_00202018;
