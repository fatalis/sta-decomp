#include "game/math.h"
#include "game/ee.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/input_port.h"
#include "game/input.h"

static inline Vibration *Vibe_FindFree(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (vibration_bss_003172E0.ch[i].active == 0) {
            return &vibration_bss_003172E0.ch[i];
        }
    }
    return NULL;
}

void Vibe_StartA(f32 scale, f32 amp, f32 base, f32 duration, f32 rate) {
    Vibration *v = Vibe_FindFree();

    if (v != NULL) {
        v->scale = scale;
        v->amp = amp;
        v->base = base;
        v->duration = duration;
        v->rate = 16.0f * rate;
        v->time = 0;
        v->motor = 1;
        v->active = 1;
    }
}

void Vibe_StartB(f32 scale, f32 amp, f32 base, f32 duration, f32 rate) {
    Vibration *v = Vibe_FindFree();

    if (v != NULL) {
        v->scale = scale;
        v->amp = amp;
        v->base = base;
        v->duration = duration;
        v->rate = 16.0f * rate;
        v->time = 0;
        v->motor = 0;
        v->active = 1;
    }
}

static inline s32 en_Vibe_Update(void) {
    return !vibration_bss_003172E0.flags.f.b1 && vibration_bss_003172E0.flags.f.b0;
}

void Vibe_Update(s32 on, f32 dt) {
    f32 r;
    f32 acc[2] = { 0 };
    Noise nz;
    s32 i;
    f32 v;

    vibration_bss_003172E0.flags.f.b0 = on != 0;
    nz.fbm = 1;
    nz.fade_ends = 1;
    nz.idx[0] = 0;
    nz.base = 0;
    for (i = 0; i < 16; i++) {
        if (vibration_bss_003172E0.ch[i].active != 0) {
            nz.fade_in = 0.25f * vibration_bss_003172E0.ch[i].duration;
            nz.fade_out = 0.25f * vibration_bss_003172E0.ch[i].duration;
            nz.amp = vibration_bss_003172E0.ch[i].amp;
            nz.base = vibration_bss_003172E0.ch[i].base;
            nz.scale = vibration_bss_003172E0.ch[i].scale;
            nz.roughness = vibration_bss_003172E0.ch[i].rate;
            Noise_Eval(&nz, 1, &r, vibration_bss_003172E0.ch[i].time, 0.0f,
                    vibration_bss_003172E0.ch[i].duration);
            acc[vibration_bss_003172E0.ch[i].motor] += r;
            vibration_bss_003172E0.ch[i].time += dt;
            if (!(vibration_bss_003172E0.ch[i].time <= vibration_bss_003172E0.ch[i].duration)) {
                vibration_bss_003172E0.ch[i].active = 0;
            }
        }
    }
    if (acc[0] < 0.0f) {
        acc[0] = 0.0f;
    }
    if (acc[1] < 0.0f) {
        acc[1] = 0.0f;
    }
    if (!vibration_bss_003172E0.flags.f.b1 && vibration_bss_003172E0.flags.f.b0) {
        if (en_Vibe_Update()) {
            Pad_SetRumbleLarge(0, 0, (s32)acc[0]);
        } else {
            Pad_SetRumbleLarge(0, 0, 0);
        }
        v = (f32)(s32)acc[1] / 255.0f;
        if (vibration_bss_003172E0.flags.f.b1 || !vibration_bss_003172E0.flags.f.b0) {
            Pad_SetRumble(0, 0, 0);
        }
        Pad_SetRumble(0, 0, 255.0f * powf(v, 0.5f));
    }
}

static inline s32 en_Vibe_Enable(void) {
    return !vibration_bss_003172E0.flags.f.b1 && vibration_bss_003172E0.flags.f.b0;
}

void Vibe_Enable(s32 on) {
    vibration_bss_003172E0.flags.f.b1 = on != 0;
    if (on) {
        if (en_Vibe_Enable()) {
            Pad_SetRumbleLarge(0, 0, 0);
        } else {
            Pad_SetRumbleLarge(0, 0, on - on);
        }
        if (vibration_bss_003172E0.flags.f.b1 || !vibration_bss_003172E0.flags.f.b0) {
            Pad_SetRumble(0, 0, 0);
        }
        Pad_SetRumble(0, 0, 255.0f * powf(0.0f, 0.5f));
    }
}

void Vibe_StopAll(void) {
    Pad_SetRumbleLarge(0, 0, 0);
    Pad_SetRumble(0, 0, 0);
    memset(vibration_bss_003172E0.ch, 0, sizeof(vibration_bss_003172E0.ch));
}

void Vibe_Clear(void) {
    memset(&vibration_bss_003172E0, 0, 0x204);
}

/* .bss */
VibeState vibration_bss_003172E0;
