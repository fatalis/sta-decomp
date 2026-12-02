#include "actor.h"
#include "game/enemy.h"

s8 enemy_camera_focused;
s8 enemy_ai_disabled;

void Enemy_SetCameraFocused(s32 value) {
    enemy_camera_focused = value;
}

u8 Enemy_IsCameraFocused(void) {
    return enemy_camera_focused;
}

void Enemy_SetAiDisabled(s32 value) {
    enemy_ai_disabled = value;
}

u8 Enemy_IsAiDisabled(void) {
    return enemy_ai_disabled;
}

f32 Enemy_CalcAlpha(Actor *actor) {
    f32 alpha;

    if (game_settings.unk_43_3) {
        alpha = (1.0f - (1.0f - actor->def->move.unk_0) * (1.0f - actor->enemy.visibility)) *
                (actor->enemy.alpha * actor->enemy.fade);
    } else {
        alpha = actor->enemy.alpha * actor->enemy.fade;
    }
    if (alpha > 1.0f) {
        alpha = 1.0f;
    }
    if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    return alpha;
}

void Enemy_UpdateFade(Actor *actor, f32 dt) {
    f32 visibility;
    f32 timer;
    f32 fade_time;

    timer = actor->enemy.reveal_timer;
    visibility = actor->enemy.visibility;
    if (timer > dt) {
        timer -= dt;
    } else {
        timer = 0.0f;
    }
    actor->enemy.reveal_timer = timer;
    if (timer > 0.0f) {
        visibility = 1.0f;
    } else if (actor->enemy.force_visible || actor->enemy.revealed ||
               !(u8)EnemyScr_Event2020(actor)) {
        visibility += dt / 1.5f;
        if (visibility > 1.0f) {
            visibility = 1.0f;
        }
    } else {
        fade_time = actor->def->move.fade_time;
        if (fade_time == 0.0f) {
            visibility = 0.0f;
        } else {
            visibility -= dt / fade_time;
            if (visibility < 0.0f) {
                visibility = 0.0f;
            }
        }
    }
    actor->enemy.visibility = visibility;
}
