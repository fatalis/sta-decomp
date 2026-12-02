#include "game/script.h"
#include "game/ui.h"

void MapCmd_GetItemName(ScriptCmd *a0) {
    char *p = Script_GetArgPtr(a0, 1);
    const char *q = Msg_GetText(a0->args[0].v.i);
    int v = 3;

    if (q) {
        v = Msg_ShowWrap(q, 0);
    }
    *p = v;
}
