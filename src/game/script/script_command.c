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
    case SCR_VAR_S8:
        dst->c = var->v.c;
        break;
    case SCR_VAR_U8:
        dst->uc = var->v.uc;
        break;
    case SCR_VAR_S16:
        dst->s = var->v.s;
        break;
    case SCR_VAR_U16:
        dst->us = var->v.us;
        break;
    case SCR_VAR_S32:
        dst->i = var->v.i;
        break;
    case SCR_VAR_U32:
        dst->u = var->v.u;
        break;
    case SCR_VAR_F32:
        dst->f = var->v.f;
        break;
    }
}

void ScrCmd_SetVar(ScriptCmd *cmd) {
    ScrVar *var = &script_cur_slot->vars[cmd->args[0].v.uc];

    var->type = cmd->args[1].v.i;
    switch (var->type) {
    case SCR_VAR_S8:
        var->v.i = cmd->args[2].v.c;
        break;
    case SCR_VAR_U8:
        var->v.i = cmd->args[2].v.uc;
        break;
    case SCR_VAR_S16:
        var->v.i = cmd->args[2].v.s;
        break;
    case SCR_VAR_U16:
        var->v.i = cmd->args[2].v.us;
        break;
    case SCR_VAR_S32:
        var->v.i = cmd->args[2].v.i;
        break;
    case SCR_VAR_U32:
        var->v.i = cmd->args[2].v.u;
        break;
    case SCR_VAR_F32:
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
