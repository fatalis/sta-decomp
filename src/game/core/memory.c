#include "common.h"
#include "game/core.h"

void Mem_LayoutRegions(s32 *unused) {
    u8 *cur = mem_heap;

    mem_regions.base[0] = cur;
    cur += mem_regions.size[0];
    mem_regions.base[1] = cur;
    cur += mem_regions.size[1];
    mem_regions.base[2] = cur;
    cur += mem_regions.size[2];
    mem_regions.base[3] = cur;
    cur += mem_regions.size[3];
    mem_regions.base[4] = cur;
    cur += mem_regions.size[4];
    mem_regions.base[5] = cur;
    cur += mem_regions.size[5];
    mem_regions.base[6] = cur;
}

s32 map_slot;
void *mem_heap;
