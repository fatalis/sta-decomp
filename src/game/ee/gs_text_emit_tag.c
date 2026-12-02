#include "game/ee.h"

typedef union {
    s128 q;
    s32 w[4];
} Q;

void GsText_EmitTag(GsTextVertex *vert) {
    s32 i;
    Q xyz;
    f32 y;
    s32 **xyz_slot;
    s32 *xyz_dst;
    GsTextState *state;

    for (i = 0; i < 4; i++, vert++) {
        gs_text->cursor.w[0] = vert->uv.w[0];
        gs_text->cursor.w[1] = vert->uv.w[1];
        gs_text->cursor.w[2] = 0x3F800000;
        {
            s32 **uv_slot = &gs_text->cursor.w;
            s32 *uv_dst = *uv_slot;

            uv_dst[3] = 0;
            uv_dst += 4;
            *uv_slot = uv_dst;
        }
        xyz.w[0] = (vert->pos[0] + 1728.0f) * 16.0f;
        y = 224.0f - vert->pos[1];
        state = gs_text;
        if (state->u.flags & (0x8000ULL << 36)) {
            y *= 0.5f;
        }
        xyz.w[1] = (2048.0f - y) * 16.0f;
        xyz.w[2] = 0x1000000;
        xyz.w[3] = 0;
        xyz_slot = &state->cursor.w;
        xyz_dst = *xyz_slot;
        *(s128 *)xyz_dst = xyz.q;
        xyz_dst += 4;
        *xyz_slot = xyz_dst;
    }
}
