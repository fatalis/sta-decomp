#include "game/gfx.h"
#include "game/data.h"
#include "game/gfx_types.h"
#include "sdk/libvu0.h"

extern GlowFxSlot glow_fx_slots_004BAC50[16];
extern Vec matrix_from_data_001F2160;

void Glow_SetParams(s32, u8 *, u8 *, f32, f32);

void GlowFx_Update(f32 dt) {
    s32 i;
    GlowFxSlot *e = glow_fx_slots_004BAC50;

    for (i = 0; i < 16; i++, e++) {
        if (e->glow != -1 && e->duration != 0.0f) {
            f32 t = e->time - dt;

            e->time = t;
            if (t < 0.0f) {
                s32 ok;

                if (i < 0 || i >= 16) {
                    ok = 0;
                } else if (e->glow == -1) {
                    ok = 0;
                } else {
                    ok = 1;
                }
                if (ok) {
                    Glow_Enable(e->glow);
                    e->glow = -1;
                    glow_fx_sbss_002023AC--;
                }
            } else {
                f32 r = t / e->duration;

                Glow_SetParams(e->glow, e->pos, e->color, r * e->radius, r * e->height);
            }
        }
    }
}

static inline s32 valid_GlowFx_Stop(s32 i) {
    s32 ok;

    if (i < 0 || i >= 16) {
        ok = 0;
    } else if (glow_fx_slots_004BAC50[i].glow == -1) {
        ok = 0;
    } else {
        ok = 1;
    }
    return ok;
}

static inline s32 release(s32 i) {
    s32 ok;

    if (i < 0 || i >= 16) {
        ok = 0;
    } else if (glow_fx_slots_004BAC50[i].glow == -1) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (!ok) {
        return 0;
    }
    Glow_Enable(glow_fx_slots_004BAC50[i].glow);
    glow_fx_slots_004BAC50[i].glow = -1;
    glow_fx_sbss_002023AC--;
    return 1;
}

s32 GlowFx_Stop(s32 i, s32 unused, f32 t) {
    if (!valid_GlowFx_Stop(i)) {
        return 0;
    }
    if (t == 0.0f) {
        return release(i);
    }
    glow_fx_slots_004BAC50[i].time = t;
    glow_fx_slots_004BAC50[i].duration = t;
    return 1;
}

s32 GlowFx_StopAll(void) {
    s32 i;
    GlowFxSlot *e = glow_fx_slots_004BAC50;

    for (i = 0; i < 16; i++, e++) {
        s32 ok;

        if (i < 0 || i >= 16) {
            ok = 0;
        } else if (e->glow == -1) {
            ok = 0;
        } else {
            ok = 1;
        }
        if (ok) {
            Glow_Enable(e->glow);
            e->glow = -1;
            glow_fx_sbss_002023AC--;
        }
    }
    return 1;
}

s32 GlowFx_SetParams(s32 i, s32 p, s32 q, f32 x, f32 y) {
    s32 ok;
    GlowFxSlot *e;

    if (i < 0 || i >= 16) {
        ok = 0;
    } else if (glow_fx_slots_004BAC50[i].glow == -1) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (!ok) {
        return 0;
    }
    e = &glow_fx_slots_004BAC50[i];
    sceVu0CopyVector(e->pos, (void *)p);
    sceVu0CopyVector(glow_fx_slots_004BAC50[i].color, (void *)q);
    glow_fx_slots_004BAC50[i].radius = x;
    glow_fx_slots_004BAC50[i].height = y;
    Glow_SetParams(e->glow, (u8 *)((void *)p), (u8 *)((void *)q), x, y);
    return 1;
}

static inline s32 find(void) {
    s32 i;
    GlowFxSlot *e;

    if (glow_fx_sbss_002023AC == 16) {
        return -1;
    }
    for (i = 0, e = glow_fx_slots_004BAC50; i < 16; i++, e++) {
        if (e->glow == -1) {
            return i;
        }
    }
    return -1;
}

static inline s32 valid_GlowFx_Start(s32 i) {
    s32 ok;

    if (i < 0 || i >= 16) {
        ok = 0;
    } else if (glow_fx_slots_004BAC50[i].glow == -1) {
        ok = 0;
    } else {
        ok = 1;
    }
    return ok;
}

static inline void setup(s32 i) {
    s32 ok;
    GlowFxSlot *f;

    if (i < 0 || i >= 16) {
        ok = 0;
    } else if (glow_fx_slots_004BAC50[i].glow == -1) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok) {
        f = (GlowFxSlot *)((s32)glow_fx_slots_004BAC50 + (i << 6));
        sceVu0CopyVector(f->pos, &matrix_from_data_001F2160);
        sceVu0CopyVector(f->color, &zero_vec_003139A0);
        glow_fx_slots_004BAC50[i].radius = 0.0f;
        glow_fx_slots_004BAC50[i].height = 0.0f;
        Glow_SetParams(f->glow, (u8 *)(&matrix_from_data_001F2160), (u8 *)(&zero_vec_003139A0),
                (f32)(0.0f), (f32)(0.0f));
    }
}

s32 GlowFx_Start(void) {
    s32 i = find();

    if (i != -1) {
        s32 h = Glow_Add((s32)(0), (f32 *)(&matrix_from_data_001F2160), (f32 *)(&zero_vec_003139A0),
                (f32)(0.0f), (f32)(0.0f));
        GlowFxSlot *e = &glow_fx_slots_004BAC50[i];

        e->glow = h;
        glow_fx_slots_004BAC50[i].time = 0;
        glow_fx_slots_004BAC50[i].duration = 0;
        setup(i);
        glow_fx_sbss_002023AC++;
    }
    return i;
}

void GlowFx_Init(void) {
    s32 i;

    for (i = 15; i >= 0; i--) {
        glow_fx_slots_004BAC50[i].glow = -1;
    }
}

u8 glow_fx_sbss_002023AC;
