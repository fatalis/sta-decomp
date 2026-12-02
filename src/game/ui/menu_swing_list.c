#include "game/ui.h"

void Menu_DrawSwingList3(f32 angle) {
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;

    list = MenuLayout_Get(LAYOUT_RES)->lists[3];
    groups = MenuLayout_GetGroups(LAYOUT_RES);
    for (i = 0; i < list->count; i++) {
        list->elems[i].angle = angle;
        Ui_DrawElem(&list->elems[i], &groups[list->elems[i].group]);
    }
}

void Menu_DrawSwingList2(f32 angle) {
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;

    list = MenuLayout_Get(LAYOUT_RES)->lists[2];
    groups = MenuLayout_GetGroups(LAYOUT_RES);
    for (i = 0; i < list->count; i++) {
        list->elems[i].angle = angle;
        Ui_DrawElem(&list->elems[i], &groups[list->elems[i].group]);
    }
}

void Menu_DrawSwingList1(f32 angle) {
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;

    list = MenuLayout_Get(LAYOUT_RES)->lists[1];
    groups = MenuLayout_GetGroups(LAYOUT_RES);
    for (i = 0; i < list->count; i++) {
        list->elems[i].angle = angle;
        Ui_DrawElem(&list->elems[i], &groups[list->elems[i].group]);
    }
}

void Menu_DrawSwingList0(f32 angle) {
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;

    list = MenuLayout_Get(LAYOUT_RES)->lists[0];
    groups = MenuLayout_GetGroups(LAYOUT_RES);
    for (i = 0; i < list->count; i++) {
        list->elems[i].angle = angle;
        Ui_DrawElem(&list->elems[i], &groups[list->elems[i].group]);
    }
}
