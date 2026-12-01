#include "game/data.h"
#include "game/ui.h"
#include "sdk/string.h"
#include "sdk/stdio.h"

static void MenuProc_DrawConfirm(UiSpriteDraw *a0, s32 a1, u32 a2, MenuDialog *a3);
void *Msg_GetText(int);

void MenuProc_Set(MenuDialog *d, s32 msg, s32 prompt, void (*on_ready)(MenuEvent *),
        void (*on_draw)(MenuEvent *), f32 scale) {
    d->msg = msg;
    d->prompt = prompt;
    d->on_ready = on_ready;
    d->on_draw = on_draw;
    d->scale = scale;
    d->alpha = 0;
    d->x = 0;
    d->y = 0;
}

void MenuProc_DrawList(MenuEvent *ev) {
    u32 i;
    UiList *l;
    UiSpriteGroup *base;
    s32 off;
    MenuDialog *d;
    UiElem *e;

    l = MenuLayout_Get(0)->lists[10];
    base = MenuLayout_GetGroups(0);
    if (ev->unk_A == 2) {
        menu_proc_bss_004A0F90.alpha -= 0xC;
        if (menu_proc_bss_004A0F90.alpha < 0) {
            ev->unk_A = 0;
            ev->unk_B = 0;
        }
    } else {
        menu_proc_bss_004A0F90.alpha += 0xC;
    }
    if ((s16)menu_proc_bss_004A0F90.alpha < 0) {
        menu_proc_bss_004A0F90.alpha = 0;
    }
    if ((s16)menu_proc_bss_004A0F90.alpha > 0x7F) {
        menu_proc_bss_004A0F90.alpha = 0x7F;
    }
    i = 0;
    if (i < l->count) {
        d = &menu_proc_bss_004A0F90;
        off = 0;
        do {
            e = (UiElem *)((s8 *)l->elems + off);
            Ui_DrawList(e, &base[e->group], MenuProc_DrawConfirm, (s32)d);
            i++;
            off += 0x40;
        } while (i < l->count);
    }
    if (menu_proc_bss_004A0F90.on_draw != NULL) {
        menu_proc_bss_004A0F90.on_draw(ev);
    }
}

void MenuProc_CheckReady(MenuEvent *ev) {
    if (menu_proc_bss_004A0F90.on_ready && menu_proc_bss_004A0F90.alpha > 0x74) {
        menu_proc_bss_004A0F90.on_ready(ev);
    }
}

void MenuProc_Run(MenuDialog *d) {
    if (d) {
        menu_proc_bss_004A0F90 = *d;
    }
}

Mtx2 D_001F29F0 = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };

static inline void cat(s8 *d, s8 *s) {
    s32 n = strlen(s);

    memcpy(d + strlen(d), s, n + 1);
}

static void MenuProc_DrawConfirm(UiSpriteDraw *a0, s32 a1, u32 a2, MenuDialog *a3) {
    s8 buf[0x400];
    Mtx2 t;
    UiColor col;
    s8 *s;

    col.w = 0x80808080;
    col.b[3] = col.b[3] * a3->alpha / 127;
    if (a2 < 500) {
        t = D_001F29F0;
        t.x = a0->x;
        t.y = a0->y;
        col = a0->color;
        col.b[3] = col.b[3] * a3->alpha / 127;
        Ui_DrawSprite(a0->tex, a0->rect.f, a0->uv.v, &col, &t, a2);
        return;
    }
    if (a3->alpha < 64) {
        return;
    }
    switch (a2) {
    case 500:
        sprintf(buf, "\201\233\201F"); /* ○： */
        s = (s8 *)Msg_GetText(a3->msg);
        if (s != 0) {
            cat(buf, s);
        }
        Text_Draw(a0->left + a3->x, a0->top + a3->y, s, 1, col, a3->scale);
        break;
    case 501:
        sprintf(buf, "\201\233\201F"); /* ○： */
        if (a3->prompt == 1) {
            cat(buf, (s8 *)Msg_GetText(100));
            Text_Draw(a0->left, a0->top, buf, 1, col, 0.9166667f);
        } else if (a3->prompt == 3 || a3->prompt == 4) {
            cat(buf, (s8 *)Msg_GetText(0x67));
            Text_Draw(a0->left, a0->top, buf, 1, col, 0.9166667f);
        }
        break;
    case 502:
        sprintf(buf, "\201~\201F"); /* ×： */
        if (a3->prompt == 1) {
            cat(buf, (s8 *)Msg_GetText(0x65));
            Text_Draw(a0->left, a0->top, buf, 1, col, 0.9166667f);
        } else if (a3->prompt == 3) {
            cat(buf, (s8 *)Msg_GetText(0x66));
            Text_Draw(a0->left, a0->top, buf, 1, col, 0.9166667f);
        }
        if (a3->prompt == 4) {
            cat(buf, (s8 *)Msg_GetText(0x68));
            Text_Draw(a0->left, a0->top, buf, 1, col, 0.9166667f);
        }
        break;
    case 503:
        if (a3->prompt == 2) {
            sprintf(buf, "\201\233\201F"); /* ○： */
            cat(buf, (s8 *)Msg_GetText(0x67));
            Text_Draw(a0->left, a0->top, buf, 1, col, 0.9166667f);
        }
        break;
    }
}

s32 Menu_GetCursor(s32 i) {
    return menu_proc_sbss_00202120[i];
}

void Menu_SetCursor(s32 i, s32 v) {
    menu_proc_sbss_00202120[i] = v;
}

/* .rodata */

/* .bss */
MenuDialog menu_proc_bss_004A0F90;
