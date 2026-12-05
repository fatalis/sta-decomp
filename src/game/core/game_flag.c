#include "game/save.h"
#include "game/core.h"

u32 Rand_Range(s32 max) {
    return Rand_Next() % (u32)(max + 1);
}

void GameFlag_GetWordWrap(u8 map_id, u8 bit, u16 unused) {
    MapState_GetWord(map_id, (u8)bit >> 5);
}

u16 GameFlag_GetHalf(s32 map_id, u8 bit) {
    u16 half;

    if (bit & 0x10) {
        half = (u32)MapState_GetWord((u8)map_id, bit >> 5) >> 16;
    } else {
        half = MapState_GetWord((u8)map_id, bit >> 5);
    }

    return half;
}

void GameFlag_SetBit(u8 map_id, u8 bit) {
    s32 bit_no = bit & 0xFF;
    s32 word = bit_no >> 5;
    s32 map_no = map_id & 0xFF;
    u32 bits = MapState_GetWord(map_no, word);

    bits |= 1 << (bit_no & 0x1F);
    MapState_SetWord(map_no, word, bits);
}

s32 GameFlag_TestBit(u8 map_id, u8 bit) {
    return (MapState_GetWord(map_id, bit >> 5) & (1 << (bit & 0x1F))) != 0;
}
