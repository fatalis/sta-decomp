#include "game/ui.h"
#include "game/data.h"
#include "game/core.h"

extern UiElem map_sheet_bss_004BE0E0;

void MapSheet_Open(s32 arg0) {
    map_sheet_sdata_00201E78 = arg0;
    Menu_SetSubMode(0x11);
}

void MapSheet_Draw(MenuEvent *ev) {
    UiColor s;

    s.w = 0;
    s.b[3] = (s32)map_sheet_sbss_00202404 / 2.0f;
    Ui_DrawSpriteRotated(0, menu_data_001F27B0, menu_data_001F27C0, &s, 0.0f, 0);
    Ui_BeginSprites();
    map_sheet_bss_004BE0E0.x = 150.0f;
    map_sheet_bss_004BE0E0.y = 50.0f;
    map_sheet_bss_004BE0E0.scale_x = 1.34f;
    map_sheet_bss_004BE0E0.scale_y = 1.3f;
    map_sheet_bss_004BE0E0.color.w = 0x80FFFFFF;
    map_sheet_bss_004BE0E0.color.c.a = (s32)map_sheet_sbss_00202404;
    Ui_DrawWindow(&map_sheet_bss_004BE0E0);
}

void MapSheet_Update(MenuEvent *a) {
    Ui_LoadMapSheet(map_sheet_sdata_00201E78);
    a->unk_C = -0x11;
    if (a->event == 0x19) {
        map_sheet_sbss_00202404 = 0.0f;
    }
    if (a->event == 0x1E) {
        a->unk_C = 0;
    }
    if (a->event == 0x1C) {
        map_sheet_sbss_00202404 -= 8.0f;
        if (map_sheet_sbss_00202404 < 0.0f) {
            map_sheet_sbss_00202404 = 0.0f;
        }
    }
    if (a->event == 0x16) {
        map_sheet_sbss_00202404 += 8.0f;
        if (map_sheet_sbss_00202404 > 128.0f) {
            map_sheet_sbss_00202404 = 128.0f;
        }
        if ((a->buttons & 0x4000) || (a->buttons & 0x2000)) {
            a->unk_8 = 0x12;
            a->buttons = 0;
            a->event = 0x1A;
        }
    }
}

/* .bss */
UiElem map_sheet_bss_004BE0E0;
f32 map_sheet_sbss_00202404;
s32 map_sheet_sdata_00201E78 = -1;
