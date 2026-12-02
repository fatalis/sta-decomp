#include "game/core.h"
#include "game/script.h"
#include "sdk/string.h"

typedef void (*Fn)(ScriptCmd *);

extern Fn map_cmd_table[];
extern Fn enemy_cmd_table[];
extern Fn script_cmd_table_100[];
extern Fn scr_cmd_table[];

void Script_OpCompare(void *mgr, ScriptSlot *slot) {
    u8 results[32];
    ScrVar lhs;
    ScrVar rhs;
    u16 i;
    u32 word;
    s32 skip;
    s32 count;
    u8 mode;
    u8 op;
    u8 result;
    f32 lhs_f;
    f32 rhs_f;

    word = *slot->pcp;
    slot->pcp++;
    mode = word & 0xFF;
    skip = *slot->pcp;
    slot->pcp++;
    count = (u8)((word & 0xFF00) >> 8);
    for (i = 0; i < count; i++) {
        Script_FetchOperand(mgr, slot, slot->pcp, &lhs);
        slot->pcp += 2;
        op = *(u8 *)slot->pcp;
        slot->pcp++;
        Script_FetchOperand(mgr, slot, slot->pcp, &rhs);
        slot->pcp += 2;
        if (lhs.type == 6 || rhs.type == 6) {
            lhs_f = lhs.v.f;
            rhs_f = rhs.v.f;
            switch (op) {
            case 0:
                results[i] = lhs_f == rhs_f;
                break;
            case 1:
                results[i] = lhs_f != rhs_f;
                break;
            case 2:
                results[i] = lhs_f > rhs_f;
                break;
            case 3:
                results[i] = lhs_f < rhs_f;
                break;
            case 4:
                results[i] = lhs_f >= rhs_f;
                break;
            case 5:
                results[i] = lhs_f <= rhs_f;
                break;
            }
        } else {
            switch (op) {
            case 0:
                results[i] = lhs.v.i == rhs.v.i;
                break;
            case 1:
                results[i] = lhs.v.i != rhs.v.i;
                break;
            case 2:
                results[i] = lhs.v.i > rhs.v.i;
                break;
            case 3:
                results[i] = lhs.v.i < rhs.v.i;
                break;
            case 4:
                results[i] = lhs.v.i >= rhs.v.i;
                break;
            case 5:
                results[i] = lhs.v.i <= rhs.v.i;
                break;
            }
        }
    }
    if (count == 1) {
        result = results[0];
    } else {
        result = results[0];
        if (mode == 0) {
            for (i = 1; i < count; i++) {
                result = result || results[i];
            }
        } else {
            for (i = 1; i < count; i++) {
                result = result && results[i];
            }
        }
    }
    if (!result) {
        slot->pcp += skip;
    }
}

static inline s8 Script_PopFrame(ScriptMgr *mgr, ScriptSlot *slot) {
    if (slot->depth == 0) {
        return -1;
    }
    slot->depth--;
    slot->pc = (s32)mgr->file->addr + slot->frames[slot->depth].pc;
    slot->label = slot->frames[slot->depth].label;
    slot->stack_base = slot->frames[slot->depth].stack_base;
    slot->stack_top = slot->frames[slot->depth].stack_top;
    return slot->depth;
}

static inline void Script_PushFrame(ScriptMgr *mgr, ScriptSlot *slot) {
    if (slot->depth != 16) {
        slot->frames[slot->depth].pc = slot->pc - (s32)mgr->file->addr;
        slot->frames[slot->depth].label = slot->label;
        slot->frames[slot->depth].stack_base = slot->stack_base;
        slot->frames[slot->depth].stack_top = slot->stack_top;
        slot->depth++;
        slot->pc = 0;
    }
}

static inline void Script_Jump(ScriptSlot *slot, u16 delta) {
    slot->pc += 4;
    slot->pc += (s16)delta * 4;
}

static inline void Script_FetchArgs(
        ScriptMgr *mgr, ScriptSlot *slot, ScriptCmd *cmd, u16 op, u16 count) {
    u16 i;

    cmd->op = op;
    slot->pc += 4;
    for (i = 0; i < count; i++) {
        Script_FetchOperand(mgr, slot, (void *)slot->pc, &cmd->args[i]);
        slot->pc += 8;
    }
    memset(cmd->x84, 0, 0x10);
}

s8 Script_Exec(void *mgr_in, void *slot_in) {
    ScriptMgr *mgr = (ScriptMgr *)mgr_in;
    ScriptSlot *slot = (ScriptSlot *)slot_in;
    s8 result;
    u16 run;
    u32 word;
    u32 op;
    u32 arg;
    s32 pc;
    s32 i;

    run = 1;
    result = 0;
    if (Script_PopFrame(mgr, slot) == -1) {
        result = 0;
        run = 0;
    }
    while (run) {
        pc = slot->pc;
        word = *(u32 *)pc;
        op = (word & 0xFFFF0000) >> 16;
        arg = word & 0xFFFF;
        switch (op) {
        case 0x190:
            slot->pc += 4;
            break;
        case 0x191:
            if (Script_PopFrame(mgr, slot) == -1) {
                result = 0;
                run = 0;
            }
            break;
        case 0x194:
            slot->pc += 4;
            break;
        case 0x195:
            slot->pc += 4;
            result = 1;
            slot->wait = 0;
            run = 0;
            Script_PushFrame(mgr, slot);
            break;
        case 0x192:
            Script_OpCompare(mgr, slot);
            break;
        case 0x197:
            Script_Jump(slot, arg);
            break;
        case 0x196:
            Script_OpArith(mgr, slot);
            break;
        case 0x19D:
            pc += 8;
            for (i = 0; i < (s32)arg; i++) {
                pc += 4;
            }
            slot->pc = pc;
            break;
        case 1: {
            ScriptCmd cmd;

            Script_FetchArgs(mgr, slot, &cmd, op, arg);
            slot->wait = cmd.args[0].v.i;
            result = 1;
            run = 0;
            Script_PushFrame(mgr, slot);
            break;
        }
        case 2: {
            ScriptCmd cmd;

            Script_FetchArgs(mgr, slot, &cmd, op, arg);
            Script_PushFrame(mgr, slot);
            slot->label = Script_FindLabel(mgr, cmd.args[0].v.us);
            if (slot->label == -1) {
                return 0;
            }
            slot->pc = (s32)mgr->file->addr + slot->label;
            slot->stack_base += slot->stack_top;
            slot->stack_top = 0;
            break;
        }
        case 7:
            result = 0;
            run = 0;
            break;
        default: {
            ScriptCmd cmd;

            Script_FetchArgs(mgr, slot, &cmd, op, arg);
            if (cmd.op != 0 && !(cmd.op & 0x8000)) {
                if (cmd.op >= 300) {
                    map_cmd_table[cmd.op - 300](&cmd);
                } else if (cmd.op >= 200) {
                    enemy_cmd_table[cmd.op - 200](&cmd);
                } else if (cmd.op >= 100) {
                    script_cmd_table_100[cmd.op - 100](&cmd);
                } else {
                    scr_cmd_table[cmd.op](&cmd);
                }
            }
            break;
        }
        }
    }
    return result;
}

Fn script_cmd_table_100[0x190 / sizeof(Fn)];

extern Fn map_cmd_table[0x64];
