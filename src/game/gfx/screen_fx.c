#include "game/gfx.h"
#include "sdk/math.h"
#include "sdk/string.h"
#include "game/math.h"

Qword screen_fx_origin[0x1] = { { .f = { 0.0f, 0.0f, 0.0f, 1.0f } } };
Qword depth_clear_color = { .w = { 0, 0, 0, 0x3f800000 } };

static inline s32 ScreenFx_DrawBufAddr(void) {
    return gs_dbuff_index ? 0 : 0x1180;
}

void ScreenFx_ClearDepth(s32 depth) {
    Qword qw;
    Qword color;
    Qword *dst;
    u64 scissor;
    f32 top;
    u16 x;

    GsPkt_BeginAD();
    GsPkt_SetReg(0x3F, 0xFFFFFFFF);
    GsPkt_SetReg(0x4C, (s64)(ScreenFx_DrawBufAddr() / 32) | 0xA0000);
    GsPkt_SetReg(0x4E, 0x3A000118);
    top = letterbox_height;
    scissor = ((u64)top << 32) | 0x27F0000;
    GsPkt_SetReg(0x40, scissor | ((u64)(448.0f - top - 1.0f) << 48));
    GsPkt_SetReg(0x47, 0x32001);
    GsPkt_EndAD();
    dst = GsPkt_Alloc(0x20);
    qw.q = 0;
    qw.w[0] = 0x1000001F;
    qw.w[3] = 0x5000001F;
    dst[0].q = qw.q;
    qw.d[0] = ((u64)0x30834000 << 32) | 0x800A;
    qw.d[1] = 0x551;
    dst[1].q = qw.q;
    dst += 2;
    x = 0;
    do {
        color = depth_clear_color;
        qw.w[0] = 128.0f * color.f[0];
        qw.w[1] = 128.0f * color.f[1];
        qw.w[2] = 128.0f * color.f[2];
        qw.w[3] = 128.0f * color.f[3];
        dst[0].q = qw.q;
        qw.w[0] = (x + 0x6C0) << 4;
        qw.w[1] = 0x7200;
        qw.w[2] = depth;
        qw.w[3] = 0;
        dst[1].q = qw.q;
        qw.w[0] = (x + 0x700) << 4;
        qw.w[1] = 0x8E00;
        qw.w[2] = depth;
        qw.w[3] = 0;
        dst[2].q = qw.q;
        dst += 3;
        x += 0x40;
    } while (x < 0x280);

    GsPkt_Commit();
    Tex_FlushAll();
}

f32 *WaterWarp_GetColor(void) {
    return screen_effects.water_warp.color;
}

static inline void WaterWarpQ_SetXY(Qword *q, s32 y, s32 x) {
    q->w[0] = x;
    q->w[1] = y;
}

static inline void WaterWarpQ_SetUV(Qword *q, s32 y, s32 x, s32 gy, s32 gx) {
    q->w[0] = x + gx;
    q->w[1] = y + gy;
}

static inline s16 WaterWarp_Lerp(s32 a, s32 b) {
    return screen_effects.water_warp.scale * (a + screen_effects.water_warp.t * (b - a));
}

void WaterWarp_Draw(void) {
    Qword *dst;
    u8 j;
    u8 i;
    u8 l;
    u8 k;
    u8 m; /* walks the columns with l: retail keeps a second induction variable for the screen x */
    f32 top;
    u64 scissor;
    Qword qw;

    GsPkt_BeginAD();
    GsPkt_SetReg(0x3F, 0xFFFFFFFF);
    GsPkt_SetReg(0x4C, 0xA0118);
    GsPkt_SetReg(0x4E, ((u64)1 << 32) | 0x3A000118);
    GsPkt_SetReg(0x47, 0x31001);
    GsPkt_SetReg(0x40, ((u64)0xDF0000 << 32) | 0x27F0000);
    GsPkt_EndAD();
    dst = GsPkt_Alloc(9);
    qw.q = 0;
    qw.w[0] = 0x10000008;
    qw.w[3] = 0x50000008;
    dst[0].q = qw.q;
    qw.d[0] = ((u64)0x708B4000 << 32) | 0x8001;
    qw.d[1] = 0x53538E6;
    dst[1].q = qw.q;
    qw.d[0] = (s64)ScreenFx_DrawBufAddr() | (((u64)0xE << 32) | 0xA8028000);
    qw.d[1] = 0;
    dst[2].q = qw.q;
    qw.d[0] = 0;
    qw.d[1] = 0x14;
    dst[3].q = qw.q;
    qw.d[0] = 5;
    qw.d[1] = 0;
    dst[4].q = qw.q;
    qw.w[0] = 0;
    qw.w[1] = 0;
    qw.d[1] = 0;
    dst[5].q = qw.q;
    qw.w[0] = 0x6C00;
    qw.w[1] = 0x7200;
    qw.w[2] = 0;
    qw.w[3] = 0;
    dst[6].q = qw.q;
    qw.w[0] = 0x2810;
    qw.w[1] = 0x1C10;
    qw.d[1] = 0;
    dst[7].q = qw.q;
    qw.w[0] = 0x9400;
    qw.w[1] = 0x8000;
    qw.w[2] = 0;
    qw.w[3] = 0;
    dst[8].q = qw.q;
    GsPkt_Commit();
    GsPkt_BeginAD();
    GsPkt_SetReg(0x4C, (s64)(ScreenFx_DrawBufAddr() / 32) | 0xA0000);
    GsPkt_SetReg(0x4E, 0x3A000118);
    top = letterbox_height;
    scissor = ((u64)top << 32) | 0x27F0000;
    GsPkt_SetReg(0x40, scissor | ((u64)(448.0f - top - 1.0f) << 48));
    GsPkt_SetReg(0x47, 0x31001);
    GsPkt_SetReg(6, ((u64)6 << 32) | 0xA802A300);
    GsPkt_SetReg(0x14, 0x60);
    GsPkt_SetReg(1, 5);
    GsPkt_EndAD();
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 10; j++) {
            Qword tag;

            dst = GsPkt_Alloc(0xB);
            tag.q = 0;
            tag.w[0] = 0x1000000A;
            tag.w[3] = 0x5000000A;
            dst[0].q = tag.q;
            tag.d[0] = ((u64)0x908A4000 << 32) | 0x8001;
            tag.d[1] = ((u64)5 << 32) | 0x35353531;
            dst[1].q = tag.q;
            tag.w[0] = 128.0f * screen_effects.water_warp.color[0];
            tag.w[1] = 128.0f * screen_effects.water_warp.color[1];
            tag.w[2] = 128.0f * screen_effects.water_warp.color[2];
            tag.w[3] = 0x80;
            dst[2].q = tag.q;
            dst += 3;
            for (k = i; k < i + 2; k++) {
                for (l = j, m = j; l < j + 2; l++, m++) {
                    WaterWarpQ_SetUV(&tag,
                            (s16)(WaterWarp_Lerp(screen_effects.water_warp.pos[0][k][l].y,
                                          screen_effects.water_warp.pos[1][k][l].y) >>
                                    2),
                            (s16)(WaterWarp_Lerp(screen_effects.water_warp.pos[0][k][l].x,
                                          screen_effects.water_warp.pos[1][k][l].x) >>
                                    2),
                            k * 3584 / 7, l * 10240 / 10);
                    tag.d[1] = 0;
                    dst[0].q = tag.q;
                    WaterWarpQ_SetXY(&tag, k * 7168 / 7 + 0x7200, m * 10240 / 10 + 0x6C00);
                    tag.w[2] = 0;
                    tag.w[3] = 0;
                    dst[1].q = tag.q;
                    dst += 2;
                }
            }

            GsPkt_Commit();
        }
    }

    Tex_FlushAll();
}

s32 WaterWarp_Update(f32 dt) {
    u8 grid;
    u8 j;
    u8 i;
    s16 ax;
    s16 ay;

    for (grid = 0; grid < 2; grid++) {
        for (i = 1; i < 7; i++) {
            for (j = 1; j < 10; j++) {
                ax = 0;
                ay = 0;
                ax += screen_effects.water_warp.pos[grid][i - 1][j].x;
                ay += screen_effects.water_warp.pos[grid][i - 1][j].y;
                ax += screen_effects.water_warp.pos[grid][i + 1][j].x;
                ay += screen_effects.water_warp.pos[grid][i + 1][j].y;
                ax += screen_effects.water_warp.pos[grid][i][j - 1].x;
                ay += screen_effects.water_warp.pos[grid][i][j - 1].y;
                ax += screen_effects.water_warp.pos[grid][i][j + 1].x;
                ay += screen_effects.water_warp.pos[grid][i][j + 1].y;
                ax -= (s16)(screen_effects.water_warp.pos[grid][i][j].x * 4);
                ay -= (s16)(screen_effects.water_warp.pos[grid][i][j].y * 4);
                screen_effects.water_warp.vel[grid][i][j].x += ax;
                screen_effects.water_warp.vel[grid][i][j].y += ay;
            }
        }

        for (i = 1; i < 7; i++) {
            for (j = 1; j < 10; j++) {
                screen_effects.water_warp.pos[grid][i][j].x +=
                        (s16)(0.005f * screen_effects.water_warp.vel[grid][i][j].x);
                screen_effects.water_warp.pos[grid][i][j].y +=
                        (s16)(0.005f * screen_effects.water_warp.vel[grid][i][j].y);
            }
        }
    }

    screen_effects.water_warp.t += dt / 100.0f;
    if (screen_effects.water_warp.t > 1.0f) {
        screen_effects.water_warp.t -= 1.0f;
        memcpy(screen_effects.water_warp.pos[0], screen_effects.water_warp.pos[1], 0x160);
        memcpy(screen_effects.water_warp.vel[0], screen_effects.water_warp.vel[1], 0x160);
        WaterWarp_ResetGrid(1);
    }
}

void WaterWarp_ResetGrid(s32 grid_in) {
    u8 grid = (u8)grid_in;
    u8 j;
    u8 i;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            screen_effects.water_warp.vel[grid][i][j].x = 0;
            screen_effects.water_warp.vel[grid][i][j].y = 0;
            if (i == 0 || i == 7 || j == 0 || j == 10) {
                screen_effects.water_warp.pos[grid][i][j].x = 0;
                screen_effects.water_warp.pos[grid][i][j].y = 0;
            } else {
                screen_effects.water_warp.pos[grid][i][j].x = (Rand_Next() & 0x3FF) - 0x200;
                screen_effects.water_warp.pos[grid][i][j].y = (Rand_Next() & 0x3FF) - 0x200;
            }
        }
    }
}

void ScreenFx_DrawRadialBlur(ScreenFxBlur *blur) {
    SpriteRect rect;
    u64 tex, frame, scissor;
    s32 buf;
    u32 src_addr;
    s32 dx, dy;
    u32 i;
    s32 ang;
    u8 alpha;
    s16 ox, oy;
    f32 rad;

    if (blur->copies) {
        memset(&rect, 0, sizeof(rect));
        rect.gouraud = 1;
        rect.textured = 1;
        rect.blend = 1;
        buf = blur->buffer ? gs_dbuff_index : !(gs_dbuff_index != 0);
        if (buf == 0) {
            src_addr = 0;
        } else if (buf == 1) {
            src_addr = 0x118000;
        } else {
            src_addr = 0;
        }

        tex = (u64)(src_addr >> 8) | 0x68028000 | ((u64)2 << 32);
        scissor = ((s64)(blur->width - 1) << 16) | ((s64)(blur->height - 1) << 48);
        frame = (u64)blur->fbp | ((s64)(s32)((u32)blur->width >> 6) << 16) | 0xA000000;
        GsPkt_BeginAD();
        GsPkt_SetReg(0x4C, frame);
        GsPkt_SetReg(0x40, scissor);
        GsPkt_SetReg(0x18, 0x8000 | ((u64)0x8000 << 32));
        GsPkt_SetReg(0x47, 0x31001);
        if (blur->dither) {
            GsPkt_SetReg(0x45, 1);
            GsPkt_SetReg(0x44, screen_dimx.d);
        }

        GsPkt_SetReg(6, tex);
        GsPkt_SetReg(0x14, 0x60);
        GsPkt_Flush();
        rect.textured = 1;
        rect.blend = 0;
        rect.color = 0x80808080;
        rect.x0 = 0x8000;
        rect.y0 = 0x8000;
        rect.z0 = -1;
        rect.x1 = (blur->width + 0x800) << 4;
        rect.y1 = (blur->height + 0x800) << 4;
        rect.z1 = -1;
        rect.u0 = 0;
        rect.v0 = 0;
        rect.u1 = 0x2800;
        rect.v1 = 0x1C00;
        Draw_Sprite(&rect);
        if (blur->soften) {
            dx = 0x1400 / blur->width;
            dy = 0xE00 / blur->height;
            GsPkt_BeginAD();
            GsPkt_SetReg(0x42, 0x64 | ((u64)0x40 << 32));
            GsPkt_Flush();
            rect.textured = 1;
            rect.blend = 1;
            rect.color = 0x80808080;
            rect.x0 = 0x8000;
            rect.y0 = 0x8000;
            rect.z0 = -1;
            rect.x1 = (blur->width + 0x800) << 4;
            rect.y1 = (blur->height + 0x800) << 4;
            rect.z1 = -1;
            rect.u0 = dx;
            rect.v0 = dx;
            rect.u1 = dy + 0x2800;
            rect.v1 = dy + 0x1C00;
            Draw_Sprite(&rect);
        }

        if (blur->r | blur->g | blur->b) {
            GsPkt_BeginAD();
            GsPkt_SetReg(0x42, 0x62 | ((u64)0x80 << 32));
            GsPkt_Flush();
            rect.textured = 0;
            rect.blend = 1;
            rect.color = blur->r | 0x80000000 | (blur->g << 8) | (blur->b << 16);
            Draw_Sprite(&rect);
        }

        GsPkt_BeginFrame();
        if (blur->copies && blur->angle_step) {
            tex = (u64)(blur->fbp << 5) | ((s64)(s32)((u32)blur->width >> 6) << 14) |
                  (0x68A00000 | ((u64)2 << 32));
            rect.textured = 1;
            rect.blend = 1;
            GsPkt_BeginAD();
            GsPkt_SetReg(0x42, 0x48);
            GsPkt_SetReg(6, tex);
            if (blur->dither) {
                GsPkt_SetReg(0x45, 0);
            }

            GsPkt_Flush();
            rect.x0 = 0x6C00;
            rect.y0 = 0x7200;
            rect.x1 = 0x9400;
            rect.y1 = 0x8E00;
            rect.u0 = blur->u0_off;
            rect.v0 = blur->v0_off + 8;
            rect.u1 = (blur->width << 4) + blur->u1_off;
            rect.v1 = (blur->height << 4) + blur->v1_off;
            rect.color = (blur->alpha << 24) | 0x808080;
            Draw_Sprite(&rect);
            blur->angle += blur->angle_speed;
            while (blur->angle >= blur->angle_step) {
                blur->angle -= blur->angle_step;
            }

            alpha = blur->alpha;
            for (i = 1; i < blur->copies; i++) {
                alpha = (alpha * blur->falloff) >> 7;
                rect.color &= 0xFFFFFF;
                rect.color |= alpha << 24;
                for (ang = blur->angle; ang < 360; ang += blur->angle_step) {
                    rad = 3.1415f * ang / 180.0f;
                    ox = (s32)(i * (blur->radius * cosf(rad)));
                    oy = (s32)(i * (blur->radius * sinf(rad)));
                    rect.x0 = ox + 0x6C00;
                    rect.y0 = oy + 0x7200;
                    rect.x1 = ox + 0x9400;
                    rect.y1 = oy + 0x8E00;
                    Draw_Sprite(&rect);
                }
            }
        }

        Tex_FlushAll();
    }
}

void ScreenFx_DrawMotionBlur(ScreenFxEcho *echo) {
    SpriteRect rect;
    u32 fbp;
    s32 i;
    s32 buf;

    buf = echo->buffer ? gs_dbuff_index : !gs_dbuff_index;
    if (buf == 0) {
        fbp = 0;
    } else if (buf == 1) {
        fbp = 0x118000;
    } else {
        fbp = 0;
    }

    GsPkt_BeginAD();
    GsPkt_SetReg(0x3F, 0xFFFFFFFF);
    GsPkt_SetReg(0x42, 0x44);
    GsPkt_SetReg(0x47, 0x31001);
    GsPkt_SetReg(6, (u64)(fbp >> 8) | 0x68028000 | ((u64)2 << 32));
    GsPkt_SetReg(0x14, 0);
    GsPkt_Flush();
    memset(&rect, 0, sizeof(rect));
    rect.gouraud = 1;
    rect.textured = 1;
    rect.blend = 1;
    rect.x0 = 0x7000;
    rect.y0 = 0x8E10;
    rect.z0 = -1;
    rect.x1 = 0x6C00;
    rect.y1 = 0x7210;
    rect.z1 = -1;
    rect.u0 = 0x400;
    rect.v0 = 0x1C00;
    rect.u1 = 0;
    rect.v1 = 0;
    if (echo->alpha) {
        rect.x0 += echo->dx;
        rect.y0 += echo->dy;
        rect.color = (echo->alpha << 24) | 0x808080;
        for (i = 0; i < 0x280; i += 0x40) {
            Draw_Sprite(&rect);
            rect.x0 += 0x400;
            rect.x1 += 0x400;
            rect.u0 += 0x400;
            rect.u1 += 0x400;
        }
    }

    if (echo->alpha2) {
        rect.x0 -= echo->dx;
        rect.y0 -= echo->dy;
        rect.color = (echo->alpha2 << 24) | 0x808080;
        for (i = 0; i < 0x280; i += 0x40) {
            Draw_Sprite(&rect);
            rect.x0 += 0x400;
            rect.x1 += 0x400;
            rect.u0 += 0x400;
            rect.u1 += 0x400;
        }
    }

    Tex_FlushAll();
}

void ScreenFx_DrawShift(s32 dx, s32 dy) {
    SpriteRect rect;
    u32 src_addr;
    s32 step;
    s32 i;
    u8 zero;

    {
        s32 buf = !(gs_dbuff_index != 0);

        if (buf == 0) {
            src_addr = 0;
        } else if (buf == 1) {
            src_addr = 0x118000;
        } else {
            src_addr = 0;
        }
    }
    GsPkt_BeginAD();
    GsPkt_SetReg(6, (u64)(src_addr >> 8) | 0x68028000 | ((u64)2 << 32));
    GsPkt_SetReg(0x14, 0);
    GsPkt_SetReg(0x47, 0x31001);
    GsPkt_SetReg(0x22, 3);
    GsPkt_Flush();
    memset(&rect, 0, sizeof(rect));
    rect.color = 0xFF808080;
    if (dx <= 0) {
        rect.x0 = 0x6C00;
        rect.x0 -= 8;
        rect.x1 = 0x6E00;
        rect.u0 = 0;
        rect.u1 = 0x200;
    } else {
        rect.x0 = 0x9400;
        rect.x1 = 0x9200;
        rect.x1 -= 8;
        rect.u0 = 0x2800;
        rect.u1 = 0x2600;
    }

    if (dy <= 0) {
        rect.y0 = 0x7200;
        rect.y0 -= 8;
        rect.y1 = 0x8E00;
        rect.v1 = 0x1C00;
        rect.v0 = 0;
    } else {
        rect.y0 = 0x8E00;
        rect.y1 = 0x7200;
        rect.y1 -= 8;
        rect.v0 = 0x1C00;
        rect.v1 = 0;
    }

    rect.x0 += dx;
    rect.x1 += dx;
    rect.y0 += dy;
    rect.y1 += dy;
    if (dx <= 0) {
        step = 0x200;
    } else {
        step = -0x200;
    }

    for (i = 0; i < 20; i++) {
        zero = 0;
        rect.gouraud = zero;
        rect.textured = 1;
        rect.blend = zero;
        Draw_Sprite(&rect);
        rect.x0 += step;
        rect.x1 += step;
        rect.u0 += step;
        rect.u1 += step;
    }

    GsPkt_BeginAD();
    GsPkt_SetReg(0x22, 0);
    GsPkt_Flush();
    Tex_FlushAll();
}

void ScreenFx_DrawColorFilter(f32 *color) {
    SpriteRect rect;

    GsPkt_BeginAD();
    GsPkt_SetReg(0x47, 0x31001);
    GsPkt_SetReg(0x42, 0x44);
    GsPkt_SetReg(0x40, 0x2800000 | ((u64)0x1C00000 << 32));
    GsPkt_Flush();
    memset(&rect, 0, sizeof(rect));
    rect.gouraud = 1;
    rect.textured = 0;
    rect.blend = 1;
    rect.x0 = 0x6C00;
    rect.y0 = 0x7200;
    rect.z0 = -1;
    rect.x1 = 0x9400;
    rect.y1 = 0x8E00;
    rect.z1 = -1;
    rect.color = ((u32)(255.0f * color[3] / 255.0f) << 24) |
                 ((u32)(255.0f * color[2] / 255.0f) << 16) |
                 ((u32)(255.0f * color[1] / 255.0f) << 8) | (u32)(255.0f * color[0] / 255.0f);
    Draw_Sprite(&rect);
}

void ScreenFx_ProjectPoint(s32 *out_dx, s32 *out_dy) {
    Qword point;
    f32 inv_view[16];
    f32 world[4];
    f32 clip[4];
    f32 inv_w;

    if (screen_effects.prev_view[3][3] == 0.0f) {
        *out_dx = 0;
        *out_dy = 0;
        sceVu0CopyMatrix(screen_effects.prev_view, &frame_view);

        return;
    }

    point = screen_fx_origin[0];
    point.f[2] = screen_effects.shift_depth;
    sceVu0InversMatrix(inv_view, screen_effects.prev_view);
    sceVu0ApplyMatrix(world, inv_view, point.f);
    sceVu0ApplyMatrix(clip, (Mtx *)frame_world_screen, world);
    inv_w = 1.0f / clip[3];
    clip[0] = clip[0] * inv_w - 2048.0f;
    clip[1] = clip[1] * inv_w - 2048.0f;
    *out_dx = 8.0f * clip[0];
    *out_dy = 8.0f * clip[1];
    if (*out_dx < -0x80) {
        *out_dx = -0x80;
    }

    if (*out_dx > 0x80) {
        *out_dx = 0x80;
    }

    if (*out_dy < -0x80) {
        *out_dy = -0x80;
    }

    if (*out_dy > 0x80) {
        *out_dy = 0x80;
    }

    sceVu0CopyMatrix(screen_effects.prev_view, &frame_view);
}

void ScreenFx_SetEnabled(int on) {
    screen_effects.flags.enabled = on;
}

void ScreenFx_SetRadialBlur(u8 alpha, u8 r, u8 g, u8 b, u16 radius, u8 angle_step) {
    screen_effects.blur[0].width = 0x100;
    screen_effects.blur[0].height = 0x100;
    screen_effects.blur[0].r = r;
    screen_effects.blur[0].g = g;
    screen_effects.blur[0].b = b;
    screen_effects.blur[0].alpha = alpha;
    screen_effects.blur[0].u0_off = 0x10;
    screen_effects.blur[0].v0_off = 0x10;
    screen_effects.blur[0].u1_off = -8;
    screen_effects.blur[0].v1_off = -8;
    screen_effects.blur[0].radius = radius;
    screen_effects.blur[0].angle = 0x3C;
    screen_effects.blur[0].angle_step = angle_step;
    screen_effects.blur[0].copies = 2;
    screen_effects.blur[0].falloff = 0x50;
    screen_effects.blur[0].soften = 1;
    screen_effects.blur[0].angle_speed = 0;
    screen_effects.blur[0].dither = 1;
}

void ScreenFx_SetFilterTarget(Vec *color, f32 duration) {
    sceVu0CopyVector(&screen_effects.filter_from, &screen_effects.filter);
    sceVu0CopyVector(&screen_effects.filter_to, color);
    screen_effects.filter_duration = duration;
    screen_effects.filter_time = 0;
}

void ScreenFx_SetFadeColor(Vec *color) {
    screen_effects.unk_98 = 2;
    sceVu0CopyVector(&screen_effects.fade_color, color);
}

void ScreenFx_InitRadialBlur(ScreenFxBlur *blur) {
    blur->fbp = 0x182;
    blur->copies = 2;
    blur->falloff = 0x40;
    blur->alpha = 0x10;
    blur->r = 8;
    blur->g = 0x10;
    blur->b = 0x10;
    blur->radius = 0x20;
    blur->angle = 0x1E;
    blur->angle_step = 0x3C;
    blur->width = 0x100;
    blur->height = 0x80;
    blur->u0_off = 0;
    blur->v0_off = 0;
    blur->u1_off = 0;
    blur->v1_off = 0;
    blur->buffer = 0;
    blur->soften = 1;
    blur->angle_speed = 0;
}

f32 *ScreenFx_EnableWaterWarp(s32 on) {
    s32 v = on != 0;

    if (v && !screen_effects.flags.water_warp) {
        WaterWarp_ResetGrid(0);
        WaterWarp_ResetGrid(1);
        screen_effects.water_warp.t = 0;
    }

    screen_effects.flags.water_warp = v;

    return screen_effects.water_warp.color;
}

ScreenFxBlur *ScreenFx_EnableRadialBlur2(int on) {
    screen_effects.flags.radial_blur2 = on != 0;

    return &screen_effects.blur[1];
}

ScreenFxBlur *ScreenFx_EnableRadialBlur(int on) {
    screen_effects.flags.radial_blur = on != 0;

    return &screen_effects.blur[0];
}

void ScreenFx_EnableShift(int on) {
    screen_effects.flags.shift = on != 0;
}

ScreenFxEcho *ScreenFx_EnableMotionBlur2(int on) {
    screen_effects.flags.motion_blur2 = on != 0;

    return &screen_effects.echo[1];
}

ScreenFxEcho *ScreenFx_EnableMotionBlur(int on) {
    screen_effects.flags.motion_blur = on != 0;

    return &screen_effects.echo[0];
}

void ScreenFx_DrawAll(void) {
    s32 dx;
    s32 dy;
    f32 unused;

    if (screen_effects.flags.enabled) {
        GsPkt_SetLayer(screen_effects.layer, -1);
        if (screen_effects.flags.motion_blur) {
            ScreenFx_DrawMotionBlur(&screen_effects.echo[0]);
        }

        ScreenFx_DrawFlash();
        ScreenFx_ClearDepth(0);
        GsPkt_EndLayer();
        if ((screen_effects.filter_time += 0.033333335f) > screen_effects.filter_duration) {
            screen_effects.filter_duration = 0.0f;
        }

        if (screen_effects.filter_duration == 0.0f) {
            sceVu0CopyVector(&screen_effects.filter, &screen_effects.filter_to);
        } else {
            sceVu0InterVector(&screen_effects.filter, &screen_effects.filter_from,
                    &screen_effects.filter_to,
                    1.0f - (screen_effects.filter_time / screen_effects.filter_duration));
        }

        GsPkt_SetLayer(screen_effects.layer, 0);
        screen_effects.unk_2C = 0;
        screen_effects.unk_98 = 2;
        screen_effects.unk_28 = 0;
        if (screen_effects.flags.color_filter) {
            ScreenFx_DrawColorFilter((f32 *)&screen_effects.filter);
        }

        ScreenFx_DrawLetterbox();
        GsPkt_EndLayer();

        return;
    }

    GsPkt_SetLayer(screen_effects.layer, -1);
    if (screen_effects.flags.motion_blur) {
        ScreenFx_DrawMotionBlur(&screen_effects.echo[0]);
    }

    if (screen_effects.flags.motion_blur2) {
        ScreenFx_DrawMotionBlur(&screen_effects.echo[1]);
    }

    if (screen_effects.flags.shift) {
        ScreenFx_ProjectPoint(&dx, &dy);
        if (screen_effects.unk_98 != 1) {
            ScreenFx_DrawShift(dx, dy);
        }
    }

    ScreenFx_ClearDepth(0);
    GsPkt_EndLayer();
    GsPkt_SetLayer(screen_effects.layer, 0);
    if (screen_effects.flags.radial_blur) {
        ScreenFx_DrawRadialBlur(&screen_effects.blur[0]);
    }

    if (screen_effects.flags.radial_blur2) {
        ScreenFx_DrawRadialBlur(&screen_effects.blur[1]);
    }

    if (screen_effects.unk_98 != 0) {
        screen_effects.unk_98 -= 1;
    }

    if (screen_effects.flags.water_warp) {
        WaterWarp_Draw();
    }

    ScreenFx_DrawDistort();
    if (screen_effects.flags.color_filter) {
        ScreenFx_DrawColorFilter((f32 *)&screen_effects.filter);
    }

    ScreenFx_DrawLetterbox();
    GsPkt_EndLayer();
}

ScreenFx screen_effects;
GsDimx screen_dimx;

void ScreenFx_Update(f32 dt) {
    f32 t;

    t = screen_effects.filter_time + dt;
    screen_effects.filter_time = t;
    if (!(t <= screen_effects.filter_duration)) {
        screen_effects.filter_duration = 0.0f;
    }

    if (screen_effects.filter_duration == 0.0f) {
        sceVu0CopyVector(&screen_effects.filter, &screen_effects.filter_to);
    } else {
        sceVu0InterVector(&screen_effects.filter, &screen_effects.filter_from,
                &screen_effects.filter_to,
                1.0f - (screen_effects.filter_time / screen_effects.filter_duration));
    }

    if (screen_effects.flags.water_warp) {
        WaterWarp_Update(dt);
    }
}

void ScreenFx_Init(void) {
    Vec v;

    memset(&screen_effects, 0, sizeof(screen_effects));
    screen_effects.echo[0].buffer = 0;
    screen_effects.layer = 5;
    screen_effects.flags.color_filter = 1;
    screen_effects.shift_depth = 1000.0f;
    screen_effects.echo[1].buffer = 1;
    screen_effects.echo[0].alpha = 0x40;
    screen_effects.echo[0].alpha2 = 0x28;
    screen_effects.echo[0].dx = -8;
    screen_effects.echo[0].dy = -8;
    ScreenFx_InitRadialBlur(&screen_effects.blur[0]);
    ScreenFx_InitRadialBlur(&screen_effects.blur[1]);
    screen_effects.blur[1].buffer = 1;
    sceVu0CopyVector(&v, &vec_zero);
    v.w = 128.0f;
    sceVu0CopyVector(&screen_effects.filter, &v);
    sceVu0CopyVector(&screen_effects.filter_to, &v);
    sceVu0CopyVector(&screen_effects.filter_from, &v);
    screen_effects.filter_time = 0;
    screen_effects.filter_duration = 0;
    screen_dimx.b[0].e0 = 4;
    screen_dimx.b[0].e1 = 2;
    screen_dimx.b[1].e0 = 5;
    screen_dimx.b[1].e1 = 3;
    screen_dimx.b[2].e0 = 0;
    screen_dimx.b[2].e1 = 6;
    screen_dimx.b[3].e0 = 1;
    screen_dimx.b[3].e1 = 7;
    screen_dimx.b[4].e0 = 5;
    screen_dimx.b[4].e1 = 3;
    screen_dimx.b[5].e0 = 4;
    screen_dimx.b[5].e1 = 2;
    screen_dimx.b[6].e0 = 1;
    screen_dimx.b[6].e1 = 7;
    screen_dimx.b[7].e0 = 0;
    screen_dimx.b[7].e1 = 6;
    WaterWarp_ResetGrid(0);
    WaterWarp_ResetGrid(1);
    screen_effects.water_warp.t = 0;
    screen_effects.flags.water_warp = 0;
    {
        WaterWarp *w = &screen_effects.water_warp;

        w->color[0] = 0.5f;
        w->color[1] = 0.635f;
        w->color[2] = 0.5f;
        w->scale = 1.0f;
    }
}
