#include "common.h"
#include "game/script.h"

void ScrCmd_GetArg0(ScriptCmd *cmd) {
    Script_GetArgPtr(cmd, 0);
}

void ScrCmd_Nop(ScriptCmd *cmd) {}

void ScrCmd_GetVar(ScriptCmd *cmd) {
    ScrVar *var = &script_cur_slot->vars[cmd->args[0].v.i];
    s32 type = var->type;
    ScrVal *dst = Script_GetArgPtr(cmd, 2);

    switch (type) {
    case 0:
        dst->c = var->v.c;
        break;
    case 1:
        dst->uc = var->v.uc;
        break;
    case 2:
        dst->s = var->v.s;
        break;
    case 3:
        dst->us = var->v.us;
        break;
    case 4:
        dst->i = var->v.i;
        break;
    case 5:
        dst->u = var->v.u;
        break;
    case 6:
        dst->f = var->v.f;
        break;
    }
}

void ScrCmd_SetVar(ScriptCmd *cmd) {
    ScrVar *var = &script_cur_slot->vars[cmd->args[0].v.uc];

    var->type = cmd->args[1].v.i;
    switch (var->type) {
    case 0:
        var->v.i = cmd->args[2].v.c;
        break;
    case 1:
        var->v.i = cmd->args[2].v.uc;
        break;
    case 2:
        var->v.i = cmd->args[2].v.s;
        break;
    case 3:
        var->v.i = cmd->args[2].v.us;
        break;
    case 4:
        var->v.i = cmd->args[2].v.i;
        break;
    case 5:
        var->v.i = cmd->args[2].v.u;
        break;
    case 6:
        var->v.f = cmd->args[2].v.f;
        break;
    }
}

void ScrCmd_ResetAllSlots(ScriptCmd *cmd) {
    s32 i;

    for (i = 0; i < (s32)script_cur_mgr->count; i++) {
        script_cur_mgr->slots[i].event = 0;
    }
}

void ScrCmd_NopB(ScriptCmd *cmd) {}

void ScrCmd_NopC(ScriptCmd *cmd) {}

void ScrCmd_SendEvent(ScriptCmd *cmd) {
    Script_SendEventImpl(script_cur_mgr, cmd->args[0].v.i, 0);
}

void ScrCmd_NopD(ScriptCmd *cmd) {}

void ScrCmd_NopE(ScriptCmd *cmd) {}

ScriptOpFn scr_cmd_table[0x64] = { ScrCmd_NopE, ScrCmd_NopD, ScrCmd_NopD, ScrCmd_NopC, ScrCmd_NopB,
    ScrCmd_ResetAllSlots, ScrCmd_SendEvent, ScrCmd_NopD, ScrCmd_SetVar, ScrCmd_GetVar, ScrCmd_Nop,
    ScrCmd_GetArg0, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE,
    ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE,
    ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE,
    ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE,
    ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE,
    ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE,
    ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE,
    ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE,
    ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE,
    ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE,
    ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE,
    ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE,
    ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE, ScrCmd_NopE };
