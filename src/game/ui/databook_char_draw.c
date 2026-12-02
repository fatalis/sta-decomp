#include "game/ui.h"
#include "game/math.h"
#include "game/data.h"
#include "game/save.h"
#include "sdk/string.h"
#include "sdk/math.h"

static void DbChar_DrawStats(f32 f);
static void DbChar_DrawRing(s32 arg, f32 ang);

void DbChar_Draw(MenuEvent *ev) {
    UiColor c;
    char *h;
    s32 id;

    id = databook_char_update_wrap_bss_004A11A0[databook_char_update_wrap_bss_004A13E0[0]];
    Menu_SetFlags(0xE);
    if (ev->unk_8 == 0x1A) {
        databook_char_draw_sdata_00201D34 =
                Approachf(databook_char_draw_sdata_00201D34, -0.02f, 3.5f);
    } else {
        databook_char_draw_sdata_00201D34 =
                Approachf(databook_char_draw_sdata_00201D34, -2.99f, 3.5f);
    }
    UiAnim_UpdateAll();
    if (!(databook_char_draw_sdata_00201D34 <= -2.99f)) {
        DbChar_DrawRing(id, databook_char_draw_sdata_00201D34);
        DbChar_DrawStats(databook_char_draw_sdata_00201D34);
    }
    h = (char *)DbChar_FindEntry(id);
    c.w = 0x80FFFFFF;
    if (Bestiary_IsSeen(id)) {
        Text_Draw(622.0f, 17.0f, h, 2, c, 1.0f);
    }
}

static void DbChar_DrawStats(f32 f) {
    u16 a[8];
    u16 b[8];
    u16 c[8];
    u16 d[8];
    DbCharEntry *r;
    s32 id;

    id = databook_char_update_wrap_bss_004A11A0[databook_char_update_wrap_bss_004A13E0[0]];
    r = DbChar_Find(id);
    DbChar_CalcStatBars(a, b, c, d, r);
    if (Bestiary_IsSeen(id)) {
        Menu_DrawStatRing(f, a, b, c, d);
        db_char_proc_draw_info_sbss_00202188 = r->unk_04;
    } else {
        memset(a, -1, sizeof(a));
        memset(b, -1, sizeof(b));
        Menu_DrawStatRing(f, a, b, 0, 0);
        db_char_proc_draw_info_sbss_00202188 = 0;
    }
    Menu_DrawFrame(f, 1, databook_char_update_wrap_sbss_0020218C,
            databook_char_update_wrap_bss_004A13E0[0]);
}

static void DbChar_DrawRing(s32 arg, f32 ang) {
    u32 i;
    UiList *l;
    UiSpriteGroup *base;
    UiElem e;
    Vec2 q;
    f32 d, a, t, dx, dy;

    l = MenuLayout_Get(2)->lists[9];
    base = MenuLayout_GetGroups(2);
    Menu_DrawBackground(0);
    for (i = 0; i < l->count; i++) {
        e = l->elems[i];
        {
            Vec2 p = { 0 };

            if (e.id == 100) {
                p.x = -70.0f;
                p.y = 276.0f;
                q.x = e.x;
                q.y = e.y;
                dx = e.x - -70.0f;
                dy = e.y - 276.0f;
                d = sqrtf(dx * dx + dy * dy);
                t = Vec2_Angle((f32 *)(&q), (f32 *)(&p));
                a = t + ang;
                e.x = -70.0f + d * sinf(a);
                e.y = 276.0f + d * cosf(a);
            } else {
                p.x = 735.0f;
                p.y = 129.0f;
                q.x = e.x;
                q.y = e.y;
                dx = e.x - 735.0f;
                dy = e.y - 129.0f;
                d = sqrtf(dx * dx + dy * dy);
                t = Vec2_Angle((f32 *)(&q), (f32 *)(&p));
                a = t + ang;
                e.x = 735.0f + d * sinf(a);
                e.y = 129.0f + d * cosf(a);
            }
        }
        Ui_DrawList(&e, &base[l->elems[i].group], DbCharProc_DrawInfo, arg);
    }
}

f32 databook_char_draw_sdata_00201D34 = -2.99f;
