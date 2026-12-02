#include "game/ee.h"

Color Credits_InterpColor(u32 time, CreditsKey *key) {
    Color r;

    if (credits_ease_funcs[key->ease]) {
        f32 t = credits_ease_funcs[key->ease](key, time);

        r.r = key[0].value.c.color.r +
              t * ((f32)key[1].value.c.color.r - (f32)key[0].value.c.color.r);
        r.g = key[0].value.c.color.g +
              t * ((f32)key[1].value.c.color.g - (f32)key[0].value.c.color.g);
        r.b = key[0].value.c.color.b +
              t * ((f32)key[1].value.c.color.b - (f32)key[0].value.c.color.b);
        r.a = key[0].value.c.color.a +
              t * ((f32)key[1].value.c.color.a - (f32)key[0].value.c.color.a);
    }
    return r;
}
