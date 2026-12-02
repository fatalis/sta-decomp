#include "game/player.h"
#include "sdk/stdlib.h"
#include "game/item_id.h"

s32 Combat_CalcDamage(AttackDamage *hit, u16 *resist, s32 magic) {
    s32 i;
    f32 physical;
    f32 elemental;
    f32 part;
    f32 total;
    u8 crit_chance;

    physical = 0.0f;
    elemental = 0.0f;
    for (i = 0; i < 3; i++) {
        part = u2f(hit->damage[i]) * (200.0f - u2f(resist[i + 1])) / 200.0f;
        if (part > 0.0f) {
            physical += part;
        }
    }

    for (i = 3; i < 6; i++) {
        part = u2f(hit->damage[i]) * (200.0f - u2f(resist[i + 2])) / 200.0f;
        if (part > 0.0f) {
            elemental += part;
        }
    }

    if (magic) {
        physical *= 0.3f;
    } else {
        elemental *= 0.3f;
    }

    total = physical + elemental;
    if (!magic) {
        total *= hit->scale;
    }

    if (Player_GetEquipEffect(EFFECT_CRITICAL, &crit_chance, 1, 1)) {
        if (rand() % 100 < crit_chance) {
            total *= 1.5f;
        }
    }

    return total;
}

s32 Combat_SumDamage(u16 *damage, u16 *resist) {
    f32 sum = 0.0f;
    f32 part;
    s32 i;

    for (i = 0; i < 3; i++) {
        part = (f32)damage[i] * (200.0f - (f32)resist[i + 1]) / 200.0f;
        if (part > 0.0f) {
            sum += part;
        }
    }

    for (i = 3; i < 6; i++) {
        part = (f32)damage[i] * (200.0f - (f32)resist[i + 2]) / 200.0f;
        if (part > 0.0f) {
            sum += part;
        }
    }

    return sum;
}
