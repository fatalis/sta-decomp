/* views: these names have this unit's types under a link alias, their data's own below */
#define gMenuBss_00317230 gMenuBss_00317230__as_input_update
#include "game/input_port.h"

void *memset(void *, s32, u32);
/* Call the out-of-line abs implementation used by the retail code. */
s32 abs__as_Input_Update_2_0015F540(s32);
s32 Pad_GetButtons_1_001D7AF0(s32, s32);
s32 Pad_GetConnected_1_001D7E90(s32, s32);
s32 Pad_RequestAnalog_3_001D7DE8(s32, s32, s32);
s32 Pad_IsAnalog_1_001D7E38(s32, s32);

static inline void clearInput(InputPort *state) {
    if (state) {
        state->buttons = 0;
        state->previousButtons = 0;
        state->buttonMask = 0;
        state->previousMask = 0;
        state->pressed = 0;
        state->repeated = 0;
        state->rightX = 0.0f;
        state->rightY = 0.0f;
        state->leftX = 0.0f;
        state->leftY = 0.0f;
        memset(state->pressure, 0, 0x30);
    }
}

static inline f32 normalizeAxis(u8 raw) {
    s16 sample = (s16)raw - 127;
    s16 adjustment;

    if (abs__as_Input_Update_2_0015F540(sample) < 30) {
        return 0.0f;
    }
    if (sample > 128) {
        sample = 127;
    }
    if (sample < -128) {
        sample = -127;
    }
    adjustment = sample < 0 ? 30 : -30;
    sample += adjustment;
    return sample / 97.0f;
}

void Input_Update_2_0015F540(s32 port) {
    InputPort *state;
    u32 i;
    u32 mode;

    state = &gMenuBss_00317230[port];
    if (state->settleFrames > 0) {
        clearInput(state);
        state->settleFrames--;
        return;
    }
    if (Pad_GetButtons_1_001D7AF0(port, 0) != 6) {
        clearInput(state);
        return;
    }
    switch (mode = Pad_GetConnected_1_001D7E90(port, 0)) {
    case 0:
        Pad_RequestAnalog_3_001D7DE8(port, 0, 3);
        clearInput(state);
        state->settleFrames = 10;
        return;
    case 1:
        Pad_IsAnalog_1_001D7E38(port, 0);
        clearInput(state);
        state->settleFrames = 10;
        return;
    case 2:
        state->mode = mode;
        break;
    default:
        clearInput(state);
        return;
    }
    if (state->mode != 0xFF && state->settleFrames == 0) {
        InputPadRecord *record = Pad_GetRecord_1_001D7B68(port, 0);
        state->previousButtons = state->buttons;
        state->buttons = record->buttons;
        state->pressed = record->pressed;
        state->repeated = record->repeated;
        state->previousMask = state->previousButtons;
        state->buttonMask = state->buttons;
        if (state->mode == 1 || state->mode == 2) {
            state->rightX = normalizeAxis(record->rightX);
            state->rightY = normalizeAxis(record->rightY);
            state->leftX = normalizeAxis(record->leftX);
            state->leftY = normalizeAxis(record->leftY);
        } else {
            state->rightX = 0.0f;
            state->rightY = 0.0f;
            state->leftX = 0.0f;
            state->leftY = 0.0f;
        }
        for (i = 0; i < 12; i++) {
            if (state->mode == 2) {
                f32 f;
                s16 v = record->pressure[i];
                if (v < 0) {
                    f = 0.0f;
                } else if (v > 240) {
                    f = 1.0f;
                } else {
                    f = v / 239.0f;
                }
                state->pressure[i] = f;
            } else {
                state->pressure[i] = 0.0f;
            }
        }
    } else {
        u32 j;

        state->previousButtons = 0;
        state->buttons = 0;
        state->pressed = 0;
        state->repeated = 0;
        state->previousMask = state->previousButtons;
        state->buttonMask = state->buttons;
        state->rightX = 0.0f;
        state->rightY = 0.0f;
        state->leftX = 0.0f;
        state->leftY = 0.0f;
        for (j = 0; j < 12; j++) {
            state->pressure[j] = 0.0f;
        }
        if (state->settleFrames) {
            state->settleFrames--;
        }
    }
}

/* .bss */
#undef gMenuBss_00317230
u8 gPlayerBss_00317274[0x6c] __attribute__((section(".bss"))) __attribute__((aligned(4)));
f32 gPlayerBss_00317270[0x1] __attribute__((section(".bss"))) __attribute__((aligned(4)));
f32 gPlayerBss_0031726C[0x1] __attribute__((section(".bss"))) __attribute__((aligned(4)));
u8 gPlayerBss_00317254[0x18] __attribute__((section(".bss"))) __attribute__((aligned(4)));
f32 gPlayerBss_00317250[0x1] __attribute__((section(".bss"))) __attribute__((aligned(4)));
f32 gPlayerBss_0031724C[0x1] __attribute__((section(".bss"))) __attribute__((aligned(4)));
f32 gPlayerBss_00317248[0x1] __attribute__((section(".bss"))) __attribute__((aligned(4)));
f32 gPlayerBss_00317244[0x1] __attribute__((section(".bss"))) __attribute__((aligned(4)));
f32 gPlayerBss_00317240[0x1] __attribute__((section(".bss"))) __attribute__((aligned(4)));
f32 gPlayerBss_0031723C[0x1] __attribute__((section(".bss"))) __attribute__((aligned(4)));
u8 gMapCommandBss_00317238[0x4] __attribute__((section(".bss"))) __attribute__((aligned(4)));
u16 gMenuBss_00317230[0x4] __attribute__((section(".bss"))) __attribute__((aligned(16)));
