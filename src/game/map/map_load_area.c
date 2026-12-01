#include "game/data.h"
#include "sdk/libvu0.h"
#include "game/gfx.h"
#include "game/map.h"

typedef struct {
    u8 pad0[0x10];
    s32 x10;
    u8 pad14[4];
    MapObjArea **x18;
    u8 pad1C[4];
} Info;

extern s32 map_sbss_00201E80;

#define PP(i) (((MapObjArea ***)(&map_sbss_00201E80 + 2))[i])

extern Vec gfx_build_view_matrices_bss_004B4BD0;

s32 Map_StreamGetResult(void *);
void Map_FreeArea(void *);

/* o, i and e each have one live range: the already-loaded branch reads the
 * area through *PP(n) instead of reusing o. Reusing o there turns the
 * loader's o into a late temporary and rotates the saved registers.
 * cur is declared last. */
void Map_LoadArea(MapObjArea *a0, MapAreaLink *k, s32 a2) {
    Info info;
    Vec v;
    Vec b0;
    Vec t;
    Vec b1;
    Vec t2;
    s16 side;
    MapObjArea *o2;
    s32 j;
    MapPointLight *e2;
    MapObjArea *o;
    s32 i;
    MapFog *e;
    s32 r;
    s16 n;
    Flags8 *f;
    s32 cur;

    side = -1;
    if (a0->id == k->id) {
        return;
    }
    if (((MapObjArea **)(&map_sbss_00201E80)[2]) &&
            *((MapObjArea **)(&map_sbss_00201E80)[2]) == a0) {
        side = 0;
    }
    if (((MapObjArea **)(&map_sbss_00201E80)[3]) &&
            *((MapObjArea **)(&map_sbss_00201E80)[3]) == a0) {
        side = 1;
    }
    n = !side;
    if ((&map_sbss_00201E80)[1] != n && PP(side)) {
        sceVu0CopyVector(&v, &(*PP(side))->offset);
        if (v.x != 0.0f || v.y != 0.0f || v.z != 0.0f) {
            gfx_build_view_matrices_sbss_002022C0 = 1;
            v.w = 0.0f;
            sceVu0CopyVector(&gfx_build_view_matrices_bss_004B4BD0, &v);
        }
    }
    if (((MapObjArea **)(&map_sbss_00201E80)[2])) {
        sceVu0CopyVector(&v, &(*((MapObjArea **)(&map_sbss_00201E80)[2]))->offset);
    }
    if (((MapObjArea **)(&map_sbss_00201E80)[3])) {
        sceVu0CopyVector(&v, &(*((MapObjArea **)(&map_sbss_00201E80)[3]))->offset);
    }
    cur = n;
    (&map_sbss_00201E80)[1] = cur;
    v.x = -1.0f * k->x;
    v.y = -1.0f * k->y;
    v.z = -1.0f * k->z;
    v.w = 0.0f;
    if (PP(n)) {
        if (k->id == (*PP(n))->id) {
            return;
        }
        f = &(*PP(n))->flags;
        if (!f->f.b3) {
            f->f.b3 = 1;
            return;
        }
        LightGroup_Clear(cur);
        PointLightGroup_Clear(cur);
        Map_FreeArea((void *)(PP(n)));
        PP(n) = 0;
        return;
    }
    r = Map_StreamGetResult((void *)(&info));
    if (info.x10 != -1) {
        if (info.x10 == k->id) {
            if (a2 != 0 && (u8)r != 0 && (u8)r != 2) {
                Map_StreamStart();
                PP(n) = info.x18;
                o = *PP(n);
                sceVu0CopyVector(&b0, &o->offset);
                LightGroup_Clear(cur);
                for (i = 0; i < o->fog_count; i++) {
                    e = &o->fog[i];
                    if (e->kind == 0) {
                        sceVu0CopyVector(&t, &e->pos);
                        sceVu0AddVector(&t, &t, &b0);
                        t.w = e->pos.w;
                        Light_Add(cur, &t, &e->color, &e->range, t.w, e->color.w, e->unk_30,
                                e->unk_34);
                    }
                }
                o2 = *PP(n);
                sceVu0CopyVector(&b1, &o2->offset);
                PointLightGroup_Clear(cur);
                for (j = 0; j < o2->eff_count; j++) {
                    e2 = &o2->eff[j];
                    sceVu0CopyVector(&t2, &e2->pos);
                    sceVu0AddVector(&t2, &t2, &b1);
                    t2.w = e2->pos.w;
                    PointLight_Add(cur, &t2, t2.w, e2->unk_18, e2->unk_10, e2->unk_14, e2->unk_1C,
                            e2->unk_1D, e2->unk_1E, e2->unk_1F, e2->unk_20, e2->unk_22);
                }
            }
        } else {
            Map_FreeArea((void *)(info.x18));
            info.x18 = 0;
            Map_StreamFlush();
        }
    } else {
        Map_RequestArea(k->id, (f32 *)(&v), (s32)(0));
    }
}
