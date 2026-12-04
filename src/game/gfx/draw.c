#include "game/math.h"
#include "game/gfx.h"
#include "game/ee.h"
#include "sdk/string.h"
#include "sdk/math.h"

typedef struct {
    s32 x, y, z, w;
} DrawVec;

/* Draw_Prim's triangle: screen positions (GS fixed point, z times 16), PRIM, texture
 * coordinates and colours; Draw_Rect and Draw_Sprite fill a fourth corner it does not read. */
typedef struct {
    DrawVec pos[4]; /* 0x00 */
    u32 prim; /* 0x40 GS PRIM: IIP, TME, ABE, FST */
    u8 pad_44[0xC];
    DrawVec uv[3]; /* 0x50 */
    u32 col[4]; /* 0x80 RGBA */
} DrawTri;

/* Two projected points (Vu0_ProjectToScreen), a GS mode and their colours. */
typedef struct {
    Vec a;
    Vec b;
    s32 mode;
    u32 c0;
    u32 c1;
    s32 pad;
} DrawLine;

static void Draw_Prim(DrawTri *tri);

void Draw_Rect(s32 left, s32 top, s32 right, s32 bottom, s32 col) {
    DrawTri tri;
    s32 x0, y0, x1, y1;

    tri.prim = 0x46;
    tri.col[0] = col;
    tri.pos[0].z = 0;
    tri.pos[0].w = 0x10;
    tri.col[1] = col;
    tri.pos[1].z = 0;
    tri.pos[1].w = 0x10;
    tri.col[2] = col;
    tri.pos[2].z = 0;
    tri.pos[2].w = 0x10;
    tri.col[3] = col;
    tri.pos[3].z = 0;
    tri.pos[3].w = 0x10;
    x0 = left * 16 + 0x6C00;
    y0 = top * 16 + 0x7200;
    x1 = right * 16 + 0x6C00;
    y1 = bottom * 16 + 0x7200;
    tri.pos[0].x = x0;
    tri.pos[0].y = y0;
    tri.pos[1].x = x1;
    tri.pos[1].y = y0;
    tri.pos[2].x = x0;
    tri.pos[2].y = y1;
    Draw_Prim(&tri);
    tri.pos[0].x = x1;
    tri.pos[0].y = y0;
    tri.pos[1].x = x1;
    tri.pos[1].y = y1;
    tri.pos[2].x = x0;
    tri.pos[2].y = y1;
    Draw_Prim(&tri);
}

void Draw_Sprite(SpriteRect *rect) {
    DrawTri tri;

    tri.prim = (u64)6 | ((u64)rect->gouraud << 3) | ((u64)rect->textured << 4) | ((u64)0 << 5) |
               ((u64)rect->blend << 6) | ((u64)0 << 7) | ((u64)1 << 8);
    tri.col[0] = rect->color;
    tri.pos[0].z = 0;
    tri.pos[0].w = 0x10;
    tri.col[1] = rect->color;
    tri.pos[1].z = 0;
    tri.pos[1].w = 0x10;
    tri.col[2] = rect->color;
    tri.pos[2].z = 0;
    tri.pos[2].w = 0x10;
    tri.col[3] = rect->color;
    tri.pos[3].z = 0;
    tri.pos[3].w = 0x10;
    tri.pos[0].x = rect->x0;
    tri.pos[0].y = rect->y0;
    tri.pos[1].x = rect->x1;
    tri.pos[1].y = rect->y0;
    tri.pos[2].x = rect->x0;
    tri.pos[2].y = rect->y1;
    if (rect->textured) {
        tri.uv[0].x = rect->u0;
        tri.uv[0].y = rect->v0;
        tri.uv[1].x = rect->u1;
        tri.uv[1].y = rect->v0;
        tri.uv[2].x = rect->u0;
        tri.uv[2].y = rect->v1;
    }

    Draw_Prim(&tri);
    tri.pos[0].x = rect->x1;
    tri.pos[0].y = rect->y0;
    tri.pos[1].x = rect->x1;
    tri.pos[1].y = rect->y1;
    tri.pos[2].x = rect->x0;
    tri.pos[2].y = rect->y1;
    if (rect->textured) {
        tri.uv[0].x = rect->u1;
        tri.uv[0].y = rect->v0;
        tri.uv[1].x = rect->u1;
        tri.uv[1].y = rect->v1;
        tri.uv[2].x = rect->u0;
        tri.uv[2].y = rect->v1;
    }

    Draw_Prim(&tri);
}

static void Draw_Prim(DrawTri *tri) {
    Qword qw;
    Qword *dst;
    u32 prim;
    u32 col;

    if (tri->pos[0].z < 0 || tri->pos[0].z > 0xFFFF0) {
        return;
    }

    if (tri->pos[1].z < 0 || tri->pos[1].z > 0xFFFF0) {
        return;
    }

    if (tri->pos[2].z < 0 || tri->pos[2].z > 0xFFFF0) {
        return;
    }

    qw.q = 0;
    prim = tri->prim;
    if (prim & 0x10) {
        dst = GsPkt_Alloc(12);
        qw.w[0] = 0x1000000B;
        qw.w[3] = 0x6C0AC000;
        dst[0] = qw;
        if (!(tri->prim & 0x100)) {
            qw.d[0] = ((u64)(u32)(prim & ~6 | 3) << 47) | (0x8001 | ((u64)0x90004000 << 32));
            qw.d[1] = 0x21521521 | ((u64)5 << 32);
            dst[1] = qw;
            col = tri->col[0];
            qw.w[0] = col & 0xFF;
            qw.w[1] = (col >> 8) & 0xFF;
            qw.w[2] = (col >> 16) & 0xFF;
            qw.w[3] = (col >> 24) & 0xFF;
            dst[2] = qw;
            qw.w[0] = tri->uv[0].x;
            qw.w[1] = tri->uv[0].y;
            qw.w[2] = tri->uv[0].z;
            qw.w[3] = 0;
            dst[3] = qw;
            qw.w[0] = tri->pos[0].x;
            qw.w[1] = tri->pos[0].y;
            qw.w[2] = tri->pos[0].z >> 4;
            qw.w[3] = 0x8000;
            dst[4] = qw;
            col = tri->col[1];
            qw.w[0] = col & 0xFF;
            qw.w[1] = (col >> 8) & 0xFF;
            qw.w[2] = (col >> 16) & 0xFF;
            qw.w[3] = (col >> 24) & 0xFF;
            dst[5] = qw;
            qw.w[0] = tri->uv[1].x;
            qw.w[1] = tri->uv[1].y;
            qw.w[2] = tri->uv[1].z;
            qw.w[3] = 0;
            dst[6] = qw;
            qw.w[0] = tri->pos[1].x;
            qw.w[1] = tri->pos[1].y;
            qw.w[2] = tri->pos[1].z >> 4;
            qw.w[3] = 0x8000;
            dst[7] = qw;
            col = tri->col[2];
            qw.w[0] = col & 0xFF;
            qw.w[1] = (col >> 8) & 0xFF;
            qw.w[2] = (col >> 16) & 0xFF;
            qw.w[3] = (col >> 24) & 0xFF;
            dst[8] = qw;
            qw.w[0] = tri->uv[2].x;
            qw.w[1] = tri->uv[2].y;
            qw.w[2] = tri->uv[2].z;
            qw.w[3] = 0;
            dst[9] = qw;
            qw.w[0] = tri->pos[2].x;
            qw.w[1] = tri->pos[2].y;
            qw.w[2] = tri->pos[2].z >> 4;
            qw.w[3] = 0;
            dst[10] = qw;
            dst += 11;
        } else {
            qw.d[0] = ((u64)(u32)(prim & ~6 | 3) << 47) | (0x8001 | ((u64)0x90004000 << 32));
            qw.d[1] = 0x31531531 | ((u64)5 << 32);
            dst[1] = qw;
            col = tri->col[0];
            qw.w[0] = col & 0xFF;
            qw.w[1] = (col >> 8) & 0xFF;
            qw.w[2] = (col >> 16) & 0xFF;
            qw.w[3] = (col >> 24) & 0xFF;
            dst[2] = qw;
            qw.w[0] = tri->uv[0].x;
            qw.w[1] = tri->uv[0].y;
            qw.d[1] = 0;
            dst[3] = qw;
            qw.w[0] = tri->pos[0].x;
            qw.w[1] = tri->pos[0].y;
            qw.w[2] = tri->pos[0].z >> 4;
            qw.w[3] = 0x8000;
            dst[4] = qw;
            col = tri->col[0];
            qw.w[0] = col & 0xFF;
            qw.w[1] = (col >> 8) & 0xFF;
            qw.w[2] = (col >> 16) & 0xFF;
            qw.w[3] = (col >> 24) & 0xFF;
            dst[5] = qw;
            qw.w[0] = tri->uv[1].x;
            qw.w[1] = tri->uv[1].y;
            qw.d[1] = 0;
            dst[6] = qw;
            qw.w[0] = tri->pos[1].x;
            qw.w[1] = tri->pos[1].y;
            qw.w[2] = tri->pos[1].z >> 4;
            qw.w[3] = 0x8000;
            dst[7] = qw;
            col = tri->col[2];
            qw.w[0] = col & 0xFF;
            qw.w[1] = (col >> 8) & 0xFF;
            qw.w[2] = (col >> 16) & 0xFF;
            qw.w[3] = (col >> 24) & 0xFF;
            dst[8] = qw;
            qw.w[0] = tri->uv[2].x;
            qw.w[1] = tri->uv[2].y;
            qw.d[1] = 0;
            dst[9] = qw;
            qw.w[0] = tri->pos[2].x;
            qw.w[1] = tri->pos[2].y;
            qw.w[2] = tri->pos[2].z >> 4;
            qw.w[3] = 0;
            dst[10] = qw;
            dst += 11;
        }
    } else {
        dst = GsPkt_Alloc(9);
        qw.w[0] = 0x10000008;
        qw.w[3] = 0x6C07C000;
        dst[0] = qw;
        qw.d[0] = ((u64)(u32)(prim & ~6 | 3) << 47) | (0x8001 | ((u64)0x60004000 << 32));
        qw.d[1] = 0x515151;
        dst[1] = qw;
        col = tri->col[0];
        qw.w[0] = col & 0xFF;
        qw.w[1] = (col >> 8) & 0xFF;
        qw.w[2] = (col >> 16) & 0xFF;
        qw.w[3] = (col >> 24) & 0xFF;
        dst[2] = qw;
        qw.w[0] = tri->pos[0].x;
        qw.w[1] = tri->pos[0].y;
        qw.w[2] = tri->pos[0].z >> 4;
        qw.w[3] = 0x8000;
        dst[3] = qw;
        col = tri->col[1];
        qw.w[0] = col & 0xFF;
        qw.w[1] = (col >> 8) & 0xFF;
        qw.w[2] = (col >> 16) & 0xFF;
        qw.w[3] = (col >> 24) & 0xFF;
        dst[4] = qw;
        qw.w[0] = tri->pos[1].x;
        qw.w[1] = tri->pos[1].y;
        qw.w[2] = tri->pos[1].z >> 4;
        qw.w[3] = 0x8000;
        dst[5] = qw;
        col = tri->col[2];
        qw.w[0] = col & 0xFF;
        qw.w[1] = (col >> 8) & 0xFF;
        qw.w[2] = (col >> 16) & 0xFF;
        qw.w[3] = (col >> 24) & 0xFF;
        dst[6] = qw;
        qw.w[0] = tri->pos[2].x;
        qw.w[1] = tri->pos[2].y;
        qw.w[2] = tri->pos[2].z >> 4;
        qw.w[3] = 0;
        dst[7] = qw;
        dst += 8;
    }

    qw.q = 0;
    qw.w[3] = vu1_prim_addr | 0x15000000;
    dst[0] = qw;
    GsPkt_CloseChain();
}

void Draw_CapsuleWire(void *mtx, u32 col, f32 length) {
    DrawLine ring;
    DrawLine spoke;
    DrawLine ring2;
    f32 sin_t[4];
    f32 cos_t[4];
    Vec ring_start;
    Vec ring_pt;
    Vec spoke_pt;
    Vec ring2_start;
    Vec ring2_pt;
    s32 i;
    s32 j;
    f32 angle;
    f32 angle2;
    s32 blend;
    f32 cx;
    f32 cy;

    blend = 0;
    if ((col >> 24) < 0x80) {
        blend = 1;
    }

    ring.c0 = col;
    ring.c1 = col;
    ring.mode = ((u64)blend << 6) | 2;
    memcpy(&ring2, &ring, 0x30);
    memcpy(&spoke, &ring, 0x30);
    Vu0_LoadMatrixVf1(mtx);
    for (i = 0, angle = 0.39269908f; i < 4; i++, angle += 0.39269908f) {
        sin_t[i] = sinf(angle);
        cos_t[i] = cosf(angle);
    }

    for (i = 0, angle = 0.0f; i < 7; i++, angle += 0.8975979f) {
        if (i != 0) {
            memcpy(&ring, &ring.b, 0x10);
        } else {
            cx = cosf(angle);
            cy = sinf(angle);
            ring_start.x = cx;
            ring_start.y = cy;
            ring_start.z = 0.0f;
            ring_start.w = 1.0f;
            Vu0_ProjectToScreen(&ring, &ring_start);
        }

        angle2 = 0.8975979f + angle;
        cx = cosf(angle2);
        cy = sinf(angle2);
        ring_pt.x = cx;
        ring_pt.y = cy;
        ring_pt.z = 0.0f;
        ring_pt.w = 1.0f;
        Vu0_ProjectToScreen(&ring.b, &ring_pt);
        for (j = 0; j < 4; j++) {
            if (j == 0) {
                memcpy(&spoke, &ring.b, 0x10);
            } else {
                memcpy(&spoke, &spoke.b, 0x10);
            }

            spoke_pt.x = ring_pt.x * cos_t[j];
            spoke_pt.y = ring_pt.y * cos_t[j];
            if (length < 0.0f) {
                spoke_pt.z = sin_t[j];
            } else {
                spoke_pt.z = -sin_t[j];
            }

            spoke_pt.w = 1.0f;
            Vu0_ProjectToScreen(&spoke.b, &spoke_pt);
        }

        if (length != 0.0f) {
            if (i != 0) {
                memcpy(&ring2, &ring2.b, 0x10);
            } else {
                sceVu0CopyVector(&ring2_start, &ring_start);
                ring2_start.z = length;
                Vu0_ProjectToScreen(&ring2, &ring2_start);
            }

            sceVu0CopyVector(&ring2_pt, &ring_pt);
            ring2_pt.z = length;
            Vu0_ProjectToScreen(&ring2.b, &ring2_pt);
            memcpy(&spoke, &ring, 0x10);
            memcpy(&spoke.b, &ring2, 0x10);
            for (j = 0; j < 4; j++) {
                if (j == 0) {
                    memcpy(&spoke, &ring2.b, 0x10);
                } else {
                    memcpy(&spoke, &spoke.b, 0x10);
                }

                spoke_pt.x = ring2_pt.x * cos_t[j];
                spoke_pt.y = ring2_pt.y * cos_t[j];
                if (length < 0.0f) {
                    spoke_pt.z = ring2_pt.z - sin_t[j];
                } else {
                    spoke_pt.z = ring2_pt.z + sin_t[j];
                }

                spoke_pt.w = 1.0f;
                Vu0_ProjectToScreen(&spoke.b, &spoke_pt);
            }
        } else {
            for (j = 0; j < 4; j++) {
                if (j == 0) {
                    memcpy(&spoke, &ring.b, 0x10);
                } else {
                    memcpy(&spoke, &spoke.b, 0x10);
                }

                spoke_pt.x = ring_pt.x * cos_t[j];
                spoke_pt.y = ring_pt.y * cos_t[j];
                spoke_pt.z = sin_t[j];
                spoke_pt.w = 1.0f;
                Vu0_ProjectToScreen(&spoke.b, &spoke_pt);
            }
        }
    }
}

void Draw_DebugCapsule(DrawCapsule *cap) {
    Mtx scale_mtx;
    Mtx basis;
    Mtx clip;
    Mtx world;

    sceVu0UnitMatrix(&scale_mtx);
    scale_mtx.m[0].x = cap->pos.w;
    scale_mtx.m[1].y = cap->pos.w;
    scale_mtx.m[2].z = cap->pos.w;
    sceVu0UnitMatrix(&basis);
    basis.m[0].x = 1.0f;
    basis.m[1].y = 1.0f;
    basis.m[2].z = 1.0f;
    sceVu0CopyVector(&basis.m[2], &cap->dir);
    basis.m[2].w = 0.0f;
    sceVu0CopyVector(&basis.m[1], &axis_y);
    sceVu0OuterProduct(&basis.m[0], &basis.m[1], &basis.m[2]);
    if (sqrtf(sceVu0InnerProduct(&basis.m[0], &basis.m[0])) < 1e-5f) {
        sceVu0CopyVector(&basis.m[0], &axis_x);
    } else {
        sceVu0Normalize(&basis.m[0], &basis.m[0]);
    }

    sceVu0OuterProduct(&basis.m[1], &basis.m[2], &basis.m[0]);
    if (sqrtf(sceVu0InnerProduct(&basis.m[1], &basis.m[1])) < 1e-5f) {
        sceVu0CopyVector(&basis.m[0], &axis_y);
    } else {
        sceVu0Normalize(&basis.m[1], &basis.m[1]);
    }

    sceVu0MulMatrix(&scale_mtx, &scale_mtx, &basis);
    sceVu0CopyVector(&scale_mtx.m[3], &cap->pos);
    scale_mtx.m[3].w = 1.0f;
    sceVu0MulMatrix(&world, &cap->m, &scale_mtx);
    sceVu0MulMatrix(&clip, (Mtx *)frame_mtx.world_screen, &world);
    Draw_CapsuleWire(&clip, cap->col, cap->dir.w / cap->pos.w);
}
