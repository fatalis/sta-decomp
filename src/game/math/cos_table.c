#include "sdk/math.h"
#include "game/math.h"

void CosTable_Init(void) {
    s32 i;

    for (i = 0; i < 629; i++) {
        cosine_table[i] = cosf(0.0099891657f * i);
    }
}
