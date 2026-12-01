#include "m2c.h"
#include "game/core.h"
#include "game/data.h"
#include "game/gfx.h"
#include "game/texture.h"
#include "game/save.h"
#include "game/sound.h"
#include "game/ui.h"
#include "game/math.h"
#include "game/player.h"
#include "sdk/math.h"

extern s32 D_004A0AE8[];
extern s32 D_004A0AEC[];
extern volatile u32 menu_bss_004A0B0C[];
extern s32 menu_bss_00497B60[0x8];
extern f32 menu_bss_004A0B14[];
extern f32 menu_bss_004A0B18[];
extern f32 menu_bss_004A0B1C[];

f32 menu_data_001F27B0[0x4] = { 0.0f, 0.0f, 640.0f, 448.0f };
f32 menu_data_001F27C0[0x4] = { 0.0f, 0.0f, 256.0f, 256.0f };

MenuHandler menu_update_handlers_001F27D0[44] = { MenuProc_CheckReady, Title_LoadGame, 0,
    Title_UpdateWrap, Title_ResetOnEvent, Credits_Update, TitleMenu_Update, Title_StartNewGame, 0,
    SaveMenu_Open, LoadMenu_Open, SaveMenu_HandleEvent, LoadMenu_HandleEvent, Option_Update, 0, 0,
    0, MapSheet_Update, Hud_Update, Pause_HandleEvent, PauseMenu_Open, ItemMenu_Open, Equip_Open, 0,
    Databook_UpdateWrap, DbMap_UpdateWrap, DbChar_UpdateWrap, DbItem_Open, 0, 0, 0, Storage_Open, 0,
    0, Shop_Open, 0, Ending_Update, Ending_HandleEvent, 0, Loading_Nop, GameOver_Update,
    Ending_OpenLoadMenu, 0, 0 };

MenuHandler menu_draw_handlers_001F2880[44] = { MenuProc_DrawList, Title_Nop, 0, Title_DrawLogo,
    Title_PlayOpening, Credits_DrawFrame, Title_Draw, Title_PlayPrologue, 0, SaveMenu_DrawFrame,
    LoadMenu_DrawFrame, MenuProc_DrawItemList, LoadMenu_DrawList, Hud_Draw, 0, 0, 0, MapSheet_Draw,
    Hud_DrawMain, Pause_DrawText, Status_Draw, ItemMenu_Draw, Equip_Draw, 0, Databook_Draw,
    DbMap_Draw, DbChar_Draw, DbItem_Draw, 0, 0, 0, Storage_Draw, 0, 0, Shop_Draw, 0,
    Ending_DrawText, Ending_Draw, 0, Loading_DrawFrame, GameOver_DrawFrame, Ending_PlayMovie, 0,
    0 };

extern f32 menu_data_001F29E0[4];
extern f32 menu_data_001F29E4[];
extern f32 menu_data_001F29E8[];
extern f32 menu_data_001F29EC[];
extern u16 menu_bss_00317230[];
extern u16 D_0031723A[];

static s32 MenuLayout_BindTextures(UiList *l, UiSpriteGroup *groups, MemPoolBlock *file);
static void Menu_Update(void);
static void Menu_SetPool(MemPool *pool);
static void Menu_HandleEvent(MenuEvent *ev);
static void Menu_DrawSlider(s32 arg0, f32 *arg1, f32 min, f32 max, f32 step);
static void Pause_Update(MenuEvent *arg0);
static void Menu_UpdateFades(void);
static void Menu_WaitLoad(MenuEvent *ev);
void Menu_SaveOptions(void);
void Menu_RestoreOptions(void);

/* .bss from 0x00497B80, defined from the top down (CodeWarrior writes
   uninitialised objects in reverse order) */
/* .bss */
MenuEvent menu_bss_004A0B20;
f32 menu_bss_004A0B10[0x4];
s16 D_004A0AF0[0x10];
s32 D_004A0AE0[0x4]; /* also D_004A0AE8, D_004A0AEC */
/* the option image of each memory card port */
SaveOptions card_options_004A0900[2];
u8 menu_bss_004A08D0[0x30]; /* unreferenced */
MenuLayout menu_layouts[7];
s32 D_00497C80[0x1f08];
s32 D_00497B80[0x40];
/* .bss */
s32 menu_bss_00497B60[0x8];
f32 menu_sbss_00202114;
f32 menu_sbss_00202110;
f32 menu_sbss_0020210C;
f32 menu_sbss_00202108;
f32 menu_sbss_00202104;
s32 menu_sbss_00202100;
s64 menu_sbss_002020F8;
s32 menu_sbss_002020F0;
s32 menu_sbss_002020E8[2];
s32 menu_sbss_002020E0;
MemPool *menu_sbss_002020DC;
f32 menu_sbss_002020D8;
f32 hud_draw_sbss_002020D4;

void Menu_ResetTimers(void) {
    menu_bss_004A0B0C[0] = 60;
    hud_draw_sbss_002020D4 += 60.0f / menu_bss_004A0B0C[0];
    Menu_Update();
}

s32 *Save_GetSlotInfo(void) {
    return menu_sbss_002020E8;
}

/* .bss, from the top down (CodeWarrior writes it in reverse) */

s32 *Menu_GetStateBuf(s32 arg0) {
    if (arg0 != 0) {
        return D_00497B80;
    }
    return D_00497C80;
}

UiSpriteGroup *MenuLayout_GetGroups(s32 i) {
    return menu_layouts[i].groups;
}

MenuLayout *MenuLayout_Get(s32 i) {
    return &menu_layouts[i];
}

void Menu_FreeSystemRes(void) {
    UiList **pl;
    UiSpriteGroup *grps;
    u32 i;
    UiList *l;
    u32 j;
    u32 k;
    UiSpriteGroup *g;

    i = 0;
    if (i < menu_layouts[3].list_count) {
        pl = menu_layouts->lists;
        grps = menu_layouts[3].groups;
        do {
            l = ((MenuLayout *)pl)[3].lists[0];
            if (l != NULL) {
                for (j = 0; j < l->count; j++) {
                    g = &grps[l->elems[j].group];
                    for (k = 0; k < g->count; k++) {
                        if (g->sprites[k].tex != 0) {
                            Tex_Release(g->sprites[k].tex);
                        }
                    }
                }
            }
            i++;
            pl++;
        } while (i < menu_layouts[3].list_count);
    }
    Pool_Free(menu_sbss_002020DC, menu_layouts[3].tex_file);
}

void Menu_LoadSystemRes(void) {
    u32 i;
    UiList **pl;
    UiSpriteGroup *g;
    MemPoolBlock *a;
    u32 b;

    a = 0;
    b = 0;
    Arc_LoadFile(0x45E87010, menu_sbss_002020DC, &a, &b);
    i = 0;
    if (i < menu_layouts[3].list_count) {
        pl = menu_layouts->lists;
        g = menu_layouts[3].groups;
        do {
            MenuLayout_BindTextures(((MenuLayout *)pl)[3].lists[0], g, a);
            i++;
            pl++;
        } while (i < menu_layouts[3].list_count);
    }
    menu_layouts[3].tex_file = a;
    menu_layouts[3].tex_size = b;
}

void Menu_FreeRes(void) {
    {
        UiList **pl;
        UiSpriteGroup *grps;
        u32 i;
        UiList *l;
        u32 j;
        u32 k;
        UiSpriteGroup *g;

        i = 0;
        if (i < menu_layouts[2].list_count) {
            pl = menu_layouts->lists;
            grps = menu_layouts[2].groups;
            do {
                l = ((MenuLayout *)pl)[2].lists[0];
                if (l != NULL) {
                    for (j = 0; j < l->count; j++) {
                        g = &grps[l->elems[j].group];
                        for (k = 0; k < g->count; k++) {
                            if (g->sprites[k].tex != 0) {
                                Tex_Release(g->sprites[k].tex);
                            }
                        }
                    }
                }
                i++;
                pl++;
            } while (i < menu_layouts[2].list_count);
        }
        Pool_Free(menu_sbss_002020DC, menu_layouts[2].tex_file);
    }
    {
        UiList **pl;
        UiSpriteGroup *grps;
        u32 i;
        UiList *l;
        u32 j;
        u32 k;
        UiSpriteGroup *g;

        i = 0;
        if (i < menu_layouts[1].list_count) {
            pl = menu_layouts->lists;
            grps = menu_layouts[1].groups;
            do {
                l = ((MenuLayout *)pl)[1].lists[0];
                if (l != NULL) {
                    for (j = 0; j < l->count; j++) {
                        g = &grps[l->elems[j].group];
                        for (k = 0; k < g->count; k++) {
                            if (g->sprites[k].tex != 0) {
                                Tex_Release(g->sprites[k].tex);
                            }
                        }
                    }
                }
                i++;
                pl++;
            } while (i < menu_layouts[1].list_count);
        }
        Pool_Free(menu_sbss_002020DC, menu_layouts[1].tex_file);
    }
    {
        UiList **pl;
        UiSpriteGroup *grps;
        u32 i;
        UiList *l;
        u32 j;
        u32 k;
        UiSpriteGroup *g;

        i = 0;
        if (i < menu_layouts[6].list_count) {
            pl = menu_layouts->lists;
            grps = menu_layouts[6].groups;
            do {
                l = ((MenuLayout *)pl)[6].lists[0];
                if (l != NULL) {
                    for (j = 0; j < l->count; j++) {
                        g = &grps[l->elems[j].group];
                        for (k = 0; k < g->count; k++) {
                            if (g->sprites[k].tex != 0) {
                                Tex_Release(g->sprites[k].tex);
                            }
                        }
                    }
                }
                i++;
                pl++;
            } while (i < menu_layouts[6].list_count);
        }
        Pool_Free(menu_sbss_002020DC, menu_layouts[6].tex_file);
    }
}

void Menu_LoadTitleRes(void) {
    MemPoolBlock *a;
    u32 b;
    MemPoolBlock *c;
    u32 d;
    MemPoolBlock *e;
    u32 f;
    u32 i;
    UiList **pl;
    UiSpriteGroup *g;

    a = 0;
    b = 0;
    Arc_LoadFile(0x0EBC6141, menu_sbss_002020DC, &a, &b);
    i = 0;
    if (i < menu_layouts[2].list_count) {
        pl = menu_layouts->lists;
        g = menu_layouts[2].groups;
        do {
            MenuLayout_BindTextures(((MenuLayout *)pl)[2].lists[0], g, a);
            i++;
            pl++;
        } while (i < menu_layouts[2].list_count);
    }
    menu_layouts[2].tex_file = a;
    menu_layouts[2].tex_size = b;
    c = 0;
    d = 0;
    Arc_LoadFile(0xF732041D, menu_sbss_002020DC, &c, &d);
    i = 0;
    if (i < menu_layouts[1].list_count) {
        pl = menu_layouts->lists;
        g = menu_layouts[1].groups;
        do {
            MenuLayout_BindTextures(((MenuLayout *)pl)[1].lists[0], g, c);
            i++;
            pl++;
        } while (i < menu_layouts[1].list_count);
    }
    menu_layouts[1].tex_file = c;
    menu_layouts[1].tex_size = d;
    e = 0;
    f = 0;
    Arc_LoadFile(0x90BC19D0, menu_sbss_002020DC, &e, &f);
    i = 0;
    if (i < menu_layouts[6].list_count) {
        pl = menu_layouts->lists;
        g = menu_layouts[6].groups;
        do {
            MenuLayout_BindTextures(((MenuLayout *)pl)[6].lists[0], g, e);
            i++;
            pl++;
        } while (i < menu_layouts[6].list_count);
    }
    menu_layouts[6].tex_file = e;
    menu_layouts[6].tex_size = f;
}

static inline u8 *link_list(MenuLayout *t, u32 j, u8 *p) {
    u8 *q;

    t->lists[j] = (UiList *)p;
    q = p + 0x10;
    t->lists[j]->elems = (UiElem *)q;
    return q + t->lists[j]->count * sizeof(UiElem);
}

void Menu_LoadLayout(MenuLayout *t, u64 key) {
    s32 b;
    u8 **a;
    u32 i;
    u32 n;
    u8 *p;
    u32 j;
    u32 m;

    b = 0;
    a = 0;
    Arc_LoadFile(key, menu_sbss_002020DC, &a, (u32 *)&b);
    p = *a;
    n = *(u32 *)p;
    p += 0x10;
    for (i = 0; i < n; i++) {
        t->groups[i].count = *(u32 *)p;
        t->groups[i].sprites = (UiSprite *)(p + 0x10);
        p += t->groups[i].count * sizeof(UiSprite) + 0x10;
    }
    m = *(u32 *)p;
    p += 0x10;
    for (j = 0; j < m; j++) {
        p = link_list(t, j, p);
    }
    t->list_count = m;
    t->file = a;
}

void Menu_LoadGameRes(MemPool *pool) {
    MemPoolBlock *a;
    u32 b;
    MemPoolBlock *c;
    u32 d;
    MemPoolBlock *e;
    u32 f;
    u32 i;
    UiList **pl;
    UiList **pl2;
    UiSpriteGroup *g;
    u32 j;

    menu_sbss_002020DC = pool;
    Menu_LoadLayout(&menu_layouts[0], 0x13BCC6E4);
    a = 0;
    b = 0;
    Arc_LoadFile(0x13BD5472, menu_sbss_002020DC, &a, &b);
    i = 0;
    if (i < menu_layouts[0].list_count) {
        pl = menu_layouts->lists;
        do {
            MenuLayout_BindTextures(((MenuLayout *)pl)[0].lists[0], menu_layouts[0].groups, a);
            i++;
            pl++;
        } while (i < menu_layouts[0].list_count);
    }
    menu_layouts[0].tex_file = a;
    menu_layouts[0].tex_size = b;
    Menu_LoadLayout(&menu_layouts[5], 0x9D2D9756);
    c = 0;
    d = 0;
    Arc_LoadFile(0x9D2C05C0, menu_sbss_002020DC, &c, &d);
    j = 0;
    if (j < menu_layouts[5].list_count) {
        pl2 = menu_layouts->lists;
        g = menu_layouts[5].groups;
        do {
            MenuLayout_BindTextures(((MenuLayout *)pl2)[5].lists[0], g, c);
            j++;
            pl2++;
        } while (j < menu_layouts[5].list_count);
    }
    menu_layouts[5].tex_file = c;
    menu_layouts[5].tex_size = d;
    Menu_LoadLayout(&menu_layouts[4], 0x0178F67D);
    e = 0;
    f = 0;
    Arc_LoadFile(0x017964EB, menu_sbss_002020DC, &e, &f);
    j = 0;
    if (j < menu_layouts[4].list_count) {
        pl2 = menu_layouts->lists;
        g = menu_layouts[4].groups;
        do {
            MenuLayout_BindTextures(((MenuLayout *)pl2)[4].lists[0], g, e);
            j++;
            pl2++;
        } while (j < menu_layouts[4].list_count);
    }
    menu_layouts[4].tex_file = e;
    menu_layouts[4].tex_size = f;
    Menu_LoadLayout(&menu_layouts[2], 0x0EBDF3D7);
    Menu_LoadLayout(&menu_layouts[1], 0xF733968B);
    Menu_LoadLayout(&menu_layouts[6], 0x90BD8B46);
    Menu_LoadLayout(&menu_layouts[3], 0x45E9E286);
    Ui_SetGlobalFlag(((s32 *)menu_sbss_002020DC));
    Menu_SetPool(menu_sbss_002020DC);
    Msg_SetParam(((s32 *)menu_sbss_002020DC));
    Ui_Nop();
    ImageLoader_SetPool(menu_sbss_002020DC);
}

static s32 MenuLayout_BindTextures(UiList *l, UiSpriteGroup *groups, MemPoolBlock *file) {
    u32 i, j;

    if (l == 0) {
        return 1;
    }
    for (i = 0; i < l->count; i++) {
        UiSpriteGroup *g = &groups[l->elems[i].group];

        for (j = 0; j < g->count; j++) {
            UiSprite *e = &g->sprites[j];

            e->tex = 0;
            if (e->hash != -1 && e->hash != 0) {
                if (file) {
                    e->tex = Tex_Find(e->hash, file);
                } else {
                    e->tex = Tex_FindByHash(e->hash);
                }
            }
        }
    }
    return 0;
}

void MenuStack_Clear(void) {
    menu_sbss_002020E0 = 0;
}

s32 MenuStack_Pop(void) {
    menu_sbss_002020E0--;
    return menu_bss_00497B60[menu_sbss_002020E0];
}

void MenuStack_Push(s32 v) {
    menu_bss_00497B60[menu_sbss_002020E0] = v;
    menu_sbss_002020E0++;
}

void Camera_SetShake(void *arg0) {
    (*menu_bss_004A0B10) = M2C_FIELD(arg0, f32 *, 0);
    (*menu_bss_004A0B14) = M2C_FIELD(arg0, f32 *, 4);
    (*menu_bss_004A0B18) = M2C_FIELD(arg0, f32 *, 8);
    (*menu_bss_004A0B1C) = M2C_FIELD(arg0, f32 *, 0xC);
}

void Menu_Draw(void) {
    UiColor s;

    GsPkt_SetLayer(5, 0);
    GsPkt_BeginAD();
    GsPkt_SetReg(0x42, 0x44);
    GsPkt_Flush();
    Menu_DrawSlider(menu_sdata_00201CF0 != 0x12 && menu_sdata_00201CF0 != 0x28, &menu_sbss_0020210C,
            0.0f, 64.0f, 4.0f);
    Menu_DrawSlider(menu_bss_004A0B20.unk_14.f.b4, &menu_sbss_00202114, 0.0f, 128.0f, 2.0f);
    if (menu_bg_handlers_001F2930[menu_sdata_00201CF0] != NULL) {
        D_004A0AE8[0] = 0;
        D_004A0AEC[0] = 0;
        menu_bg_handlers_001F2930[menu_sdata_00201CF0](&menu_bss_004A0B20);
        Ui_BeginSprites();
    }
    Menu_UpdateFades();
    Menu_DrawHelpText(menu_sdata_00201CF0, menu_bss_004A0B20.unk_C);
    Ui_BeginSprites();
    if (menu_draw_handlers_001F2880[menu_sdata_00201CF0] != NULL) {
        D_004A0AE8[0] = 0;
        D_004A0AEC[0] = 0;
        menu_draw_handlers_001F2880[menu_sdata_00201CF0](&menu_bss_004A0B20);
        Ui_BeginSprites();
    }
    if (!menu_bss_004A0B20.unk_14.f.b3) {
        Menu_DrawSlider(menu_bss_004A0B20.unk_A, &menu_sbss_00202110, 0.0f, 64.0f, 4.0f);
        if (menu_bss_004A0B20.unk_A) {
            menu_draw_handlers_001F2880[0](&menu_bss_004A0B20);
            Menu_DrawBackground(0);
            Ui_BeginSprites();
        }
        Pause_Update(&menu_bss_004A0B20);
        Menu_DrawBackground(0);
        Ui_BeginSprites();
        ScreenFx_DrawBars((Option_GetBrightness() - 0x20) * 2 + 0x80);
        if (!(menu_bss_004A0B1C[0] <= 0.0f)) {
            s.b[0] = (s32)(menu_bss_004A0B10[0] / 2.0f);
            s.b[1] = (s32)(menu_bss_004A0B14[0] / 2.0f);
            s.b[2] = (s32)(menu_bss_004A0B18[0] / 2.0f);
            s.b[3] = (s32)(menu_bss_004A0B1C[0] / 2.0f);
            Ui_DrawSpriteRotated(0, menu_data_001F27B0, menu_data_001F27C0, &s, 0.0f, 0);
            Ui_BeginSprites();
        }
    } else {
        menu_bss_004A0B20.unk_14.f.b3 = 0;
    }
    GsPkt_EndLayer();
}

static void Menu_Update(void) {
    Menu_SaveOptions();
    Menu_WaitLoad(&menu_bss_004A0B20);
    switch (menu_bss_004A0B20.event) {
    case 0:
        menu_bss_004A0B20.buttons = 0;
        break;
    case 31:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
        break;
    }
    if (menu_bss_004A0B20.unk_B == 0) {
        menu_update_handlers_001F27D0[menu_sdata_00201CF0](&menu_bss_004A0B20);
    }
    if (menu_bss_004A0B20.unk_A != 0) {
        menu_update_handlers_001F27D0[0](&menu_bss_004A0B20);
    }
    menu_bss_004A0B20.buttons = 0;
    Menu_HandleEvent(&menu_bss_004A0B20);
    Strm_Update();
    Menu_RestoreOptions();
}

void Menu_SetFlags(s32 arg0) {
    menu_sbss_002020F0 |= arg0;
}

s32 Menu_GetMode(void) {
    return menu_bss_004A0B20.unk_8;
}

void Menu_SetSubMode(s32 arg0) {
    if (menu_sdata_00201CF0 == 0x12) {
        menu_bss_004A0B20.unk_F = arg0;
    }
}

void Menu_Open(u8 arg0) {
    menu_bss_004A0B20.unk_8 = arg0;
    menu_bss_004A0B20.unk_9 = 0;
    menu_bss_004A0B20.event = 0x1F;
    menu_bss_004A0B20.se_volume = 0x7F;
    menu_bss_004A0B20.unk_F = 0;
    menu_bss_004A0B20.unk_C = 0;
    menu_bss_004A0B20.unk_14.w = 0;
    Ui_SetAlphaClamped(0x80);
    Hud_Reset(&menu_bss_004A0B20);
    GameOver_Reset(&menu_bss_004A0B20);
    ItemMenu_Reset(&menu_bss_004A0B20);
    Equip_Reset(&menu_bss_004A0B20);
    Msg_Close();
    (*menu_bss_004A0B10) = 0;
    (*menu_bss_004A0B14) = 0;
    (*menu_bss_004A0B18) = 0;
    (*menu_bss_004A0B1C) = 0;
}

static void Menu_SetPool(MemPool *pool) {
    menu_bss_004A0B20.pool = pool;
}

/* .bss, from the top down (CodeWarrior writes it in reverse) */

static void Menu_HandleEvent(MenuEvent *ev) {
    switch (ev->event) {
    case 0:
        ev->event = 0x16;
        break;
    case 0x19:
        if (menu_sdata_00201CF4 != ev->event) {
            D_004A0AE0[0] = 0;
            D_004A0AF0[0] = 3;
            menu_sbss_002020D8 = hud_draw_sbss_002020D4;
        }
        ev->event = 0x1B;
        break;
    case 0x1A:
        ev->event = 0x1C;
        break;
    case 0x1B:
        if (!(menu_sbss_00202108 <= 5.0f)) {
            menu_sbss_00202108 = 0.0f;
            ev->event = 0;
        } else {
            menu_sbss_00202108 += 1.0f;
        }
        break;
    case 0x1C:
        if (!(menu_sbss_00202108 <= 12.0f)) {
            menu_sbss_00202108 = 0.0f;
            ev->event = 0x1E;
        } else {
            menu_sbss_00202108 += 1.0f;
        }
        break;
    case 0x1E:
        ev->event = 0x1F;
        break;
    case 0x21:
        menu_sbss_002020D8 = hud_draw_sbss_002020D4;
        ev->event = 0x16;
        break;
    case 0x20:
        break;
    }
    menu_sdata_00201CF4 = ev->event;
}

static void Menu_DrawSlider(s32 arg0, f32 *arg1, f32 min, f32 max, f32 step) {
    f32 v = *arg1;
    UiColor s = { 0 };

    if (arg0 != 0) {
        v += step;
        if (v > max) {
            v = max;
        }
    } else {
        v -= step;
        if (v < min) {
            v = min;
        }
    }
    s.b[3] = (s32)v;
    *arg1 = v;
    if (s.b[3] > 0) {
        Ui_DrawSpriteRotated(0, menu_data_001F27B0, menu_data_001F27C0, &s, 0.0f, 0);
        Ui_BeginSprites();
    }
}

static void Pause_Update(MenuEvent *arg0) {
    UiColor s = { 0 };

    if (arg0->unk_14.f.b2) {
        menu_sbss_00202104 += 4.0f;
        if (menu_sbss_00202104 > 128.0f) {
            MenuStack_Clear();
            Save_ParseOptions((s32)Menu_GetStateBuf(1));
            Save_ParseOptionsB((s32)Menu_GetStateBuf(0));
            Game_RequestMode12A();
            Strm_Stop();
            menu_data_001F29EC[0] = -2.89f;
            menu_data_001F29E8[0] = -2.89f;
            menu_data_001F29E4[0] = -2.89f;
            menu_data_001F29E0[0] = -2.89f;
            menu_bss_004A0B20.unk_14.f.b2 = 0;
        }
    } else if (menu_bss_004A0B20.unk_14.f.b0) {
        menu_sbss_00202104 += 4.0f;
        if (menu_sbss_00202104 > 128.0f) {
            MenuStack_Clear();
            Game_RequestExit(0);
            Save_InitOptions();
            Strm_Stop();
            menu_data_001F29EC[0] = -2.89f;
            menu_data_001F29E8[0] = -2.89f;
            menu_data_001F29E4[0] = -2.89f;
            menu_data_001F29E0[0] = -2.89f;
            menu_bss_004A0B20.unk_14.f.b0 = 0;
        }
    } else if (menu_bss_004A0B20.unk_14.f.b1) {
        menu_sbss_00202104 += 4.0f;
        if (menu_sbss_00202104 > 128.0f) {
            MenuStack_Clear();
            Game_RequestExit(1);
            menu_data_001F29EC[0] = -2.89f;
            menu_data_001F29E8[0] = -2.89f;
            menu_data_001F29E4[0] = -2.89f;
            menu_data_001F29E0[0] = -2.89f;
            menu_bss_004A0B20.unk_14.f.b0 = 0;
        }
    } else {
        menu_sbss_00202104 -= 4.0f;
        if (menu_sbss_00202104 < 0.0f) {
            menu_sbss_00202104 = 0.0f;
        }
    }
    s.b[3] = (s32)menu_sbss_00202104;
    if (s.b[3] > 0) {
        Ui_DrawSpriteRotated(0, menu_data_001F27B0, menu_data_001F27C0, &s, 0.0f, 0);
        Ui_BeginSprites();
    }
}

static void Menu_UpdateFades(void) {
    s32 bit;
    f32 *p;

    bit = 1;
    p = menu_data_001F29E0;
    do {
        if (menu_sbss_002020F0 & bit) {
            *p = Approachf(*p, -0.01f, 3.5f);
        } else {
            *p = Approachf(*p, -2.89f, 3.5f);
        }
        bit += bit;
        p++;
    } while (bit < 0x10);
    if (!(fabsf(menu_data_001F29E0[0] - -2.89f) <= 0.005f)) {
        Menu_FadeListB(0.7f + menu_data_001F29E0[0]);
    }
    if (!(fabsf(menu_data_001F29E4[0] - -2.89f) <= 0.005f)) {
        Menu_FadeListA(-menu_data_001F29E4[0]);
    }
    if (!(fabsf(menu_data_001F29E8[0] - -2.89f) <= 0.005f)) {
        Menu_FadeListD(menu_data_001F29E8[0]);
    }
    if (!(fabsf(menu_data_001F29EC[0] - -2.89f) <= 0.005f)) {
        Menu_FadeListC(-menu_data_001F29EC[0]);
    }
    menu_sbss_002020F0 = 0;
}

static void Menu_WaitLoad(MenuEvent *ev) {
    s64 v;

    if (ev->event == 0x1F) {
        if (Ui_IsImageLoading() != 0) {
            return;
        }
        ev->event = 0x19;
        menu_sdata_00201CF0 = ev->unk_8;
    }
    ev->buttons = D_0031723A[0] | map_command_bss_00317238[0];
    v = 0;
    if (player_bss_00317244[0] < -0.9f && !(menu_bss_00317230[0] & 0x80)) {
        v |= 0x80;
    }
    if (!(player_bss_00317244[0] <= 0.9f) && !(menu_bss_00317230[0] & 0x20)) {
        v |= 0x20;
    }
    if (player_bss_00317248[0] < -0.9f && !(menu_bss_00317230[0] & 0x10)) {
        v |= 0x10;
    }
    if (!(player_bss_00317248[0] <= 0.9f) && !(menu_bss_00317230[0] & 0x40)) {
        v |= 0x40;
    }
    if (v != 0) {
        if (menu_sbss_002020F8 == v) {
            menu_sbss_00202100++;
        } else {
            menu_sbss_002020F8 = v;
            menu_sbss_00202100 = 0;
        }
        if (menu_sbss_00202100 != 0) {
            if (menu_sbss_00202100 > 0xC) {
                goto f;
            }
        } else {
f:
            if (menu_sbss_00202100 % 4 == 0) {
                ev->buttons |= v;
            }
        }
    } else {
        menu_sbss_002020F8 = v;
    }
}

/* .data */
MenuHandler menu_bg_handlers_001F2930[44] = { 0, 0, 0, 0, 0, Credits_DrawBg, Credits_DrawBg, 0, 0,
    Option_DrawFrame, 0, Option_DrawFrame, 0, Option_DrawFrame, 0, 0, 0, Hud_DrawMain, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

f32 menu_data_001F29E0[4] = { -2.89f, -2.89f, -2.89f, -2.89f };
s32 menu_sdata_00201CF0 = -1;
s32 menu_sdata_00201CF4 = -1;
