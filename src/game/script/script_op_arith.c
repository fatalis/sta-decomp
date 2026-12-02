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
