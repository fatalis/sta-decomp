#include "game/gfx.h"

void Display_BuildProjection(Mtx *matrix, f32 screen_scale, f32 near_plane, f32 far_plane) {
    sceVu0UnitMatrix(matrix);
    matrix->m[1].y = matrix->m[0].x = screen_scale / 1024.0f;
    matrix->m[2].z = (far_plane + near_plane) / (far_plane - near_plane);
    matrix->m[3].z = far_plane * near_plane * -2.0f / (far_plane - near_plane);
    matrix->m[2].w = 1.0f;
    matrix->m[3].w = 0.0f;
}
