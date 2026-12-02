#include "game/map.h"
#include "game/script.h"
#include "game/ui.h"

void MapCmd_ShowMapMessage(ScriptCmd *cmd) {
    u8 *out = Script_GetArgPtr(cmd, 1);
    s32 id = cmd->args[0].v.i;
    void *text = Map_FindMessage(id / 1000, id % 1000);
    s32 result = 5;

    if (text) {
        result = Msg_ShowWrap(text, 0);
    }

    *out = result;
}

void MapCmd_NopC(ScriptCmd *cmd) {}
