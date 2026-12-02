#include "common.h"
#include "game/script.h"

typedef ScrVal Val;

extern ScriptMgr *script_event_sbss_00201FA4;

void ScrCmd_GetArg0(ScriptCmd *arg0) {
    Script_GetArgPtr(arg0, 0);
}

void ScrCmd_Nop(void) {}

void ScrCmd_GetVar(ScriptCmd *a0) {
    ScrVar *e = &enemy_script_sbss_00201FA8->vars[a0->args[0].v.i];
    s32 t = e->type;
    Val *d = Script_GetArgPtr(a0, 2);

    switch (t) {
    case 0:
        d->c = e->v.c;
        break;
    case 1:
        d->uc = e->v.uc;
        break;
    case 2:
        d->s = e->v.s;
        break;
    case 3:
        d->us = e->v.us;
        break;
    case 4:
        d->i = e->v.i;
        break;
    case 5:
        d->u = e->v.u;
        break;
    case 6:
        d->f = e->v.f;
        break;
    }
}

void ScrCmd_SetVar(ScriptCmd *a) {
    ScrVar *e = &enemy_script_sbss_00201FA8->vars[a->args[0].v.uc];

    e->type = a->args[1].v.i;
    switch (e->type) {
    case 0:
        e->v.i = a->args[2].v.c;
        break;
    case 1:
        e->v.i = a->args[2].v.uc;
        break;
    case 2:
        e->v.i = a->args[2].v.s;
        break;
    case 3:
        e->v.i = a->args[2].v.us;
        break;
    case 4:
        e->v.i = a->args[2].v.i;
        break;
    case 5:
        e->v.i = a->args[2].v.u;
        break;
    case 6:
        e->v.f = a->args[2].v.f;
        break;
    }
}

void ScrCmd_ResetAllSlots(void) {
    s32 i;

    for (i = 0; i < (s32)script_event_sbss_00201FA4->count; i++) {
        script_event_sbss_00201FA4->slots[i].event = 0;
    }
}

void ScrCmd_NopB(void) {}

void ScrCmd_NopC(void) {}

void ScrCmd_SendEvent(ScriptCmd *arg0) {
    Script_SendEventImpl(script_event_sbss_00201FA4, arg0->args[0].v.i, 0);
}

void ScrCmd_NopD(void) {}

void ScrCmd_NopE(void) {}

s32 matrix_from_data_001F21B0[0x64] = { (s32)ScrCmd_NopE, (s32)ScrCmd_NopD, (s32)ScrCmd_NopD,
    (s32)ScrCmd_NopC, (s32)ScrCmd_NopB, (s32)ScrCmd_ResetAllSlots, (s32)ScrCmd_SendEvent,
    (s32)ScrCmd_NopD, (s32)ScrCmd_SetVar, (s32)ScrCmd_GetVar, (s32)ScrCmd_Nop, (s32)ScrCmd_GetArg0,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE };
