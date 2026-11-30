#include "common.h"
#include "m2c.h"
#include "game/script.h"
/* a view of ScriptSlot, not merged */
typedef struct { u8 b[0x258]; } R;
/* a view of ScriptMgr, not merged */
typedef struct { s32 id; u32 n; s32 a; s32 b; s32 x10; u8 m[0x200]; u8 k[0x80]; R r[1]; } H;
extern ScriptMgr *gScriptEventSbss_00201FA4;
extern ScriptSlot *gEnemyScriptSbss_00201FA8;
s32 Script_RunEvent_2_00166C10(ScriptMgr *o, s32 i);
s32 Script_RunAll_1_00166CC0(ScriptMgr *o);
u32 Script_SendEventImpl_1_00166DA0(ScriptMgr *arg0, s32 arg1, s32 arg2);
void Script_SendEvent_2_00166F80(s32 arg0, s32 arg1, s32 arg2);
void Script_InitContext_1_00166F90(H **arg0, s32 arg1, s32 arg2, u32 arg3);
s8 Script_Exec_2_00166170(void *, void *);
void Script_ResetSlot_1_00164F10(ScriptSlot *);
void memset(void *, s32, s32);

/* Script_RunEvent_2_00166C10 */
s32 Script_RunEvent_2_00166C10(ScriptMgr *o, s32 i) {
    ScriptMgr *save;
    ScriptSlot *save2;
    ScriptSlot *s;
    s32 r;
    save = gScriptEventSbss_00201FA4;
    save2 = gEnemyScriptSbss_00201FA8;
    gScriptEventSbss_00201FA4 = o;
    r = 0;
    if (o->slots[i].event) {
        s = &o->slots[i];
        gEnemyScriptSbss_00201FA8 = s;
        if (s->wait == 0) {
            r = Script_Exec_2_00166170(o, s);
            if (r == 0) s->event = 0;
        } else {
            s->wait--;
        }
        gEnemyScriptSbss_00201FA8 = save2;
    }
    gScriptEventSbss_00201FA4 = save;
    return r;
}

/* Script_RunAll_1_00166CC0 */

s32 Script_RunAll_1_00166CC0(ScriptMgr *o) {
    u32 i;
    ScriptMgr *save;
    ScriptSlot *save2;
    ScriptSlot *s;
    save = gScriptEventSbss_00201FA4;
    gScriptEventSbss_00201FA4 = o;
    for (i = 0; i < o->count; i++) {
        if (o->slots[i].event) {
            save2 = gEnemyScriptSbss_00201FA8;
            s = &o->slots[i];
            gEnemyScriptSbss_00201FA8 = s;
            if (s->wait == 0) {
                if (Script_Exec_2_00166170(o, s) == 0) s->event = 0;
            } else {
                s->wait--;
            }
            gEnemyScriptSbss_00201FA8 = save2;
        }
    }
    gScriptEventSbss_00201FA4 = save;
    return 0;
}

/* Script_SendEventImpl_1_00166DA0 */
u32 Script_SendEventImpl_1_00166DA0(ScriptMgr *arg0, s32 arg1, s32 arg2) {
    u32 i;
    u32 n;
    ScriptSlot *s;
    u32 j;

    i = 0;
    n = arg0->count;
    s = NULL;
    for (i = 0; i < n; i++) {
        if (arg0->slots[i].event == 0) {
            s = &arg0->slots[i];
            break;
        }
    }
    if (s == NULL && arg0 != NULL) {
        for (j = 0; j < arg0->count; j++) {
            if (arg0->slots[j].event != 0) {
                Script_ResetSlot_1_00164F10(&arg0->slots[j]);
            }
        }
    }
    s->event = arg1;
    s->owneri = arg2;
    s->label = Script_FindLabel_1_00166970(arg0, arg1 & 0xFFFF);
    s->pc = *arg0->base + s->label;
    s->stackBase = 0;
    s->stackTop = 0;
    s->wait = 0;
    s->depth = 0;
    if (s->depth != 16) {
        s->frames[s->depth].pc = s->pc - *arg0->base;
        s->frames[s->depth].label = s->label;
        s->frames[s->depth].xC = s->stackBase;
        s->frames[s->depth].xE = s->stackTop;
        s->depth++;
        s->pc = 0;
    }
    return i;
}

/* Script_SendEvent_2_00166F80 */
void Script_SendEvent_2_00166F80(s32 arg0, s32 arg1, s32 arg2) {
    Script_SendEventImpl_1_00166DA0((void *) arg0, arg1, arg2);
}

/* Script_InitContext_1_00166F90 */
void Script_InitContext_1_00166F90(H **arg0, s32 arg1, s32 arg2, u32 arg3) {
    u32 i;
    H *p = *arg0;
    p->id = -1;
    p->n = arg3;
    p->a = arg1;
    p->b = arg2;
    memset(p->m, 0, 0x200);
    memset(p->k, 0, 0x80);
    for (i = 0; i < arg3; i++) {
        memset(&p->r[i], 0, 0x258);
    }
}
