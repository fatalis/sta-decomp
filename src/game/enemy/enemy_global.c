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

    if (game_settings.enemy_visibility) {
        alpha = (1.0f - (1.0f - actor->def->move.base_visibility) *
                                (1.0f - actor->enemy.visibility)) *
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
               !(u8)EnemyScr_IsHidden(actor)) {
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

void Enemy_UpdateTimers(Actor *actor, f32 dt) {
    f32 time;
    u32 ticks;
    s32 damage;
    s32 *hp_ptr;
    s32 hp;
    s32 remaining;
    s32 max_hp;

    if (actor->enemy.status) {
        time = actor->enemy.status_pulse;
        time += dt / 1.5f;
        if (time >= 2.0f) {
            do {
                time -= 2.0f;
            } while (time >= 2.0f);
        }

        actor->enemy.status_pulse = time;
        if (actor->enemy.status & ENEMY_STATUS_POISON) {
            time = actor->enemy.poison_timer + dt;
            ticks = 0;
            if (time >= 3.0f) {
                do {
                    time -= 3.0f;
                    ticks = (u8)(ticks + 3);
                } while (time >= 3.0f);
            }

            actor->enemy.poison_timer = time;
            damage = (u8)ticks;
            if (damage > 0) {
                hp_ptr = &actor->body->hp;
                hp = (u16)*hp_ptr;
                if (hp > 1) {
                    if (damage + 1 < hp) {
                        s32 applied = damage;

                        /* The guarded copy keeps CodeWarrior's retail register allocation. */
                        if (damage > 0) {
                            applied = damage;
                        }

                        hp -= applied;
                        max_hp = actor->def->max_hp;
                        if (hp < 0) {
                            hp = 0;
                        }

                        if (max_hp < hp) {
                            hp = max_hp;
                        }

                        *hp_ptr = (u16)hp;
                        actor->enemy.hp_change = -damage;
                    } else {
                        remaining = hp - 1;
                        hp -= remaining;
                        max_hp = actor->def->max_hp;
                        if (hp < 0) {
                            hp = 0;
                        }

                        if (max_hp < hp) {
                            hp = max_hp;
                        }

                        *hp_ptr = (u16)hp;
                        actor->enemy.hp_change = -remaining;
                    }

                    Enemy_StartIdleMotion(actor);
                }
            }
        }
    }
}
