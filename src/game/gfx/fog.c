#include "game/data.h"
#include "game/math.h"
#include "game/gfx.h"
#include "sdk/libvu0.h"

extern f32 fog_data_001F2060[4];
extern Vec player_data_001F2080[0x4];
extern Vec player_data_001F20C0[0x4];

#define DEG(d) (PI * (d) / 180.0f)

void Fog_BuildPlanes(MdlLights *o, Vec *a, Vec *b, Vec *c, Vec *d, Vec *pa, Vec *pb, Vec *pc,
        Vec *q0, Vec *q1, Vec *q2) {
    Mtx m1;
    Mtx m2;
    Mtx m3;
    Mtx m4;

    sceVu0RotMatrixZ(&m1, &matrix_from_data_001F2170, WRAP(DEG(a->y)));
    sceVu0RotMatrixY(&m1, &m1, WRAP(DEG(a->x)));
    o->dir[0][0] = m1.m[0].x;
    o->dir[0][1] = m1.m[0].y;
    o->dir[0][2] = m1.m[0].z;
    o->dir[0][3] = a->w;
    sceVu0CopyVector(&o->col[0], pa);
    sceVu0RotMatrixZ(&m2, &matrix_from_data_001F2170, WRAP(DEG(b->y)));
    sceVu0RotMatrixY(&m2, &m2, WRAP(DEG(b->x)));
    o->dir[1][0] = m2.m[0].x;
    o->dir[1][1] = m2.m[0].y;
    o->dir[1][2] = m2.m[0].z;
    o->dir[1][3] = b->w;
    sceVu0CopyVector(&o->col[1], pb);
    sceVu0RotMatrixZ(&m3, &matrix_from_data_001F2170, WRAP(DEG(c->y)));
    sceVu0RotMatrixY(&m3, &m3, WRAP(DEG(c->x)));
    o->dir[2][0] = m3.m[0].x;
    o->dir[2][1] = m3.m[0].y;
    o->dir[2][2] = m3.m[0].z;
    o->dir[2][3] = c->w;
    sceVu0CopyVector(&o->col[2], pc);
    sceVu0RotMatrixZ(&m4, &matrix_from_data_001F2170, WRAP(DEG(d->y)));
    sceVu0RotMatrixY(&m4, &m4, WRAP(DEG(d->x)));
    o->dir[3][0] = m4.m[0].x;
    o->dir[3][1] = m4.m[0].y;
    o->dir[3][2] = m4.m[0].z;
    o->dir[3][3] = d->w;
    sceVu0CopyVector(&o->col[3], q0);
    sceVu0CopyVector(&o->amb, q1);
    sceVu0CopyVector(&o->unk_90, q2);
}

#define DEG(d) (PI * (d) / 180.0f)

void Fog_UpdatePlanes(void) {
    Mtx m;
    s32 i;

    for (i = 0; i < 4; i++) {
        sceVu0RotMatrixZ(&m, &matrix_from_data_001F2170, WRAP(DEG(player_data_001F2080[i].y)));
        sceVu0RotMatrixY(&m, &m, WRAP(DEG(player_data_001F2080[i].x)));
        glow_init_bss_0030D0E0.dir[i][0] = m.m[0].x;
        glow_init_bss_0030D0E0.dir[i][1] = m.m[0].y;
        glow_init_bss_0030D0E0.dir[i][2] = m.m[0].z;
        glow_init_bss_0030D0E0.dir[i][3] = player_data_001F2080[i].w;
        glow_init_bss_0030D0E0.col[i][0] = player_data_001F20C0[i].x;
        glow_init_bss_0030D0E0.col[i][1] = player_data_001F20C0[i].y;
        glow_init_bss_0030D0E0.col[i][2] = player_data_001F20C0[i].z;
    }
    matrix_from_data_001F2110.x = ((Vec *)fog_data_001F2060)[0].x;
    matrix_from_data_001F2110.y = ((Vec *)fog_data_001F2060)[0].y;
    matrix_from_data_001F2110.z = ((Vec *)fog_data_001F2060)[0].z;
    matrix_from_data_001F2110.w = ((Vec *)fog_data_001F2060)[0].w;
    glow_init_bss_0030D0E0.amb[0] = player_data_001F2070[0].x;
    glow_init_bss_0030D0E0.amb[1] = player_data_001F2070[0].y;
    glow_init_bss_0030D0E0.amb[2] = player_data_001F2070[0].z;
    glow_init_bss_0030D0E0.amb[3] = player_data_001F2070[0].w;
    sceVu0CopyVector(&glow_init_bss_0030D0E0.unk_90, &matrix_from_data_001F2100);
}

/* .data */
f32 fog_data_001F2060[4] = { 1.0f, 0.0f, 0.0f, 0.0f };
/* .data */
Vec player_data_001F2070[1] = { { 2.0f, 0.0f, 1.0f, 0.0f } };

/* .data */
Vec player_data_001F2080[0x4] = { 0.0f, -90.0f, 0.0f, 0.7f, 0.0f, 0.0f, 0.0f, 0.7f, 0.0f, 0.0f,
    0.0f, -1.0f, 0.0f, 0.0f, 0.0f, -1.0f };

Vec player_data_001F20C0[0x4] = { 128.0f, 128.0f, 128.0f, 128.0f, 1.0f, 1.0f, 1.0f, 128.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };

Vec matrix_from_data_001F2100 = { 1.0f, 0.0f, 0.0f, 128.0f };
Vec matrix_from_data_001F2110 = { 1.0f, 0.0f, 1.0f, 0.0f };
MdlLights glow_init_bss_0030D0E0;
