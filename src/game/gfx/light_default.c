#include "game/math.h"
#include "game/gfx.h"
#include "sdk/libvu0.h"

Vec light_default_data_001F2060 = { 1.0f, 0.0f, 0.0f, 0.0f };
Vec default_light_ambient[1] = { { 2.0f, 0.0f, 1.0f, 0.0f } };

Vec default_light_dirs[0x4] = { 0.0f, -90.0f, 0.0f, 0.7f, 0.0f, 0.0f, 0.0f, 0.7f, 0.0f, 0.0f, 0.0f,
    -1.0f, 0.0f, 0.0f, 0.0f, -1.0f };

Vec default_light_colors[0x4] = { 128.0f, 128.0f, 128.0f, 128.0f, 1.0f, 1.0f, 1.0f, 128.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };

#define DEG(d) (PI * (d) / 180.0f)

void Light_BuildModelLights(MdlLights *out, Vec *dir0, Vec *dir1, Vec *dir2, Vec *dir3, Vec *col0,
        Vec *col1, Vec *col2, Vec *col3, Vec *ambient, Vec *extra) {
    Mtx rot0;
    Mtx rot1;
    Mtx rot2;
    Mtx rot3;

    sceVu0RotMatrixZ(&rot0, &mtx_identity, WRAP(DEG(dir0->y)));
    sceVu0RotMatrixY(&rot0, &rot0, WRAP(DEG(dir0->x)));
    out->dir[0][0] = rot0.m[0].x;
    out->dir[0][1] = rot0.m[0].y;
    out->dir[0][2] = rot0.m[0].z;
    out->dir[0][3] = dir0->w;
    sceVu0CopyVector(&out->col[0], col0);
    sceVu0RotMatrixZ(&rot1, &mtx_identity, WRAP(DEG(dir1->y)));
    sceVu0RotMatrixY(&rot1, &rot1, WRAP(DEG(dir1->x)));
    out->dir[1][0] = rot1.m[0].x;
    out->dir[1][1] = rot1.m[0].y;
    out->dir[1][2] = rot1.m[0].z;
    out->dir[1][3] = dir1->w;
    sceVu0CopyVector(&out->col[1], col1);
    sceVu0RotMatrixZ(&rot2, &mtx_identity, WRAP(DEG(dir2->y)));
    sceVu0RotMatrixY(&rot2, &rot2, WRAP(DEG(dir2->x)));
    out->dir[2][0] = rot2.m[0].x;
    out->dir[2][1] = rot2.m[0].y;
    out->dir[2][2] = rot2.m[0].z;
    out->dir[2][3] = dir2->w;
    sceVu0CopyVector(&out->col[2], col2);
    sceVu0RotMatrixZ(&rot3, &mtx_identity, WRAP(DEG(dir3->y)));
    sceVu0RotMatrixY(&rot3, &rot3, WRAP(DEG(dir3->x)));
    out->dir[3][0] = rot3.m[0].x;
    out->dir[3][1] = rot3.m[0].y;
    out->dir[3][2] = rot3.m[0].z;
    out->dir[3][3] = dir3->w;
    sceVu0CopyVector(&out->col[3], col3);
    sceVu0CopyVector(&out->amb, ambient);
    sceVu0CopyVector(&out->unk_90, extra);
}

#define DEG(d) (PI * (d) / 180.0f)

void Light_UpdateDefaultLights(void) {
    Mtx rot;
    s32 i;

    for (i = 0; i < 4; i++) {
        sceVu0RotMatrixZ(&rot, &mtx_identity, WRAP(DEG(default_light_dirs[i].y)));
        sceVu0RotMatrixY(&rot, &rot, WRAP(DEG(default_light_dirs[i].x)));
        default_lights.dir[i][0] = rot.m[0].x;
        default_lights.dir[i][1] = rot.m[0].y;
        default_lights.dir[i][2] = rot.m[0].z;
        default_lights.dir[i][3] = default_light_dirs[i].w;
        default_lights.col[i][0] = default_light_colors[i].x;
        default_lights.col[i][1] = default_light_colors[i].y;
        default_lights.col[i][2] = default_light_colors[i].z;
    }
    matrix_from_data_001F2110.x = light_default_data_001F2060.x;
    matrix_from_data_001F2110.y = light_default_data_001F2060.y;
    matrix_from_data_001F2110.z = light_default_data_001F2060.z;
    matrix_from_data_001F2110.w = light_default_data_001F2060.w;
    default_lights.amb[0] = default_light_ambient[0].x;
    default_lights.amb[1] = default_light_ambient[0].y;
    default_lights.amb[2] = default_light_ambient[0].z;
    default_lights.amb[3] = default_light_ambient[0].w;
    sceVu0CopyVector(&default_lights.unk_90, &matrix_from_data_001F2100);
}

Vec matrix_from_data_001F2100 = { 1.0f, 0.0f, 0.0f, 128.0f };
Vec matrix_from_data_001F2110 = { 1.0f, 0.0f, 1.0f, 0.0f };
MdlLights default_lights;
