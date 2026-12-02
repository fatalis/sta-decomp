#ifndef GAME_INPUT_H
#define GAME_INPUT_H

#include "common.h"

/* One rumble effect (Vibe_StartLarge / Vibe_StartSmall): Vibe_Update feeds its first five members
   to Noise_Eval each frame until time passes duration. motor 0 drives the small, on/off motor
   (Pad_SetRumbleSmall, act[0]), 1 the large one (Pad_SetRumble, act[1]). */
typedef struct {
    f32 scale;
    f32 amp;
    f32 base;
    f32 duration;
    f32 rate;
    f32 time;
    u8 motor;
    u8 active;
    u8 pad_1A[6];
} Vibration;

/* The vibration module's state. flags: b0 set by Vibe_Update's caller (vibration on), b1 by
   Vibe_Enable; the motors run while b0 is set and b1 is not. */
typedef struct {
    Vibration ch[16];
    Flags8 flags;
    u8 pad_201[0xF];
} VibeState;

extern VibeState vibe_state;

s32 Pad_AnyButtonPressed(void);
void Vibe_Clear(void);
void Vibe_Enable(s32 on);
void Vibe_StartLarge(f32 scale, f32 amp, f32 base, f32 duration, f32 rate);
void Vibe_StartSmall(f32 scale, f32 amp, f32 base, f32 duration, f32 rate);
void Vibe_StopAll(void);
void Vibe_Update(s32 on, f32 dt);
void Input_Init(void);
void Input_Poll(void);
#endif
