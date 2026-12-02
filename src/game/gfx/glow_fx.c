#include "game/gfx.h"
#include "game/math.h"
#include "game/gfx_types.h"
#include "sdk/libvu0.h"

GlowFxSlot glow_fx_slots[16];
u8 glow_fx_count;

void GlowFx_Update(f32 dt) {
    s32 i;
    GlowFxSlot *slot = glow_fx_slots;

    for (i = 0; i < 16; i++, slot++) {
        if (slot->glow != -1 && slot->duration != 0.0f) {
            f32 t = slot->time - dt;

            slot->time = t;
            if (t < 0.0f) {
                s32 ok;

                if (i < 0 || i >= 16) {
                    ok = 0;
                } else if (slot->glow == -1) {
                    ok = 0;
                } else {
                    ok = 1;
                }
                if (ok) {
                    Glow_Release(slot->glow);
                    slot->glow = -1;
                    glow_fx_count--;
                }
            } else {
                f32 frac = t / slot->duration;

                Glow_SetParams(slot->glow, &slot->pos, &slot->color, frac * slot->radius,
                        frac * slot->height);
            }
        }
    }
}

static inline s32 GlowFx_IsLive(s32 i) {
    s32 ok;

    if (i < 0 || i >= 16) {
        ok = 0;
    } else if (glow_fx_slots[i].glow == -1) {
        ok = 0;
    } else {
        ok = 1;
    }
    return ok;
}

static inline s32 GlowFx_ReleaseSlot(s32 slot) {
    s32 ok;

    if (slot < 0 || slot >= 16) {
        ok = 0;
    } else if (glow_fx_slots[slot].glow == -1) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (!ok) {
        return 0;
    }
    Glow_Release(glow_fx_slots[slot].glow);
    glow_fx_slots[slot].glow = -1;
    glow_fx_count--;
    return 1;
}

s32 GlowFx_Stop(f32 fade, s32 slot) {
    if (!GlowFx_IsLive(slot)) {
        return 0;
    }
    if (fade == 0.0f) {
        return GlowFx_ReleaseSlot(slot);
    }
    glow_fx_slots[slot].time = fade;
    glow_fx_slots[slot].duration = fade;
    return 1;
}

s32 GlowFx_StopAll(void) {
    s32 i;
    GlowFxSlot *slot = glow_fx_slots;

    for (i = 0; i < 16; i++, slot++) {
        s32 ok;

        if (i < 0 || i >= 16) {
            ok = 0;
        } else if (slot->glow == -1) {
            ok = 0;
        } else {
            ok = 1;
        }
        if (ok) {
            Glow_Release(slot->glow);
            slot->glow = -1;
            glow_fx_count--;
        }
    }
    return 1;
}

s32 GlowFx_SetParams(s32 slot, Vec *pos, Vec *color, f32 radius, f32 height) {
    s32 ok;
    GlowFxSlot *entry;

    if (slot < 0 || slot >= 16) {
        ok = 0;
    } else if (glow_fx_slots[slot].glow == -1) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (!ok) {
        return 0;
    }
    entry = &glow_fx_slots[slot];
    sceVu0CopyVector(&entry->pos, pos);
    sceVu0CopyVector(&glow_fx_slots[slot].color, color);
    glow_fx_slots[slot].radius = radius;
    glow_fx_slots[slot].height = height;
    Glow_SetParams(entry->glow, pos, color, radius, height);
    return 1;
}

static inline s32 GlowFx_FindFree(void) {
    s32 i;
    GlowFxSlot *slot;

    if (glow_fx_count == 16) {
        return -1;
    }
    for (i = 0, slot = glow_fx_slots; i < 16; i++, slot++) {
        if (slot->glow == -1) {
            return i;
        }
    }
    return -1;
}

static inline void GlowFx_ResetSlot(s32 slot) {
    s32 ok;
    GlowFxSlot *entry;

    if (slot < 0 || slot >= 16) {
        ok = 0;
    } else if (glow_fx_slots[slot].glow == -1) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok) {
        entry = (GlowFxSlot *)((s32)glow_fx_slots + (slot << 6));
        sceVu0CopyVector(&entry->pos, &vec_origin);
        sceVu0CopyVector(&entry->color, &vec_zero);
        glow_fx_slots[slot].radius = 0.0f;
        glow_fx_slots[slot].height = 0.0f;
        Glow_SetParams(entry->glow, &vec_origin, &vec_zero, (f32)(0.0f), (f32)(0.0f));
    }
}

s32 GlowFx_Start(void) {
    s32 slot = GlowFx_FindFree();

    if (slot != -1) {
        s32 glow = Glow_Add(
                (s32)(0), (f32 *)(&vec_origin), (f32 *)(&vec_zero), (f32)(0.0f), (f32)(0.0f));
        GlowFxSlot *entry = &glow_fx_slots[slot];

        entry->glow = glow;
        glow_fx_slots[slot].time = 0;
        glow_fx_slots[slot].duration = 0;
        GlowFx_ResetSlot(slot);
        glow_fx_count++;
    }
    return slot;
}

void GlowFx_Init(void) {
    s32 i;

    for (i = 15; i >= 0; i--) {
        glow_fx_slots[i].glow = -1;
    }
}
