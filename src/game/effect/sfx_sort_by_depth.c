#include "game/core.h"
#include "sdk/libvu0.h"
#include "game/entity.h"

static inline void Fx_LinkSwapped(u16 left, u16 right) {
    fx_links[left].next = fx_links[right].next;
    fx_links[left].prev = right;
    fx_links[right].next = left;
}

static inline void Fx_SwapAdjacent(u16 left, u16 right) {
    if (fx_links[left].prev != 0xFFFF) {
        fx_links[fx_links[left].prev].next = right;
    }
    fx_links[right].prev = fx_links[left].prev;
    if (fx_links[right].next != 0xFFFF) {
        fx_links[fx_links[right].next].prev = left;
    }
    Fx_LinkSwapped(left, right);
}

void Sfx_SortByDepth(u16 head) {
    u16 cursor;
    s32 swapped;
    u16 left;
    u16 right;
    s32 next;
    Mtx inv_rot;
    Mtx view;
    Vec left_pos;
    Vec right_pos;

    if (head == 0xFFFF) {
        return;
    }
    Actor_BuildRotMatrix(player_sbss_002022E4, &inv_rot);
    sceVu0InversMatrix(&inv_rot, &inv_rot);
    sceVu0MulMatrix(&view, &proj_view_screen, &inv_rot);
    cursor = fx_sorted_head;
    do {
        swapped = 0;
        while ((next = fx_links[cursor].next) != 0xFFFF) {
            right = next;
            left = (u16)cursor;
            sceVu0CopyVector(&left_pos, &fx_particles[left].pos);
            sceVu0CopyVector(&right_pos, &fx_particles[right].pos);
            sceVu0ApplyMatrix(&left_pos, &view, &left_pos);
            sceVu0ApplyMatrix(&right_pos, &view, &right_pos);
            if (right_pos.z / right_pos.w < left_pos.z / left_pos.w) {
                if (fx_links[left].prev == 0xFFFF) {
                    fx_sorted_head = right;
                }
                Fx_SwapAdjacent((u16)left, (u16)right);
                swapped = 1;
            } else {
                cursor = right;
            }
        }
    } while (swapped);
}
