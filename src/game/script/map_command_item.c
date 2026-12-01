#include "game/ui.h"

char *Script_GetArgPtr(char *, int);

void MapCmd_GetItemName(char *a0) {
    char *p = Script_GetArgPtr(a0, 1);
    const char *q = Msg_GetText(*(int *)(a0 + 8));
    int v = 3;

    if (q) {
        v = Msg_ShowWrap(q, 0);
    }
    *p = v;
}
