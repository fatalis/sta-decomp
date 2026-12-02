#include "common.h"
#include "game/core.h"

void Mem_LayoutRegions(s32 *unused0) {
    u8 *v = mem_heap;

    mem_regions.base[0] = v;
    v += mem_regions.size[0];
    mem_regions.base[1] = v;
    v += mem_regions.size[1];
    mem_regions.base[2] = v;
    v += mem_regions.size[2];
    mem_regions.base[3] = v;
    v += mem_regions.size[3];
    mem_regions.base[4] = v;
    v += mem_regions.size[4];
    mem_regions.base[5] = v;
    v += mem_regions.size[5];
    mem_regions.base[6] = v;
}

s32 map_slot;
void *mem_heap;
