#include "game/ee.h"
#include "game/ee_types.h"
typedef struct { u8 pad[8]; u16 n; } H;
extern CreditsState gCreditsLoadBss_004BC2F0[];
CreditsNode *Credits_AllocNode_1_001E3FD8(CreditsEntry *);

s32 Credits_Run_1_001E3EC0(void)
{
    s32 n;
    s32 i;
    CreditsEntry *e;
    CreditsNode *r;
    CreditsNode *p;

    e = (CreditsEntry *)((u8 *)((H *)gCreditsLoadBss_004BC2F0->x8) + 0x20); n = ((H *)gCreditsLoadBss_004BC2F0->x8)->n; ((CreditsEntry *)gCreditsLoadBss_004BC2F0->xC) = e;
    for (i = 0; --n != -1; i++) {
        r = Credits_AllocNode_1_001E3FD8(&e[i]);
        if (r == NULL) break;
        switch (e[i].type) {
        case 2: Credits_ParseHeader_0_001E40D0(r); break;
        case 0: case 1: Credits_BindCallbacks_1_001E4080(r); break;
        }
        if (((CreditsNode *)gCreditsLoadBss_004BC2F0->x18) == NULL) {
            ((CreditsNode *)gCreditsLoadBss_004BC2F0->x18) = r;
        } else {
            p = ((CreditsNode *)gCreditsLoadBss_004BC2F0->x18);
            while (p->next != NULL) p = p->next;
            p->next = r;
        }
    }
    if (((CreditsNode *)gCreditsLoadBss_004BC2F0->x18) == NULL) return -1; return 0;
}
