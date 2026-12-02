#include "game/ui.h"
#include "game/math.h"
#include "game/data.h"
#include "game/core.h"
#include "game/sound.h"
#include "game/map.h"

static void Databook_Update(MenuEvent *arg0);
static void DbCharProc_Layout(s32 i, UiAnimDraw *a1, UiAnimList *a2);

/* .data */
/* .rodata */
const char databook_rodata_001FD268[0x8] = { 0, 0, 0, 0, 0, 0, 0, 0 };

UiAnimKey databook_data_001F2E00[8] = { { -3.0f, 4006 }, { -2.0f, 4005 }, { -1.0f, 4004 },
    { 0.0f, 4003 }, { 1.0f, 4002 }, { 2.0f, 4001 }, { 3.0f, 4000 }, { 0.0f, 0 } };

UiAnimDraw databook_data_001F2E40 = { 0, 5, 0, databook_data_001F2E00, 7, -3.0f, 0, 0 };
s32 databook_data_001F2E60[0x4] = { 0, 1, 2, 0 };
MsgTable **databook_sbss_00202180;
ItemList *databook_sbss_0020217C;
ItemList **databook_sbss_00202178;
s16 *databook_sbss_00202174;
s16 **databook_sbss_00202170;
DbMapStat **databook_sbss_0020216C;
DbCharTable **databook_sbss_00202168;
TextTable **databook_sbss_00202164;
TextTable **databook_sbss_00202160;
TextTable **databook_sbss_0020215C;
MemPool *volatile databook_sbss_00202158;
s32 databook_sbss_00202154;

static inline const char *help_text(s32 id) {
    u32 i;
    MsgEntry *e;
    MsgTable *t;

    t = *databook_sbss_00202180;
    if (t == NULL) {
        return NULL;
    }
    for (e = t->entries, i = 0; i < t->hdr.count; i++, e++) {
        if (e->id == id) {
            return (const char *)t + e->text;
        }
    }
    return NULL;
}

static inline TextTable *dbmap_table(void) {
    if (databook_sbss_0020215C != NULL) {
        return *databook_sbss_0020215C;
    }
    return NULL;
}

static inline TextTable *dbchar_table(void) {
    if (databook_sbss_00202164 != NULL) {
        return *databook_sbss_00202164;
    }
    return NULL;
}

static inline char *entry_name(TextTable *t, s32 id) {
    TextEntry *e;
    u32 i;

    if (t == NULL) {
        return (char *)databook_rodata_001FD268;
    }
    e = t->entries;
    for (i = 0; i < t->hdr.count; i++, e++) {
        if (e->id == id) {
            return (char *)t + e->name;
        }
    }
    return (char *)databook_rodata_001FD268;
}

static inline char *entry_text(TextTable *t, s32 id) {
    TextEntry *e;
    u32 i;

    if (t == NULL) {
        return (char *)databook_rodata_001FD268;
    }
    e = t->entries;
    for (i = 0; i < t->hdr.count; i++, e++) {
        if (e->id == id) {
            return (char *)t + e->text;
        }
    }
    return (char *)databook_rodata_001FD268;
}

void Databook_Draw(MenuEvent *o) {
    UiColor col;

    Menu_SetFlags(4);
    if (o->unk_8 == 0x18) {
        databook_sdata_00201D30 = Approachf(databook_sdata_00201D30, -0.02f, 3.5f);
    } else {
        databook_sdata_00201D30 = Approachf(databook_sdata_00201D30, -2.99f, 3.5f);
    }
    if (!(databook_sdata_00201D30 <= -2.99f)) {
        col.w = 0x80FFFFFF;
        if (databook_sbss_00202154 >= 0) {
            Text_Draw(622.0f, 17.0f, help_text(databook_sbss_00202154 + 0x1E), 2, col, 1.0f);
        }
        UiAnim_UpdateAll();
    }
    Menu_DrawFrame(databook_sdata_00201D30, 1, 3, databook_sbss_00202154);
}

void Databook_UpdateWrap(MenuEvent *ev) {
    Databook_Update(ev);
}

const char *D_001F2E70[0x4] = { "MAP", "CREATURE", "ITEM" };

static const char *Databook_GetTab(s32 i) {
    if (i < 0 || i > 3) {
        return NULL;
    }
    return D_001F2E70[i];
}

static void Databook_Update(MenuEvent *arg0) {
    UiAnimDraw q;
    UiAnimList a;
    s32 n;
    s32 k;
    TextTable *t;
    u32 id;

    if (arg0->event == 0x19) {
        id = sound_sbss_002022B8 / 10;
        t = dbmap_table();
        if (t != NULL) {
            databook_sdata_00201D28 = entry_name(t, id);
            databook_sdata_00201D2C = entry_text(t, id);
            databook_sbss_00202154 = 0;
            q = databook_data_001F2E40;
            a.keys = databook_data_001F2E60;
            a.count = 3;
            a.lookup = Databook_GetTab;
            a.pos = -3.0f;
            a.place = DbCharProc_Layout;
            a.elem_of = 0;
            a.step = 0;
            UiAnim_Set(3, &q, &a);
            UiAnim_SetVisible(3, 1, 1);
            UiAnim_SetTarget(3, 1, databook_sbss_00202154);
        }
    }
    if (arg0->event == 0x16) {
        n = databook_sbss_00202154;
        k = n;
        if (arg0->buttons & 0x2000) {
            UiAnim_SetVisible(3, 0, 1);
            arg0->buttons &= ~0x2000;
            arg0->unk_8 = databook_sdata_00201D20[n];
            arg0->buttons = 0;
            arg0->event = 0x1F;
            Snd_PlaySe(0x69, arg0->se_volume);
        } else if (arg0->buttons & 0x4000) {
            UiAnim_SetVisible(3, 0, 1);
            arg0->unk_8 = 0x14;
            arg0->buttons = 0;
            arg0->event = 0x1F;
            Snd_PlaySe(0x69, arg0->se_volume);
        } else {
            if (arg0->buttons & 0x10) {
                k = n - 1;
            } else if (arg0->buttons & 0x40) {
                k = n + 1;
            }
            k = (k + 3) % 3;
            if (UiAnim_SetTarget(3, 0, n)) {
                if (k != databook_sbss_00202154) {
                    Snd_PlaySe(0x66, arg0->se_volume);
                }
                databook_sbss_00202154 = k;
            }
        }
    }
}

DbCharEntry *DbChar_Find(s32 id) {
    DbCharTable *t;
    DbCharEntry *e;
    u32 i;

    if (!databook_sbss_00202168) {
        return NULL;
    }
    t = *databook_sbss_00202168;
    e = t->entries;
    for (i = 0; i < t->hdr.count; i++, e++) {
        if (e->id == id) {
            return e;
        }
    }
    return NULL;
}

char *DbTable_GetText(TextTable *t, s32 id) {
    return entry_text(t, id);
}

char *DbTable_GetName(TextTable *t, s32 id) {
    return entry_name(t, id);
}

TextTable *DbItem_GetTable(void) {
    if (databook_sbss_00202160 != NULL) {
        return *databook_sbss_00202160;
    }
    return NULL;
}

TextTable *DbChar_GetTable(void) {
    return dbchar_table();
}

TextTable *DbMap_GetTable(void) {
    return dbmap_table();
}

char *DbChar_GetText(s32 id) {
    return entry_text(dbchar_table(), id);
}

char *DbChar_GetName(s32 id) {
    return entry_name(dbchar_table(), id);
}

s32 DbMap_GetEnemyCount(s32 id) {
    s32 i;
    DbMapStat *base = *databook_sbss_0020216C;
    DbMapStat *e = base;

    for (i = 0; i < 24; i++, e++) {
        if (id == e->id) {
            return base[i].total;
        }
    }
    return -1;
}

char *DbMap_GetText(s32 id) {
    return entry_text(dbmap_table(), id);
}

char *DbMap_GetLocationName(s32 id) {
    return entry_name(dbmap_table(), id);
}

const char *Msg_GetText(s32 id) {
    return help_text(id);
}

s32 ItemSort_GetEntry(s32 i, s32 *p) {
    s32 k = *p;

    if (k < 0) {
        k = databook_sbss_0020217C[i].count - 1;
    }
    if (k > databook_sbss_0020217C[i].count - 1) {
        k = 0;
    }
    *p = k;
    return databook_sbss_0020217C[i].items[k];
}

s32 ItemSort_GetItem(s32 i) {
    return databook_sbss_00202174[i];
}

void Databook_LoadRes(MemPool *pool) {
    u32 sp1C;

    databook_sbss_00202158 = pool;
    if (databook_sbss_0020215C == NULL) {
        Arc_LoadFile(File_HashName("menu/dbmap.txm"), databook_sbss_00202158,
                &databook_sbss_0020215C, &sp1C);
    }
    if (databook_sbss_00202164 == NULL) {
        Arc_LoadFile(File_HashName("menu/dbchar.txm"), databook_sbss_00202158,
                &databook_sbss_00202164, &sp1C);
    }
    if (databook_sbss_00202160 == NULL) {
        Arc_LoadFile(File_HashName("menu/dbitem.txm"), databook_sbss_00202158,
                &databook_sbss_00202160, &sp1C);
    }
    if (databook_sbss_00202180 == NULL) {
        Arc_LoadFile(File_HashName("menu/help.txm"), databook_sbss_00202158,
                &databook_sbss_00202180, &sp1C);
    }
    if (databook_sbss_00202168 == NULL) {
        Arc_LoadFile(File_HashName("menu/dbchar.sta"), databook_sbss_00202158,
                &databook_sbss_00202168, &sp1C);
    }
    if (databook_sbss_0020216C == NULL) {
        Arc_LoadFile(File_HashName("menu/dbmap.sta"), databook_sbss_00202158,
                &databook_sbss_0020216C, &sp1C);
    }
    if (databook_sbss_00202170 == NULL) {
        Arc_LoadFile(File_HashName("menu/itemsort.tbl"), databook_sbss_00202158,
                &databook_sbss_00202170, &sp1C);
        databook_sbss_00202174 = *databook_sbss_00202170;
    }
    if (databook_sbss_00202178 == NULL) {
        Arc_LoadFile(File_HashName("menu/itemmenu.tbl"), databook_sbss_00202158,
                &databook_sbss_00202178, &sp1C);
        databook_sbss_0020217C = *databook_sbss_00202178;
    }
}

static void DbCharProc_Layout(s32 i, UiAnimDraw *a1, UiAnimList *a2) {
    UiAnim *sp;
    f32 f;

    UiAnim_Get(3, &sp);
    if (i >= databook_sbss_00202154 - 3 && i <= databook_sbss_00202154 + 3) {
        f = a2->pos - (f32)i;
        databook_sdata_00201D24[i] = f;
        a1->t = f;
        return;
    }
    databook_sdata_00201D24[i] = -5.0f;
    a1->t = -5.0f;
}

/* .rodata */
u8 databook_sdata_00201D20[0x4] = { 0x19, 0x1a, 0x1b, 0 };
f32 *databook_sdata_00201D24 = (f32 *)equip_draw_bss_00496B60;
char *databook_sdata_00201D28 = (char *)databook_rodata_001FD268;
char *databook_sdata_00201D2C = (char *)databook_rodata_001FD268;
f32 databook_sdata_00201D30 = -2.99f;
