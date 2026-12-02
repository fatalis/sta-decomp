#include "game/ee.h"

Vec Credits_InterpRect(u32 time, CreditsKey *key) {
    Vec rect;

    if (credits_ease_funcs[key->ease]) {
        f32 t = credits_ease_funcs[key->ease](key, time);

        rect.x = key[0].value.rect.x + t * (key[1].value.rect.x - key[0].value.rect.x);
        rect.y = key[0].value.rect.y + t * (key[1].value.rect.y - key[0].value.rect.y);
        rect.z = key[0].value.rect.z + t * (key[1].value.rect.z - key[0].value.rect.z);
        rect.w = key[0].value.rect.w + t * (key[1].value.rect.w - key[0].value.rect.w);
    }
    return rect;
}
