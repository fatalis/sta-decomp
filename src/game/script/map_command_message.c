#include "game/script.h"
#include "game/ui.h"

void MapCmd_ShowMessage(ScriptCmd *cmd) {
    char *out = Script_GetArgPtr(cmd, 1);
    const char *text = Msg_GetText(cmd->args[0].v.i);
    s32 result = 3;

    if (text) {
        result = Msg_ShowWrap(text, 0);
    }

    *out = result;
}
