#include "sdk/math.h"
#include "game/math.h"

f32 CosTable_Lookup(f32 angle) {
    angle -= TWO_PI * (s32)(angle / TWO_PI);
    if (angle < 0.0f) {
        angle += TWO_PI;
    }

    return cosine_table[(s32)(100.0f * angle)];
}

f32 cosine_table[0x278];

void CosTable_Init(void) {
    s32 i;

    for (i = 0; i < 629; i++) {
        cosine_table[i] = cosf(0.0099891657f * i);
    }
}
