#include "game/script.h"

typedef ScrVal Val;

/* Declared top down: CodeWarrior emits .bss in reverse. */
s8 *script_local_ptrs[0x10];
ScriptSlot *script_cur_slot;
s32 script_cur_mgr;

static s8 *Script_ResolveOperand(s32 mgr, ScriptSlot *slot, ScrVar *var);

void Script_ResetSlot(ScriptSlot *slot) {
    u8 i;
    u32 depth;

    if (slot != 0 && slot->event != 0) {
        depth = slot->depthu;
        for (i = 0; i < depth; i++) {
        }
    }
}

f32 Script_GetResultF32(ScriptMgr *mgr, u8 slot, s32 idx_in) {
    u8 idx = (u8)idx_in;
    ScrVar *vars = mgr->slots[slot].vars;

    return vars[idx].v.f;
}

s8 Script_GetResultS8(ScriptMgr *mgr, u8 slot, s32 idx_in) {
    u8 idx = (u8)idx_in;
    ScrVar *vars = mgr->slots[slot].vars;

    return vars[idx].v.c;
}

s32 Script_GetResultU8(ScriptMgr *mgr, u8 slot, u8 idx) {
    ScrVar *vars = mgr->slots[slot].vars;

    return vars[idx].v.uc;
}

void Script_SetArgF32(ScriptMgr *mgr, u8 slot, s32 idx_in, f32 value) {
    u8 idx = (u8)idx_in;
    ScrVar *vars = mgr->slots[slot].vars;
    ScrVar *var = &vars[idx];

    var->type = 6;
    var->v.f = value;
}

void Script_SetArgS8(ScriptMgr *mgr, u8 slot, s32 idx_in, s32 value_in) {
    u8 idx = (u8)idx_in;
    s8 value = (s8)value_in;
    ScrVar *vars = mgr->slots[slot].vars;
    ScrVar *var = &vars[idx];

    var->type = 0;
    var->v.i = value;
}

void Script_SetArgU8(ScriptMgr *mgr, u8 slot, s32 idx_in, u32 value_in) {
    u8 idx = (u8)idx_in;
    u8 value = (u8)value_in;
    ScrVar *vars = mgr->slots[slot].vars;
    ScrVar *var = &vars[idx];

    var->type = 1;
    var->v.i = value;
}

void Script_SetArgS16(ScriptMgr *mgr, u8 slot, s32 idx_in, s32 value_in) {
    u8 idx = (u8)idx_in;
    s16 value = (s16)value_in;
    ScrVar *vars = mgr->slots[slot].vars;
    ScrVar *var = &vars[idx];

    var->type = 2;
    var->v.i = value;
}

void Script_SetArgU16(ScriptMgr *mgr, u8 slot, s32 idx_in, u16 value) {
    u8 idx = (u8)idx_in;
    ScrVar *vars = mgr->slots[slot].vars;
    ScrVar *var = &vars[idx];

    var->type = 3;
    var->v.i = value;
}

void *Script_GetArgPtr(ScriptCmd *cmd, s32 i) {
    return Script_ResolveOperand(script_cur_mgr, script_cur_slot, &cmd->args[i & 0xFF]);
}

static inline s8 *Script_TablePtr(u8 table, s32 off) {
    s8 *ptr = NULL;

    if (table < 0x40) {
        if (table >= 0x20) {
            ptr = (s8 *)(script_map_ptrs[table - 0x20] + off);
        } else if (table >= 0x10) {
            ptr = (s8 *)(script_enemy_ptrs[table - 0x10] + off);
        } else {
            ptr = (s8 *)(script_local_ptrs[table] + off);
        }
    }
    return ptr;
}

static s8 *Script_ResolveOperand(s32 mgr, ScriptSlot *slot, ScrVar *var) {
    s32 kind = (u8)var->type;
    s8 *ptr = NULL;

    switch ((s64)kind) {
    case 0x11:
        ptr = Script_TablePtr(kind, var->v.i);
        break;
    case 0x12: {
        s32 off = var->v.i;
        u32 end = ((s32)off + 7) & ~3;

        if ((u32)slot->stack_top < end) {
            slot->stack_top = end;
        }
        ptr = (s8 *)(off + (slot->stack_base + (s32)slot) + 0x158);
        break;
    }
    case 0x13:
        ptr = (s8 *)(var->v.i + mgr + 0x14);
        break;
    }
    return ptr;
}

void Script_StoreStack(ScriptMgr *mgr, ScrVar *src, ScriptSlot *slot, s32 key, s32 off) {
    u16 type = (key & 0xFFFF00) >> 8;
    u32 end = (off + 7) & ~3;
    Val *dst;

    if ((u32)slot->stack_top < end) {
        slot->stack_top = end;
    }
    dst = (Val *)(off + (slot->stack_base + (s32)slot) + 0x158);
    switch (type) {
    case 0:
        dst->c = src->v.c;
        break;
    case 1:
        dst->uc = src->v.uc;
        break;
    case 2:
        dst->s = src->v.s;
        break;
    case 3:
        dst->us = src->v.us;
        break;
    case 4:
        dst->i = src->v.i;
        break;
    case 5:
        dst->u = src->v.u;
        break;
    case 6:
        dst->f = src->v.f;
        break;
    }
}

void Script_StoreGlobal(void *mgr_in, ScrVar *src_in, s32 key, s32 off) {
    s32 mgr = (s32)mgr_in;
    u8 *src = (u8 *)src_in;
    u8 *dst = (u8 *)(off + mgr) + 0x14;

    switch ((u16)((key & 0xFFFF00) >> 8)) {
    case 0:
        *(s8 *)dst = *(s8 *)(src + 4);
        break;
    case 1:
        *(u8 *)dst = *(u8 *)(src + 4);
        break;
    case 2:
        *(s16 *)dst = *(s16 *)(src + 4);
        break;
    case 3:
        *(u16 *)dst = *(u16 *)(src + 4);
        break;
    case 4:
        *(s32 *)dst = *(s32 *)(src + 4);
        break;
    case 5:
        *(u32 *)dst = *(u32 *)(src + 4);
        break;
    case 6:
        *(f32 *)dst = *(f32 *)(src + 4);
        break;
    }
}

void Script_StoreTable(ScrVar *src_in, s32 key, s32 off) {
    u8 *src = (u8 *)src_in;
    u16 type;
    u8 *mgr;
    u32 i;
    u8 *dst;
    u8 *slot_ptr;
    s32 table;

    dst = 0;
    type = (key & 0xFFFF00) >> 8;
    table = key & 0xFF;
    if (table >= 0x40) {
        mgr = ((u8 *)script_cur_mgr);
        if (mgr != 0) {
            i = 0;
            if (i < *(u32 *)(mgr + 4)) {
                slot_ptr = mgr;
                do {
                    if (*(u32 *)(slot_ptr + 0x294) != 0) {
                        Script_ResetSlot(slot_ptr + 0x294);
                    }
                    slot_ptr += 0x258;
                    i++;
                } while (i < *(u32 *)(mgr + 4));
            }
        }
    } else if (table >= 0x20) {
        dst = script_map_ptrs[table - 0x20] + off;
    } else if (table >= 0x10) {
        dst = script_enemy_ptrs[table - 0x10] + off;
    } else {
        dst = script_local_ptrs[table] + off;
    }
    switch (type) {
    case 0:
        *(s8 *)dst = *(s8 *)(src + 4);
        break;
    case 1:
        *(u8 *)dst = *(u8 *)(src + 4);
        break;
    case 2:
        *(s16 *)dst = *(s16 *)(src + 4);
        break;
    case 3:
        *(u16 *)dst = *(u16 *)(src + 4);
        break;
    case 4:
        *(s32 *)dst = *(s32 *)(src + 4);
        break;
    case 5:
        *(u32 *)dst = *(u32 *)(src + 4);
        break;
    case 6:
        *(f32 *)dst = *(f32 *)(src + 4);
        break;
    }
}

void Script_LoadStack(void *mgr, ScrVar *out, ScriptSlot *slot, s32 key, s32 off) {
    u16 type;
    u8 *src;
    u32 end;

    type = (key & 0xFFFF00) >> 8;
    end = (off + 7) & ~3;
    if (slot->stack_top < end) {
        slot->stack_top = end;
    }
    src = (u8 *)(off + (slot->stack_base + (s32)slot) + 0x158);
    switch (type) {
    case 0:
        out->v.i = *(s8 *)src;
        break;
    case 1:
        out->v.i = *(u8 *)src;
        break;
    case 2:
        out->v.i = *(s16 *)src;
        break;
    case 3:
        out->v.i = *(u16 *)src;
        break;
    case 4:
        out->v.i = *(s32 *)src;
        break;
    case 5:
        out->v.u = *(u32 *)src;
        break;
    case 6:
        out->v.f = *(f32 *)src;
        break;
    }
    out->type = type;
}

void Script_LoadGlobal(u8 *mgr, ScrVar *out, s32 key, s32 off) {
    u16 type;
    u8 *src;

    src = (u8 *)(off + (s32)mgr + 0x14);
    type = (key & 0xFFFF00) >> 8;
    switch (type) {
    case 0:
        out->v.i = *(s8 *)src;
        break;
    case 1:
        out->v.i = *(u8 *)src;
        break;
    case 2:
        out->v.i = *(s16 *)src;
        break;
    case 3:
        out->v.i = *(u16 *)src;
        break;
    case 4:
        out->v.i = *(s32 *)src;
        break;
    case 5:
        out->v.u = *(u32 *)src;
        break;
    case 6:
        out->v.f = *(f32 *)src;
        break;
    }
    out->type = type;
}

void Script_LoadTable(u8 *out, s32 key, s32 off) {
    u16 type;
    u8 *mgr;
    u32 i;
    u8 *src;
    u8 *slot_ptr;
    s32 table;

    src = 0;
    type = (key & 0xFFFF00) >> 8;
    table = key & 0xFF;
    if (table >= 0x40) {
        mgr = ((u8 *)script_cur_mgr);
        if (mgr != 0) {
            i = 0;
            if (i < *(u32 *)(mgr + 4)) {
                slot_ptr = mgr;
                do {
                    if (*(u32 *)(slot_ptr + 0x294) != 0) {
                        Script_ResetSlot(slot_ptr + 0x294);
                    }
                    slot_ptr += 0x258;
                    i++;
                } while (i < *(u32 *)(mgr + 4));
            }
        }
    } else if (table >= 0x20) {
        src = script_map_ptrs[table - 0x20] + off;
    } else if (table >= 0x10) {
        src = script_enemy_ptrs[table - 0x10] + off;
    } else {
        src = script_local_ptrs[table] + off;
    }
    switch (type) {
    case 0:
        *(s32 *)(out + 4) = *(s8 *)src;
        break;
    case 1:
        *(s32 *)(out + 4) = *(u8 *)src;
        break;
    case 2:
        *(s32 *)(out + 4) = *(s16 *)src;
        break;
    case 3:
        *(s32 *)(out + 4) = *(u16 *)src;
        break;
    case 4:
        *(s32 *)(out + 4) = *(s32 *)src;
        break;
    case 5:
        *(u32 *)(out + 4) = *(u32 *)src;
        break;
    case 6:
        *(f32 *)(out + 4) = *(f32 *)src;
        break;
    }
    *(u32 *)out = type;
}

void Script_FetchOperand(void *mgr, void *slot, void *operand_in, void *out_in) {
    u32 *operand = (u32 *)operand_in;
    u32 *out = (u32 *)out_in;
    u32 word;
    u32 imm_type;
    u32 value;
    u32 key;

    word = operand[0];
    value = operand[1];
    imm_type = (word & 0xFFFF0000) >> 16;
    key = (word & 0xFFFFFF00) >> 8;
    switch (word & 0xFF) {
    case 1:
        Script_LoadTable(out, key, value);
        break;
    case 2:
        Script_LoadStack(mgr, out, slot, key, value);
        break;
    case 3:
        Script_LoadGlobal(mgr, out, key, value);
        break;
    case 0:
        out[0] = imm_type;
        out[1] = value;
        break;
    case 0x11:
    case 0x12:
    case 0x13:
        out[0] = word;
        out[1] = value;
        break;
    }
}
