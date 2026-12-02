#include "game/core.h"
#include "game/script.h"

enum {
    LABEL_END = 0x7FFE,
    LABEL_CACHE_SIZE = 32
};

/* Step over one command word and its operands. */
static inline u32 *Script_SkipCommand(u32 *p, u32 op, s32 arg) {
    p++;
    switch (op) {
    case SCR_OP_LABEL:
    case SCR_OP_RETURN:
    case SCR_OP_194:
    case SCR_OP_YIELD:
    case SCR_OP_JUMP:
        break;
    case SCR_OP_IF:
        p += (arg >> 8) * 5 + 1;
        break;
    case SCR_OP_ARITH:
        p += arg;
        break;
    case SCR_OP_DATA:
        p += arg + 1;
        break;
    default:
        p += arg * 2;
        break;
    }

    return p;
}

/* Put the label at the front of the cache and return its address. Both
 * exits of the search go through here: retail's registers at the second
 * one are those of an inlined helper, not of code written out twice. */
static inline s32 Script_CacheLabel(ScriptMgr *mgr, u16 key, s32 off) {
    mgr->label_cache[0].key = key;
    mgr->label_cache[0].off = (u32)off >> 2;

    return mgr->start + off;
}

/* The offset of label `key` in the script file, or -1. A script either
 * starts with a table (0xFFFF, count; then one id/offset word per label)
 * or is scanned for its SCR_OP_LABEL commands. */
s32 Script_FindLabel(ScriptMgr *mgr, u16 key) {
    u32 *p;
    u16 i;
    u32 word;
    u16 count;
    u32 off;
    s32 arg;
    u32 op;

    for (i = 0; i < LABEL_CACHE_SIZE; i++) {
        if (mgr->label_cache[i].key == key) {
            off = mgr->label_cache[i].off << 2;
            for (; i > 0; i--) {
                mgr->label_cache[i] = mgr->label_cache[i - 1];
            }

            return Script_CacheLabel(mgr, key, off);
        }
    }

    p = (u32 *)(mgr->file->addr + mgr->start);
    word = *p;
    if ((word & 0xFFFF0000) == 0xFFFF0000) {
        count = word & 0xFFFF;
        p++;
        for (i = 0; i < count; i++) {
            if (key == (p[i] >> 16)) {
                p += count + *(u16 *)&p[i];
                break;
            }
        }

        if (i == count) {
            return -1;
        }
    } else {
        for (;;) {
            word = *p;
            arg = word & 0xFFFF;
            op = (word & 0xFFFF0000) >> 16;
            if (op == SCR_OP_LABEL) {
                if (arg == key) {
                    break;
                }

                if (arg == LABEL_END) {
                    return -1;
                }
            }

            p = Script_SkipCommand(p, op, arg);
        }
    }

    off = (u8 *)p - mgr->file->addr - mgr->start;
    for (i = LABEL_CACHE_SIZE - 1; i > 0; i--) {
        if (mgr->label_cache[i - 1].key) {
            mgr->label_cache[i] = mgr->label_cache[i - 1];
        }
    }

    return Script_CacheLabel(mgr, key, off);
}
