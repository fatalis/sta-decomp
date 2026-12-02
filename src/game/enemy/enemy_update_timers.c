#include "game/enemy.h"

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
        if (actor->enemy.status & 1) {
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
