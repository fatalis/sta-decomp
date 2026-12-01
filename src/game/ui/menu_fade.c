#include "common.h"
typedef struct { s32 idx; char p4[0x20]; f32 t; char rest[0x18]; } E;
typedef struct { u32 n; E *e; } L;
typedef struct { L *l[4]; } G;
G* MenuLayout_Get_1_00189050(s32 i);
void * MenuLayout_GetSub_1_00189020(s32);
void Ui_DrawElem_1_00182C10(void *, void *);

void Menu_FadeListA_0_00186E70(f32 t)
{
    u32 i;
    L *l;
    u8 *b;
    l = MenuLayout_Get_1_00189050(0)->l[3];
    b = MenuLayout_GetSub_1_00189020(0);
    for (i = 0; i < l->n; i++) {
        l->e[i].t = t;
        Ui_DrawElem_1_00182C10((void *)(&l->e[i]), (void *)(b + l->e[i].idx * 8));
    }
}

void Menu_FadeListB_0_00186F20(f32 t)
{
    u32 i;
    L *l;
    u8 *b;
    l = MenuLayout_Get_1_00189050(0)->l[2];
    b = MenuLayout_GetSub_1_00189020(0);
    for (i = 0; i < l->n; i++) {
        l->e[i].t = t;
        Ui_DrawElem_1_00182C10((void *)(&l->e[i]), (void *)(b + l->e[i].idx * 8));
    }
}

void Menu_FadeListC_0_00186FD0(f32 t)
{
    u32 i;
    L *l;
    u8 *b;
    l = MenuLayout_Get_1_00189050(0)->l[1];
    b = MenuLayout_GetSub_1_00189020(0);
    for (i = 0; i < l->n; i++) {
        l->e[i].t = t;
        Ui_DrawElem_1_00182C10((void *)(&l->e[i]), (void *)(b + l->e[i].idx * 8));
    }
}

void Menu_FadeListD_0_00187080(f32 t)
{
    u32 i;
    L *l;
    u8 *b;
    l = MenuLayout_Get_1_00189050(0)->l[0];
    b = MenuLayout_GetSub_1_00189020(0);
    for (i = 0; i < l->n; i++) {
        l->e[i].t = t;
        Ui_DrawElem_1_00182C10((void *)(&l->e[i]), (void *)(b + l->e[i].idx * 8));
    }
}
