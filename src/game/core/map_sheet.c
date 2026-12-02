#include "game/ui.h"
#include "game/core.h"

UiElem map_sheet_window;
f32 map_sheet_alpha;
s32 map_sheet_id = -1;

void MapSheet_Open(s32 sheet_id) {
    map_sheet_id = sheet_id;
    Menu_SetSubMode(0x11);
}

void MapSheet_Draw(MenuEvent *ev) {
    UiColor color;

    color.w = 0;
    color.b[3] = (s32)map_sheet_alpha / 2.0f;
    Ui_DrawSpriteRotated(0, menu_data_001F27B0, menu_data_001F27C0, &color, 0.0f, 0);
    Ui_BeginSprites();
    map_sheet_window.x = 150.0f;
    map_sheet_window.y = 50.0f;
    map_sheet_window.scale_x = 1.34f;
    map_sheet_window.scale_y = 1.3f;
    map_sheet_window.color.w = 0x80FFFFFF;
    map_sheet_window.color.c.a = (s32)map_sheet_alpha;
    Ui_DrawWindow(&map_sheet_window);
}

void MapSheet_Update(MenuEvent *ev) {
    Ui_LoadMapSheet(map_sheet_id);
    ev->unk_C = -0x11;
    if (ev->event == 0x19) {
        map_sheet_alpha = 0.0f;
    }
    if (ev->event == 0x1E) {
        ev->unk_C = 0;
    }
    if (ev->event == 0x1C) {
        map_sheet_alpha -= 8.0f;
        if (map_sheet_alpha < 0.0f) {
            map_sheet_alpha = 0.0f;
        }
    }
    if (ev->event == 0x16) {
        map_sheet_alpha += 8.0f;
        if (map_sheet_alpha > 128.0f) {
            map_sheet_alpha = 128.0f;
        }
        if ((ev->buttons & 0x4000) || (ev->buttons & 0x2000)) {
            ev->unk_8 = 0x12;
            ev->buttons = 0;
            ev->event = 0x1A;
        }
    }
}
