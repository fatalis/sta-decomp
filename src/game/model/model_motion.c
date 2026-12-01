#include "actor.h"
/* The frame count of a model's motion `index`.
 * cf. KFIV's Motion_FrameCount (kfiv-decomp src/game/entity/entity_ai.c). */

typedef unsigned char u8;
typedef unsigned short u16;


u16 Model_GetMotionFrames_2_0013F5A0(s8 * model_in, u8 index) {
    Actor * model = (Actor *)model_in;

    return model->partDefs[index]->value;
}
