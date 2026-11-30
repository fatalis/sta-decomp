#include "game/ee.h"
#include "game/ee_types.h"
typedef struct { u8 pad0[4]; u32 x4; } Obj;
extern CreditsState gCreditsLoadBss_004BC2F0;
extern s64 gSaveSystemStepBss_004BC360[];
s32 Credits_Step_0_001E3CA0(void) {
    CreditsNode *n;

    if (((CreditsNode *)gCreditsLoadBss_004BC2F0.x18) != 0 && ((Obj *)gCreditsLoadBss_004BC2F0.x8) != 0 && ((Obj *)gCreditsLoadBss_004BC2F0.x8)->x4 >= (u32)gCreditsLoadBss_004BC2F0.x4) {
        gSaveSystemStepBss_004BC360[0] = 0;
        n = ((CreditsNode **)gSaveSystemStepBss_004BC360)[-0x58/4];
        goto check;
    loop:
        n->update(n);
        if (n->skipDraw == 0) n->draw(n);
        n = n->next;
    check:
        if (n != 0) goto loop;
        gCreditsLoadBss_004BC2F0.x0 += gCreditsLoadBss_004BC2F0.x4;        return ((Obj *)gCreditsLoadBss_004BC2F0.x8)->x4 < (u32)gCreditsLoadBss_004BC2F0.x0;
    }
    return -1;
}

