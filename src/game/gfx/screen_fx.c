#include "m2c.h"
#include "common.h"
#include "game/data.h"
#include "game/gfx.h"
#include "sdk/math.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
/* .bss */

Qword screen_fx_data_001F2040[0x1] = { { .f = { 0.0f, 0.0f, 0.0f, 1.0f } } };
Qword screen_fx_data_001F2050 = { .w = { 0, 0, 0, 0x3f800000 } };

extern u64 screen_fx_update_sbss_00201F78;
extern f32 sound_emitter_bss_002F16C0[];
extern u8 game_main_bss_002F1840[];

s32 Rand_Next(void);

static inline s32 wd(void) {
    return sfx_all_sbss_00201F2C ? 0 : 0x1180;
}

void ScreenFx_DrawTint(s32 a0) {
    Qword q;
    Qword c;
    Qword *p;
    u64 v;
    f32 f;
    u16 i;

    GsPkt_BeginAD();
    GsPkt_SetReg(0x3F, 0xFFFFFFFF);
    GsPkt_SetReg(0x4C, (s64)(wd() / 32) | 0xA0000);
    GsPkt_SetReg(0x4E, 0x3A000118);
    f = game_main_sbss_00201E90;
    v = ((u64)f << 32) | 0x27F0000;
    GsPkt_SetReg(0x40, v | ((u64)(448.0f - f - 1.0f) << 48));
    GsPkt_SetReg(0x47, 0x32001);
    GsPkt_EndAD();
    p = (Qword *)GsPkt_Alloc(0x20);
    q.q = 0;
    q.w[0] = 0x1000001F;
    q.w[3] = 0x5000001F;
    p[0].q = q.q;
    q.d[0] = ((u64)0x30834000 << 32) | 0x800A;
    q.d[1] = 0x551;
    p[1].q = q.q;
    p += 2;
    i = 0;
    do {
        c = screen_fx_data_001F2050;
        q.w[0] = 128.0f * c.f[0];
        q.w[1] = 128.0f * c.f[1];
        q.w[2] = 128.0f * c.f[2];
        q.w[3] = 128.0f * c.f[3];
        p[0].q = q.q;
        q.w[0] = (i + 0x6C0) << 4;
        q.w[1] = 0x7200;
        q.w[2] = a0;
        q.w[3] = 0;
        p[1].q = q.q;
        q.w[0] = (i + 0x700) << 4;
        q.w[1] = 0x8E00;
        q.w[2] = a0;
        q.w[3] = 0;
        p[2].q = q.q;
        p += 3;
        i += 0x40;
    } while (i < 0x280);
    GsPkt_Commit();
    Tex_FlushAll();
}

f32 *Weather_GetState(void) {
    return screen_fx_002F19B0.weather.color;
}

static inline void WeatherQ_SetXY(Qword *q, s32 y, s32 x) {
    q->w[0] = x;
    q->w[1] = y;
}

static inline void WeatherQ_SetUV(Qword *q, s32 y, s32 x, s32 gy, s32 gx) {
    q->w[0] = x + gx;
    q->w[1] = y + gy;
}

/* a grid coordinate blended between the two grids */
static inline s16 Weather_Lerp(s32 a, s32 b) {
    return screen_fx_002F19B0.weather.scale * (a + screen_fx_002F19B0.weather.t * (b - a));
}

void Weather_Draw(void) {
    Qword *p;
    u8 j;
    u8 i;
    u8 l;
    u8 k;
    u8 m; /* walks the columns with l: retail keeps a second induction variable for the screen x */
    f32 f;
    u64 v;
    Qword q;

    GsPkt_BeginAD();
    GsPkt_SetReg(0x3F, 0xFFFFFFFF);
    GsPkt_SetReg(0x4C, 0xA0118);
    GsPkt_SetReg(0x4E, ((u64)1 << 32) | 0x3A000118);
    GsPkt_SetReg(0x47, 0x31001);
    GsPkt_SetReg(0x40, ((u64)0xDF0000 << 32) | 0x27F0000);
    GsPkt_EndAD();
    p = (Qword *)GsPkt_Alloc(9);
    q.q = 0;
    q.w[0] = 0x10000008;
    q.w[3] = 0x50000008;
    p[0].q = q.q;
    q.d[0] = ((u64)0x708B4000 << 32) | 0x8001;
    q.d[1] = 0x53538E6;
    p[1].q = q.q;
    q.d[0] = (s64)wd() | (((u64)0xE << 32) | 0xA8028000);
    q.d[1] = 0;
    p[2].q = q.q;
    q.d[0] = 0;
    q.d[1] = 0x14;
    p[3].q = q.q;
    q.d[0] = 5;
    q.d[1] = 0;
    p[4].q = q.q;
    q.w[0] = 0;
    q.w[1] = 0;
    q.d[1] = 0;
    p[5].q = q.q;
    q.w[0] = 0x6C00;
    q.w[1] = 0x7200;
    q.w[2] = 0;
    q.w[3] = 0;
    p[6].q = q.q;
    q.w[0] = 0x2810;
    q.w[1] = 0x1C10;
    q.d[1] = 0;
    p[7].q = q.q;
    q.w[0] = 0x9400;
    q.w[1] = 0x8000;
    q.w[2] = 0;
    q.w[3] = 0;
    p[8].q = q.q;
    GsPkt_Commit();
    GsPkt_BeginAD();
    GsPkt_SetReg(0x4C, (s64)(wd() / 32) | 0xA0000);
    GsPkt_SetReg(0x4E, 0x3A000118);
    f = game_main_sbss_00201E90;
    v = ((u64)f << 32) | 0x27F0000;
    GsPkt_SetReg(0x40, v | ((u64)(448.0f - f - 1.0f) << 48));
    GsPkt_SetReg(0x47, 0x31001);
    GsPkt_SetReg(6, ((u64)6 << 32) | 0xA802A300);
    GsPkt_SetReg(0x14, 0x60);
    GsPkt_SetReg(1, 5);
    GsPkt_EndAD();
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 10; j++) {
            Qword t;

            p = (Qword *)GsPkt_Alloc(0xB);
            t.q = 0;
            t.w[0] = 0x1000000A;
            t.w[3] = 0x5000000A;
            p[0].q = t.q;
            t.d[0] = ((u64)0x908A4000 << 32) | 0x8001;
            t.d[1] = ((u64)5 << 32) | 0x35353531;
            p[1].q = t.q;
            t.w[0] = 128.0f * screen_fx_002F19B0.weather.color[0];
            t.w[1] = 128.0f * screen_fx_002F19B0.weather.color[1];
            t.w[2] = 128.0f * screen_fx_002F19B0.weather.color[2];
            t.w[3] = 0x80;
            p[2].q = t.q;
            p += 3;
            for (k = i; k < i + 2; k++) {
                for (l = j, m = j; l < j + 2; l++, m++) {
                    WeatherQ_SetUV(&t,
                            (s16)(Weather_Lerp(screen_fx_002F19B0.weather.pos[0][k][l].y,
                                          screen_fx_002F19B0.weather.pos[1][k][l].y) >>
                                    2),
                            (s16)(Weather_Lerp(screen_fx_002F19B0.weather.pos[0][k][l].x,
                                          screen_fx_002F19B0.weather.pos[1][k][l].x) >>
                                    2),
                            k * 3584 / 7, l * 10240 / 10);
                    t.d[1] = 0;
                    p[0].q = t.q;
                    WeatherQ_SetXY(&t, k * 7168 / 7 + 0x7200, m * 10240 / 10 + 0x6C00);
                    t.w[2] = 0;
                    t.w[3] = 0;
                    p[1].q = t.q;
                    p += 2;
                }
            }
            GsPkt_Commit();
        }
    }
    Tex_FlushAll();
}

s32 Weather_Update(f32 dt) {
    u8 l;
    u8 j;
    u8 i;
    s16 ax;
    s16 ay;

    for (l = 0; l < 2; l++) {
        for (i = 1; i < 7; i++) {
            for (j = 1; j < 10; j++) {
                ax = 0;
                ay = 0;
                ax += screen_fx_002F19B0.weather.pos[l][i - 1][j].x;
                ay += screen_fx_002F19B0.weather.pos[l][i - 1][j].y;
                ax += screen_fx_002F19B0.weather.pos[l][i + 1][j].x;
                ay += screen_fx_002F19B0.weather.pos[l][i + 1][j].y;
                ax += screen_fx_002F19B0.weather.pos[l][i][j - 1].x;
                ay += screen_fx_002F19B0.weather.pos[l][i][j - 1].y;
                ax += screen_fx_002F19B0.weather.pos[l][i][j + 1].x;
                ay += screen_fx_002F19B0.weather.pos[l][i][j + 1].y;
                ax -= (s16)(screen_fx_002F19B0.weather.pos[l][i][j].x * 4);
                ay -= (s16)(screen_fx_002F19B0.weather.pos[l][i][j].y * 4);
                screen_fx_002F19B0.weather.vel[l][i][j].x += ax;
                screen_fx_002F19B0.weather.vel[l][i][j].y += ay;
            }
        }
        for (i = 1; i < 7; i++) {
            for (j = 1; j < 10; j++) {
                screen_fx_002F19B0.weather.pos[l][i][j].x +=
                        (s16)(0.005f * screen_fx_002F19B0.weather.vel[l][i][j].x);
                screen_fx_002F19B0.weather.pos[l][i][j].y +=
                        (s16)(0.005f * screen_fx_002F19B0.weather.vel[l][i][j].y);
            }
        }
    }
    screen_fx_002F19B0.weather.t += dt / 100.0f;
    if (screen_fx_002F19B0.weather.t > 1.0f) {
        screen_fx_002F19B0.weather.t -= 1.0f;
        memcpy(screen_fx_002F19B0.weather.pos[0], screen_fx_002F19B0.weather.pos[1], 0x160);
        memcpy(screen_fx_002F19B0.weather.vel[0], screen_fx_002F19B0.weather.vel[1], 0x160);
        Weather_RespawnParticle(1);
    }
}

void Weather_RespawnParticle(s32 a0_in) {
    u8 a0 = (u8)a0_in;
    u8 j;
    u8 i;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            screen_fx_002F19B0.weather.vel[a0][i][j].x = 0;
            screen_fx_002F19B0.weather.vel[a0][i][j].y = 0;
            if (i == 0 || i == 7 || j == 0 || j == 10) {
                screen_fx_002F19B0.weather.pos[a0][i][j].x = 0;
                screen_fx_002F19B0.weather.pos[a0][i][j].y = 0;
            } else {
                screen_fx_002F19B0.weather.pos[a0][i][j].x = (Rand_Next() & 0x3FF) - 0x200;
                screen_fx_002F19B0.weather.pos[a0][i][j].y = (Rand_Next() & 0x3FF) - 0x200;
            }
        }
    }
}

void ScreenFx_DrawRadialBlur(ScreenFxBlur *p) {
    SpriteRect b;
    u64 tex, frame, sc;
    s32 k;
    u32 v;
    s32 dx, dy;
    u32 i;
    s32 ang;
    u8 a;
    s16 c, s;
    f32 f;

    if (p->copies) {
        memset(&b, 0, 0x50);
        b.gouraud = 1;
        b.textured = 1;
        b.blend = 1;
        k = p->buffer ? sfx_all_sbss_00201F2C : !(sfx_all_sbss_00201F2C != 0);
        if (k == 0) {
            v = 0;
        } else if (k == 1) {
            v = 0x118000;
        } else {
            v = 0;
        }
        tex = (u64)(v >> 8) | 0x68028000 | ((u64)2 << 32);
        sc = ((s64)(p->width - 1) << 16) | ((s64)(p->height - 1) << 48);
        frame = (u64)p->fbp | ((s64)(s32)((u32)p->width >> 6) << 16) | 0xA000000;
        GsPkt_BeginAD();
        GsPkt_SetReg(0x4C, frame);
        GsPkt_SetReg(0x40, sc);
        GsPkt_SetReg(0x18, 0x8000 | ((u64)0x8000 << 32));
        GsPkt_SetReg(0x47, 0x31001);
        if (p->dither) {
            GsPkt_SetReg(0x45, 1);
            GsPkt_SetReg(0x44, screen_fx_update_sbss_00201F78);
        }
        GsPkt_SetReg(6, tex);
        GsPkt_SetReg(0x14, 0x60);
        GsPkt_Flush();
        b.textured = 1;
        b.blend = 0;
        b.color = 0x80808080;
        b.x0 = 0x8000;
        b.y0 = 0x8000;
        b.z0 = -1;
        b.x1 = (p->width + 0x800) << 4;
        b.y1 = (p->height + 0x800) << 4;
        b.z1 = -1;
        b.u0 = 0;
        b.v0 = 0;
        b.u1 = 0x2800;
        b.v1 = 0x1C00;
        Draw_Sprite(&b);
        if (p->unk_1D) {
            dx = 0x1400 / p->width;
            dy = 0xE00 / p->height;
            GsPkt_BeginAD();
            GsPkt_SetReg(0x42, 0x64 | ((u64)0x40 << 32));
            GsPkt_Flush();
            b.textured = 1;
            b.blend = 1;
            b.color = 0x80808080;
            b.x0 = 0x8000;
            b.y0 = 0x8000;
            b.z0 = -1;
            b.x1 = (p->width + 0x800) << 4;
            b.y1 = (p->height + 0x800) << 4;
            b.z1 = -1;
            b.u0 = dx;
            b.v0 = dx;
            b.u1 = dy + 0x2800;
            b.v1 = dy + 0x1C00;
            Draw_Sprite(&b);
        }
        if (p->r | p->g | p->b) {
            GsPkt_BeginAD();
            GsPkt_SetReg(0x42, 0x62 | ((u64)0x80 << 32));
            GsPkt_Flush();
            b.textured = 0;
            b.blend = 1;
            b.color = p->r | 0x80000000 | (p->g << 8) | (p->b << 16);
            Draw_Sprite(&b);
        }
        GsPkt_BeginFrame();
        if (p->copies && p->angle_step) {
            tex = (u64)(p->fbp << 5) | ((s64)(s32)((u32)p->width >> 6) << 14) |
                  (0x68A00000 | ((u64)2 << 32));
            b.textured = 1;
            b.blend = 1;
            GsPkt_BeginAD();
            GsPkt_SetReg(0x42, 0x48);
            GsPkt_SetReg(6, tex);
            if (p->dither) {
                GsPkt_SetReg(0x45, 0);
            }
            GsPkt_Flush();
            b.x0 = 0x6C00;
            b.y0 = 0x7200;
            b.x1 = 0x9400;
            b.y1 = 0x8E00;
            b.u0 = p->unk_0C;
            b.v0 = p->unk_0E + 8;
            b.u1 = (p->width << 4) + p->unk_10;
            b.v1 = (p->height << 4) + p->unk_12;
            b.color = (p->alpha << 24) | 0x808080;
            Draw_Sprite(&b);
            p->angle += p->angle_speed;
            while (p->angle >= p->angle_step) {
                p->angle -= p->angle_step;
            }
            a = p->alpha;
            for (i = 1; i < p->copies; i++) {
                a = (a * p->falloff) >> 7;
                b.color &= 0xFFFFFF;
                b.color |= a << 24;
                for (ang = p->angle; ang < 360; ang += p->angle_step) {
                    f = 3.1415f * ang / 180.0f;
                    c = (s32)(i * (p->radius * cosf(f)));
                    s = (s32)(i * (p->radius * sinf(f)));
                    b.x0 = c + 0x6C00;
                    b.y0 = s + 0x7200;
                    b.x1 = c + 0x9400;
                    b.y1 = s + 0x8E00;
                    Draw_Sprite(&b);
                }
            }
        }
        Tex_FlushAll();
    }
}

void ScreenFx_DrawMotionBlur(ScreenFxEcho *a0) {
    SpriteRect b;
    u32 fbp;
    s32 i;
    s32 sel;

    sel = a0->buffer ? sfx_all_sbss_00201F2C : !sfx_all_sbss_00201F2C;
    if (sel == 0) {
        fbp = 0;
    } else if (sel == 1) {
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
    memset(&b, 0, 0x50);
    b.gouraud = 1;
    b.textured = 1;
    b.blend = 1;
    b.x0 = 0x7000;
    b.y0 = 0x8E10;
    b.z0 = -1;
    b.x1 = 0x6C00;
    b.y1 = 0x7210;
    b.z1 = -1;
    b.u0 = 0x400;
    b.v0 = 0x1C00;
    b.u1 = 0;
    b.v1 = 0;
    if (a0->alpha) {
        b.x0 += a0->dx;
        b.y0 += a0->dy;
        b.color = (a0->alpha << 24) | 0x808080;
        for (i = 0; i < 0x280; i += 0x40) {
            Draw_Sprite(&b);
            b.x0 += 0x400;
            b.x1 += 0x400;
            b.u0 += 0x400;
            b.u1 += 0x400;
        }
    }
    if (a0->alpha2) {
        b.x0 -= a0->dx;
        b.y0 -= a0->dy;
        b.color = (a0->alpha2 << 24) | 0x808080;
        for (i = 0; i < 0x280; i += 0x40) {
            Draw_Sprite(&b);
            b.x0 += 0x400;
            b.x1 += 0x400;
            b.u0 += 0x400;
            b.u1 += 0x400;
        }
    }
    Tex_FlushAll();
}

void ScreenFx_DrawShift(s32 dx, s32 dy) {
    SpriteRect b;
    u32 w;
    s32 step;
    s32 i;
    u8 z;

    {
        s32 v = !(sfx_all_sbss_00201F2C != 0);

        if (v == 0) {
            w = 0;
        } else if (v == 1) {
            w = 0x118000;
        } else {
            w = 0;
        }
    }
    GsPkt_BeginAD();
    GsPkt_SetReg(6, (u64)(w >> 8) | 0x68028000 | ((u64)2 << 32));
    GsPkt_SetReg(0x14, 0);
    GsPkt_SetReg(0x47, 0x31001);
    GsPkt_SetReg(0x22, 3);
    GsPkt_Flush();
    memset(&b, 0, 0x50);
    b.color = 0xFF808080;
    if (dx <= 0) {
        b.x0 = 0x6C00;
        b.x0 -= 8;
        b.x1 = 0x6E00;
        b.u0 = 0;
        b.u1 = 0x200;
    } else {
        b.x0 = 0x9400;
        b.x1 = 0x9200;
        b.x1 -= 8;
        b.u0 = 0x2800;
        b.u1 = 0x2600;
    }
    if (dy <= 0) {
        b.y0 = 0x7200;
        b.y0 -= 8;
        b.y1 = 0x8E00;
        b.v1 = 0x1C00;
        b.v0 = 0;
    } else {
        b.y0 = 0x8E00;
        b.y1 = 0x7200;
        b.y1 -= 8;
        b.v0 = 0x1C00;
        b.v1 = 0;
    }
    b.x0 += dx;
    b.x1 += dx;
    b.y0 += dy;
    b.y1 += dy;
    if (dx <= 0) {
        step = 0x200;
    } else {
        step = -0x200;
    }
    for (i = 0; i < 20; i++) {
        z = 0;
        b.gouraud = z;
        b.textured = 1;
        b.blend = z;
        Draw_Sprite(&b);
        b.x0 += step;
        b.x1 += step;
        b.u0 += step;
        b.u1 += step;
    }
    GsPkt_BeginAD();
    GsPkt_SetReg(0x22, 0);
    GsPkt_Flush();
    Tex_FlushAll();
}

void ScreenFx_DrawColorFilter(f32 *c) {
    SpriteRect s;

    GsPkt_BeginAD();
    GsPkt_SetReg(0x47, 0x31001);
    GsPkt_SetReg(0x42, 0x44);
    GsPkt_SetReg(0x40, 0x2800000 | ((u64)0x1C00000 << 32));
    GsPkt_Flush();
    memset(&s, 0, 0x50);
    s.gouraud = 1;
    s.textured = 0;
    s.blend = 1;
    s.x0 = 0x6C00;
    s.y0 = 0x7200;
    s.z0 = -1;
    s.x1 = 0x9400;
    s.y1 = 0x8E00;
    s.z1 = -1;
    s.color = ((u32)(255.0f * c[3] / 255.0f) << 24) | ((u32)(255.0f * c[2] / 255.0f) << 16) |
              ((u32)(255.0f * c[1] / 255.0f) << 8) | (u32)(255.0f * c[0] / 255.0f);
    Draw_Sprite(&s);
}

void ScreenFx_ProjectPoint(s32 *arg0, s32 *arg1) {
    Qword c;
    f32 m[16];
    f32 b[4];
    f32 a[4];
    f32 w;

    if (screen_fx_002F19B0.prev_view[3][3] == 0.0f) {
        *arg0 = 0;
        *arg1 = 0;
        sceVu0CopyMatrix(screen_fx_002F19B0.prev_view, sound_emitter_bss_002F16C0);
        return;
    }
    c = screen_fx_data_001F2040[0];
    c.f[2] = screen_fx_002F19B0.unk_30;
    sceVu0InversMatrix(m, screen_fx_002F19B0.prev_view);
    sceVu0ApplyMatrix(b, m, c.f);
    sceVu0ApplyMatrix(a, game_main_bss_002F1840, b);
    w = 1.0f / a[3];
    a[0] = a[0] * w - 2048.0f;
    a[1] = a[1] * w - 2048.0f;
    *arg0 = 8.0f * a[0];
    *arg1 = 8.0f * a[1];
    if (*arg0 < -0x80) {
        *arg0 = -0x80;
    }
    if (*arg0 > 0x80) {
        *arg0 = 0x80;
    }
    if (*arg1 < -0x80) {
        *arg1 = -0x80;
    }
    if (*arg1 > 0x80) {
        *arg1 = 0x80;
    }
    sceVu0CopyMatrix(screen_fx_002F19B0.prev_view, sound_emitter_bss_002F16C0);
}

void ScreenFx_SetEnabled(int v) {
    screen_fx_002F19B0.flags.enabled = v;
}

void ScreenFx_SetFlashParams(u8 a0, u8 a1, u8 a2, u8 a3, u16 a4, u8 a5) {
    screen_fx_002F19B0.blur[0].width = 0x100;
    screen_fx_002F19B0.blur[0].height = 0x100;
    screen_fx_002F19B0.blur[0].r = a1;
    screen_fx_002F19B0.blur[0].g = a2;
    screen_fx_002F19B0.blur[0].b = a3;
    screen_fx_002F19B0.blur[0].alpha = a0;
    screen_fx_002F19B0.blur[0].unk_0C = 0x10;
    screen_fx_002F19B0.blur[0].unk_0E = 0x10;
    screen_fx_002F19B0.blur[0].unk_10 = -8;
    screen_fx_002F19B0.blur[0].unk_12 = -8;
    screen_fx_002F19B0.blur[0].radius = a4;
    screen_fx_002F19B0.blur[0].angle = 0x3C;
    screen_fx_002F19B0.blur[0].angle_step = a5;
    screen_fx_002F19B0.blur[0].copies = 2;
    screen_fx_002F19B0.blur[0].falloff = 0x50;
    screen_fx_002F19B0.blur[0].unk_1D = 1;
    screen_fx_002F19B0.blur[0].angle_speed = 0;
    screen_fx_002F19B0.blur[0].dither = 1;
}

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24], gap at: 0x8. */
void ScreenFx_SetFadeTarget(Vec *color, f32 duration) {
    sceVu0CopyVector(&screen_fx_002F19B0.filter_from, &screen_fx_002F19B0.filter);
    sceVu0CopyVector(&screen_fx_002F19B0.filter_to, color);
    screen_fx_002F19B0.filter_duration = duration;
    screen_fx_002F19B0.filter_time = 0;
}

void ScreenFx_SetFadeColor(f32 *arg0) {
    screen_fx_002F19B0.unk_98 = 2;
    sceVu0CopyVector(&screen_fx_002F19B0.fade_color, (void *)arg0);
}

void ScreenFx_InitEntry(ScreenFxBlur *b) {
    b->fbp = 0x182;
    b->copies = 2;
    b->falloff = 0x40;
    b->alpha = 0x10;
    b->r = 8;
    b->g = 0x10;
    b->b = 0x10;
    b->radius = 0x20;
    b->angle = 0x1E;
    b->angle_step = 0x3C;
    b->width = 0x100;
    b->height = 0x80;
    b->unk_0C = 0;
    b->unk_0E = 0;
    b->unk_10 = 0;
    b->unk_12 = 0;
    b->buffer = 0;
    b->unk_1D = 1;
    b->angle_speed = 0;
}

f32 *ScreenFx_EnableWeather(s32 on) {
    s32 v = on != 0;

    if (v && !screen_fx_002F19B0.flags.weather) {
        Weather_RespawnParticle(0);
        Weather_RespawnParticle(1);
        screen_fx_002F19B0.weather.t = 0;
    }
    screen_fx_002F19B0.flags.weather = v;
    return screen_fx_002F19B0.weather.color;
}

ScreenFxBlur *ScreenFx_GetParamsA(int v) {
    screen_fx_002F19B0.flags.radial_blur2 = v != 0;
    return &screen_fx_002F19B0.blur[1];
}

ScreenFxBlur *ScreenFx_GetParamsB(int v) {
    screen_fx_002F19B0.flags.radial_blur = v != 0;
    return &screen_fx_002F19B0.blur[0];
}

void ScreenFx_SetEnabledB(int v) {
    screen_fx_002F19B0.flags.shift = v != 0;
}

ScreenFxEcho *ScreenFx_GetParamsC(int v) {
    screen_fx_002F19B0.flags.motion_blur2 = v != 0;
    return &screen_fx_002F19B0.echo[1];
}

ScreenFxEcho *ScreenFx_GetParamsD(int v) {
    screen_fx_002F19B0.flags.motion_blur = v != 0;
    return &screen_fx_002F19B0.echo[0];
}

void ScreenFx_DrawAll(void) {
    s32 sp1C;
    s32 sp18;
    f32 temp_f1;

    if (screen_fx_002F19B0.flags.enabled) {
        GsPkt_SetLayer(screen_fx_002F19B0.layer, -1);
        if (screen_fx_002F19B0.flags.motion_blur) {
            ScreenFx_DrawMotionBlur(&screen_fx_002F19B0.echo[0]);
        }
        ScreenFx_DrawFlash();
        ScreenFx_DrawTint(0);
        GsPkt_EndLayer();
        if ((screen_fx_002F19B0.filter_time += 0.033333335f) > screen_fx_002F19B0.filter_duration) {
            screen_fx_002F19B0.filter_duration = 0.0f;
        }
        if (screen_fx_002F19B0.filter_duration == 0.0f) {
            sceVu0CopyVector(&screen_fx_002F19B0.filter, &screen_fx_002F19B0.filter_to);
        } else {
            sceVu0InterVector(&screen_fx_002F19B0.filter, &screen_fx_002F19B0.filter_from,
                    &screen_fx_002F19B0.filter_to,
                    1.0f - (screen_fx_002F19B0.filter_time / screen_fx_002F19B0.filter_duration));
        }
        GsPkt_SetLayer(screen_fx_002F19B0.layer, 0);
        screen_fx_002F19B0.unk_2C = 0;
        screen_fx_002F19B0.unk_98 = 2;
        screen_fx_002F19B0.unk_28 = 0;
        if (screen_fx_002F19B0.flags.color_filter) {
            ScreenFx_DrawColorFilter(&screen_fx_002F19B0.filter);
        }
        ScreenFx_DrawFade();
        GsPkt_EndLayer();
        return;
    }
    GsPkt_SetLayer(screen_fx_002F19B0.layer, -1);
    if (screen_fx_002F19B0.flags.motion_blur) {
        ScreenFx_DrawMotionBlur(&screen_fx_002F19B0.echo[0]);
    }
    if (screen_fx_002F19B0.flags.motion_blur2) {
        ScreenFx_DrawMotionBlur(&screen_fx_002F19B0.echo[1]);
    }
    if (screen_fx_002F19B0.flags.shift) {
        ScreenFx_ProjectPoint(&sp1C, &sp18);
        if (screen_fx_002F19B0.unk_98 != 1) {
            ScreenFx_DrawShift(sp1C, sp18);
        }
    }
    ScreenFx_DrawTint(0);
    GsPkt_EndLayer();
    GsPkt_SetLayer(screen_fx_002F19B0.layer, 0);
    if (screen_fx_002F19B0.flags.radial_blur) {
        ScreenFx_DrawRadialBlur(&screen_fx_002F19B0.blur[0]);
    }
    if (screen_fx_002F19B0.flags.radial_blur2) {
        ScreenFx_DrawRadialBlur(&screen_fx_002F19B0.blur[1]);
    }
    if (screen_fx_002F19B0.unk_98 != 0) {
        screen_fx_002F19B0.unk_98 -= 1;
    }
    if (screen_fx_002F19B0.flags.weather) {
        Weather_Draw();
    }
    ScreenFx_DrawDistort();
    if (screen_fx_002F19B0.flags.color_filter) {
        ScreenFx_DrawColorFilter(&screen_fx_002F19B0.filter);
    }
    ScreenFx_DrawFade();
    GsPkt_EndLayer();
}

/* .bss */
ScreenFx screen_fx_002F19B0;
u64 screen_fx_update_sbss_00201F78;
