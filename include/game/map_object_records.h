#ifndef GAME_MAP_OBJECT_RECORDS_H
#define GAME_MAP_OBJECT_RECORDS_H

#include "common.h"
#include "game/mdl.h"

typedef struct {
    u8 pad0[0x18];
    u16 nodeIndex;
    u16 id;
    u8 pad1C[0xC];
    s16 itemId;
    u8 pad2A[6];
} MapObjEntry;

typedef struct {
    u16 id;
    u8 pad2[2];
    u16 type;
    u16 alternateNodeIndex;
    u8 pad8[0xA];
    Flags8 flags;
    u8 pad13;
    u16 threshold;
    u8 resistance[6];
    u8 pad1C[0x24];
} MapObjNode;

typedef struct {
    Mtx transform;
    MdlInst **model;
    MdlInst **alternateModel;
    u8 pad48[8];
    union {
        u8 b;
        Bits8 f;
        struct { u8 value : 2; } status;
    } flags;
    struct { u8 b0 : 1; u8 value : 2; } flags51;
    Flags8 flags52;
    u8 pad53[9];
    f32 timer;
    u8 pad60[0x20];
} MapObjState;

typedef struct {
    u8 pad0[4];
    u32 count;
    u8 *motionIds;
    u8 padC[4];
} MapObjAnimationMap;

/* An actor to place. */
typedef struct {
    u8 x0[0x1A];
    u16 target;             /* 0x1A */
    u8 x1C[6];
    u16 width, height;      /* 0x22 on screen */
    u8 x26[7];
    s8 partModel;           /* 0x2D */
    u8 x2E[0x26];
} MapSpawn;

typedef struct {
    s32 id;
    u8 pad4[0xC];
    Vec offset;
    u8 pad20[0x4E];
    u16 entryCount;
    u8 pad70[0x1C];
    s16 x8C, x8E;
    u8 x90[0xA8];
    MapObjEntry *entries;
    MapSpawn *spawns;       /* 0x13C Actor.unk4AC indexes it */
    u8 x140[0x14];
    s32 *x154;
    s8 *x158;
    u8 x15C[0x14];
    MapObjNode *nodes;
    u8 pad174[0xC];
    MapObjState *states;
    u8 pad184[4];
    s8 *x188;
    u8 x18C[8];
    MapObjAnimationMap *animations;
    u8 x198[0x40];
    Bits8 x1D8;
} MapObjArea;

#endif
