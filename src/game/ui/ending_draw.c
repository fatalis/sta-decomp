#include "game/sound.h"
#include "game/ui.h"

s32 ending_final_step;
f32 ending_final_time;
f32 ending_final_alpha;
f32 ending_fade_alpha;
s32 ending_text_step;
f32 ending_text_time;
f32 ending_text_alpha;

void Ending_DrawText(MenuEvent *ev) {
    UiColor col;
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;

    col.w = 0x80808080;
    col.b[3] = (s32)ending_text_alpha;
    list = MenuLayout_Get(0)->lists[14];
    groups = MenuLayout_GetGroups(0);
    for (i = 0; i < list->count; i++) {
        list->elems[i].color.b[3] = 1.95f * (f32)(s32)ending_text_alpha;
        Ui_DrawElemWrap(&list->elems[i], &groups[list->elems[i].group]);
    }
    Text_Draw(320.0f, 120.0f, Msg_GetText(0x190), 1, col, 1.0f);
    Text_DrawGlyphs(0);
    Ui_FlushSprites();
}

void Ending_UpdateText(MenuEvent *ev) {
    if (ev->event == 0x19) {
        ending_text_alpha = 0.0f;
        ending_text_time = 0.0f;
        ending_text_step = 0;
    }
    if (ev->event == 0x16) {
        switch (ending_text_step) {
        case 0:
            ending_text_alpha += 4.0f;
            if (!(ending_text_alpha <= 128.0f)) {
                ending_text_alpha = 128.0f;
                ending_text_step = 3;
            }
            break;
        case 1:
            break;
        case 3:
            ending_text_time += 1.0f;
            if (!(ending_text_time <= 450.0f)) {
                ending_text_step = 4;
            }
            break;
        case 4:
            ending_text_alpha -= 4.0f;
            if (ending_text_alpha < 0.0f) {
                ending_text_alpha = 0.0f;
                ending_text_step = 5;
            }
            break;
        case 5:
            ev->menu = 4;
            ev->buttons = 0;
            ev->event = 0x1A;
            break;
        }
    }
}

void Ending_Draw(MenuEvent *ev) {
    UiColor fade_col;
    UiColor text_col;
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;

    fade_col.w = 0;
    fade_col.b[3] = ending_fade_alpha;
    Ui_DrawSpriteRotated(0, menu_screen_rect, menu_screen_uv, &fade_col, 0.0f, 0);
    Ui_FlushSprites();
    list = MenuLayout_Get(0)->lists[15];
    groups = MenuLayout_GetGroups(0);
    for (i = 0; i < list->count; i++) {
        list->elems[i].color.b[3] = 1.95f * ending_final_alpha;
        Ui_DrawElemWrap(&list->elems[i], &groups[list->elems[i].group]);
    }
    text_col.w = 0x80808080;
    text_col.b[3] = ending_final_alpha;
    Text_Draw(320.0f, 200.0f, Msg_GetText(0x191), 1, text_col, 1.1f);
}

void Ending_HandleEvent(MenuEvent *ev) {
    if (ev->event == 0x19) {
        ending_fade_alpha = 0.0f;
        ending_final_alpha = 0.0f;
        ending_final_time = 0.0f;
        ending_final_step = 0;
        Snd_StopAll();
        Strm_PlayFile((const char *)ending_stream_file, 0, 0);
    }
    if (ev->event == 0x16) {
        switch (ending_final_step) {
        case 0:
            ending_fade_alpha += 4.0f;
            if (ending_fade_alpha > 128.0f) {
                ending_fade_alpha = 128.0f;
                ending_final_step = 1;
            }
            break;
        case 1:
            ending_final_alpha += 4.0f;
            if (ending_final_alpha > 128.0f) {
                ending_final_alpha = 128.0f;
                ending_final_step = 3;
            }
            break;
        case 3:
            ending_final_time += 1.0f;
            if (ending_final_time > 450.0f) {
                ending_final_step = 4;
            }
            break;
        case 4:
            ending_final_alpha -= 4.0f;
            if (ending_final_alpha < 0.0f) {
                ending_final_alpha = 0.0f;
                ending_final_step = 5;
            }
            break;
        case 5:
            Strm_Stop();
            ev->unk_14.f.b1 = 1;
            break;
        }
    }
}

const s32 ending_stream_file[0x44] = { 0x5241545c, 0x5c544547, 0x5f415453, 0x412e4f47, 0x5844, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    (s32)func_00100000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0 };
