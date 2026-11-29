#include "actor.h"
#include "game/data.h"

typedef struct { u16 prev, next, sibling; } SfxLink;
typedef struct { Vec position; u8 pad10[0x110]; } SfxInstance;

extern SfxLink *gSfxSystemSbss_00201FD4;
extern SfxInstance *gSfxSystemSbss_00201FC0;
extern Mtx D_002229D0;
void Actor_BuildRotMatrix_0_00146600(Actor *, Mtx *);
void sceVu0InversMatrix(Mtx *, Mtx *);
void sceVu0MulMatrix(Mtx *, Mtx *, Mtx *);
void sceVu0CopyVector(Vec *, Vec *);
void sceVu0ApplyMatrix(Vec *, Mtx *, Vec *);

static inline void finishSwap(u16 left, u16 right) {
    gSfxSystemSbss_00201FD4[left].next = gSfxSystemSbss_00201FD4[right].next;
    gSfxSystemSbss_00201FD4[left].prev = right;
    gSfxSystemSbss_00201FD4[right].next = left;
}

static inline void swapAdjacent(u16 left, u16 right) {
    if (gSfxSystemSbss_00201FD4[left].prev != 0xFFFF) {
        gSfxSystemSbss_00201FD4[gSfxSystemSbss_00201FD4[left].prev].next = right;
    }
    gSfxSystemSbss_00201FD4[right].prev = gSfxSystemSbss_00201FD4[left].prev;
    if (gSfxSystemSbss_00201FD4[right].next != 0xFFFF) {
        gSfxSystemSbss_00201FD4[gSfxSystemSbss_00201FD4[right].next].prev = left;
    }
    finishSwap(left, right);
}

void Sfx_SortByDepth_0_001679E0(u16 id) {
    u16 cursor;
    s32 swapped;
    u16 left;
    u16 right;
    s32 next;
    Mtx inverseRotation;
    Mtx transform;
    Vec leftPosition;
    Vec rightPosition;

    if (id == 0xFFFF) return;
    Actor_BuildRotMatrix_0_00146600(gPlayerSbss_002022E4, &inverseRotation);
    sceVu0InversMatrix(&inverseRotation, &inverseRotation);
    sceVu0MulMatrix(&transform, &D_002229D0, &inverseRotation);
    cursor = gSfxAllSdata_00201CA4;
    do {
        swapped = 0;
        while ((next = gSfxSystemSbss_00201FD4[cursor].next) != 0xFFFF) {
            right = next;
            left = (u16)cursor;
            sceVu0CopyVector(&leftPosition, &gSfxSystemSbss_00201FC0[left].position);
            sceVu0CopyVector(&rightPosition, &gSfxSystemSbss_00201FC0[right].position);
            sceVu0ApplyMatrix(&leftPosition, &transform, &leftPosition);
            sceVu0ApplyMatrix(&rightPosition, &transform, &rightPosition);
            if (rightPosition.z / rightPosition.w < leftPosition.z / leftPosition.w) {
                if (gSfxSystemSbss_00201FD4[left].prev == 0xFFFF) {
                    gSfxAllSdata_00201CA4 = right;
                }
                swapAdjacent((u16)left, (u16)right);
                swapped = 1;
            } else {
                cursor = right;
            }
        }
    } while (swapped);
}
