#include "game/ui.h"
#include "game/input_port.h"

UiElem map_sheet_window;
f32 map_sheet_alpha;
s32 map_sheet_id = -1;

void MapSheet_Open(s32 sheet_id) {
    map_sheet_id = sheet_id;
    Menu_Request(MENU_MAP_SHEET);
}

void MapSheet_Draw(MenuEvent *ev) {
    UiColor color;

    color.w = 0;
    color.b[3] = (s32)map_sheet_alpha / 2.0f;
    Ui_DrawSpriteRotated(0, menu_screen_rect, menu_screen_uv, &color, 0.0f, 0);
    Ui_FlushSprites();
    map_sheet_window.x = 150.0f;
    map_sheet_window.y = 50.0f;
    map_sheet_window.scale_x = 1.34f;
    map_sheet_window.scale_y = 1.3f;
    map_sheet_window.color.w = 0x80FFFFFF;
    map_sheet_window.color.c.a = (s32)map_sheet_alpha;
    Ui_DrawImage(&map_sheet_window);
}

void MapSheet_Update(MenuEvent *ev) {
    Ui_LoadMapSheet(map_sheet_id);
    ev->help = -0x11;
    if (ev->event == MENU_EV_ENTER) {
        map_sheet_alpha = 0.0f;
    }

    if (ev->event == MENU_EV_LEFT) {
        ev->help = 0;
    }

    if (ev->event == MENU_EV_LEAVING) {
        map_sheet_alpha -= 8.0f;
        if (map_sheet_alpha < 0.0f) {
            map_sheet_alpha = 0.0f;
        }
    }

    if (ev->event == MENU_EV_IDLE) {
        map_sheet_alpha += 8.0f;
        if (map_sheet_alpha > 128.0f) {
            map_sheet_alpha = 128.0f;
        }

        if ((ev->buttons & PAD_CROSS) || (ev->buttons & PAD_CIRCLE)) {
            ev->menu = MENU_HUD;
            ev->buttons = 0;
            ev->event = MENU_EV_LEAVE;
        }
    }
}
