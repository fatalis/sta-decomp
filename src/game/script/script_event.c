#include "game/core.h"
#include "game/script.h"
#include "sdk/string.h"

s32 Script_RunEvent(ScriptMgr *mgr, s32 idx) {
    ScriptMgr *saved_mgr;
    ScriptSlot *saved_slot;
    ScriptSlot *slot;
    s32 result;

    saved_mgr = script_cur_mgr;
    saved_slot = script_cur_slot;
    script_cur_mgr = mgr;
    result = 0;
    if (mgr->slots[idx].event) {
        slot = &mgr->slots[idx];
        script_cur_slot = slot;
        if (slot->wait == 0) {
            result = Script_Exec(mgr, slot);
            if (result == 0) {
                slot->event = 0;
            }
        } else {
            slot->wait--;
        }

        script_cur_slot = saved_slot;
    }

    script_cur_mgr = saved_mgr;

    return result;
}

s32 Script_RunAll(ScriptMgr *mgr) {
    u32 i;
    ScriptMgr *saved_mgr;
    ScriptSlot *saved_slot;
    ScriptSlot *slot;

    saved_mgr = script_cur_mgr;
    script_cur_mgr = mgr;
    for (i = 0; i < mgr->count; i++) {
        if (mgr->slots[i].event) {
            saved_slot = script_cur_slot;
            slot = &mgr->slots[i];
            script_cur_slot = slot;
            if (slot->wait == 0) {
                if (Script_Exec(mgr, slot) == 0) {
                    slot->event = 0;
                }
            } else {
                slot->wait--;
            }

            script_cur_slot = saved_slot;
        }
    }

    script_cur_mgr = saved_mgr;

    return 0;
}

u32 Script_SendEventImpl(ScriptMgr *mgr, s32 event, void *owner) {
    u32 i;
    u32 count;
    ScriptSlot *slot;
    u32 j;

    i = 0;
    count = mgr->count;
    slot = NULL;
    for (i = 0; i < count; i++) {
        if (mgr->slots[i].event == 0) {
            slot = &mgr->slots[i];
            break;
        }
    }

    if (slot == NULL && mgr != NULL) {
        for (j = 0; j < mgr->count; j++) {
            if (mgr->slots[j].event != 0) {
                Script_ResetSlot(&mgr->slots[j]);
            }
        }
    }

    slot->event = event;
    slot->owner = owner;
    slot->label = Script_FindLabel(mgr, event & 0xFFFF);
    slot->pc = (sptr)mgr->file->addr + slot->label;
    slot->stack_base = 0;
    slot->stack_top = 0;
    slot->wait = 0;
    slot->depth = 0;
    if (slot->depth != 16) {
        slot->frames[slot->depth].pc = slot->pc - (sptr)mgr->file->addr;
        slot->frames[slot->depth].label = slot->label;
        slot->frames[slot->depth].stack_base = slot->stack_base;
        slot->frames[slot->depth].stack_top = slot->stack_top;
        slot->depth++;
        slot->pc = 0;
    }

    return i;
}

u32 Script_SendEvent(ScriptMgr *mgr, s32 event, void *owner) {
    return Script_SendEventImpl(mgr, event, owner);
}

void Script_InitContext(ScriptMgr **mgr_ref, MemPoolBlock *file, s32 start, u32 count) {
    u32 i;
    ScriptMgr *mgr = *mgr_ref;

    mgr->id = -1;
    mgr->count = count;
    mgr->file = file;
    mgr->start = start;
    memset(mgr->globals, 0, sizeof(mgr->globals));
    memset(mgr->label_cache, 0, sizeof(mgr->label_cache));
    for (i = 0; i < count; i++) {
        memset(&mgr->slots[i], 0, sizeof(mgr->slots[i]));
    }
}
