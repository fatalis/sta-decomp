#include "game/enemy.h"
#include "sdk/string.h"
#include "game/script.h"

/* A script value: type 6 is a float, everything else is used as an int. */

enum {
    VAL_FLOAT = 6,
    OP_NONE = 0xFF,
    TOKEN_OPERATOR = 4,
    TOKEN_END = 0xFF
};

/* Evaluate `dst = operand (op operand)*` left to right, without precedence.
 * The destination's type picks int or float arithmetic for the whole
 * expression; the destination word's low byte says where the result goes. */
void Script_OpArith(ScriptMgr *mgr, ScriptSlot *slot) {
    f32 acc_f;
    ScrVar dst;
    ScrVar operand;
    s32 dst_off;
    s32 is_float;
    u8 op;
    u8 cont;
    s32 acc;
    u8 at_operator;
    u32 dst_word;
    u32 token;
    u32 *pc;
    u32 dst_key;

    op = OP_NONE;
    cont = 1;
    slot->pcp++;
    dst_word = slot->pcp[0];
    dst_off = slot->pcp[1];
    acc = 0;
    Script_FetchOperand(mgr, slot, slot->pcp, &dst);
    at_operator = 0;
    slot->pcp += 2;
    is_float = dst.type == VAL_FLOAT;
    do {
        if (at_operator == 0) {
            /* an operand: apply the pending operator */
            Script_FetchOperand(mgr, slot, slot->pcp, &operand);
            slot->pcp += 2;
            if (!is_float) {
                switch (op) {
                case OP_NONE:
                    acc = operand.v.i;
                    break;
                case 0:
                    acc += operand.v.i;
                    break;
                case 1:
                    acc -= operand.v.i;
                    break;
                case 2:
                    acc *= operand.v.i;
                    break;
                case 3:
                    acc /= operand.v.i;
                    break;
                case 4:
                    acc %= operand.v.i;
                    break;
                case 5:
                    acc <<= operand.v.i;
                    break;
                case 6:
                    acc >>= operand.v.i;
                    break;
                case 7:
                    acc &= operand.v.i;
                    break;
                case 8:
                    acc |= operand.v.i;
                    break;
                }
            } else {
                switch (op) {
                case OP_NONE:
                    acc_f = operand.v.f;
                    break;
                case 0:
                    acc_f += operand.v.f;
                    break;
                case 1:
                    acc_f -= operand.v.f;
                    break;
                case 2:
                    acc_f *= operand.v.f;
                    break;
                case 3:
                    acc_f /= operand.v.f;
                    break;
                }
            }

            op = OP_NONE;
        } else {
            /* an operator, or the end of the expression */
            pc = slot->pcp;
            token = *pc;
            switch (token & 0xFF) {
            case TOKEN_END:
                slot->pcp = pc + 1;
                cont = 0;
                break;
            case TOKEN_OPERATOR:
                op = token >> 8;
                slot->pcp = pc + 1;
                break;
            }
        }

        at_operator = !at_operator;
    } while (cont);

    /* `is_float == 0`, not `!is_float`: retail keeps the int arm as an empty block */
    dst.v.i = (is_float == 0) ? acc : *(s32 *)&acc_f;
    dst_key = (dst_word & ~0xFF) >> 8;
    switch (dst_word & 0xFF) {
    case 1:
        Script_StoreTable(&dst, dst_key, dst_off);
        break;
    case 2:
        Script_StoreStack(mgr, &dst, slot, dst_key, dst_off);
        break;
    case 3:
        Script_StoreGlobal(mgr, &dst, dst_key, dst_off);
        break;
    }
}

ScriptOpFn script_cmd_table_100[0x64];

void Script_OpCompare(ScriptMgr *mgr, ScriptSlot *slot) {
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
        Script_FetchOperand(mgr, slot, slot->pcp, &cmd->args[i]);
        slot->pc += 8;
    }

    memset(cmd->x84, 0, sizeof(cmd->x84));
}

s8 Script_Exec(ScriptMgr *mgr, ScriptSlot *slot) {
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
        case SCR_OP_LABEL:
            slot->pc += 4;
            break;
        case SCR_OP_RETURN:
            if (Script_PopFrame(mgr, slot) == -1) {
                result = 0;
                run = 0;
            }

            break;
        case SCR_OP_194:
            slot->pc += 4;
            break;
        case SCR_OP_YIELD:
            slot->pc += 4;
            result = 1;
            slot->wait = 0;
            run = 0;
            Script_PushFrame(mgr, slot);
            break;
        case SCR_OP_IF:
            Script_OpCompare(mgr, slot);
            break;
        case SCR_OP_JUMP:
            Script_Jump(slot, arg);
            break;
        case SCR_OP_ARITH:
            Script_OpArith(mgr, slot);
            break;
        case SCR_OP_DATA:
            pc += 8;
            for (i = 0; i < (s32)arg; i++) {
                pc += 4;
            }

            slot->pc = pc;
            break;
        case SCR_OP_WAIT: {
            ScriptCmd cmd;

            Script_FetchArgs(mgr, slot, &cmd, op, arg);
            slot->wait = cmd.args[0].v.i;
            result = 1;
            run = 0;
            Script_PushFrame(mgr, slot);
            break;
        }
        case SCR_OP_CALL: {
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
        case SCR_OP_END:
            result = 0;
            run = 0;
            break;
        default: {
            ScriptCmd cmd;

            Script_FetchArgs(mgr, slot, &cmd, op, arg);
            if (cmd.op != 0 && !(cmd.op & 0x8000)) {
                if (cmd.op >= SCR_CMD_BASE_MAP) {
                    map_cmd_table[cmd.op - SCR_CMD_BASE_MAP](&cmd);
                } else if (cmd.op >= SCR_CMD_BASE_ENEMY) {
                    enemy_cmd_table[cmd.op - SCR_CMD_BASE_ENEMY](&cmd);
                } else if (cmd.op >= SCR_CMD_BASE_100) {
                    script_cmd_table_100[cmd.op - SCR_CMD_BASE_100](&cmd);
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
