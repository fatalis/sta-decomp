#include "actor.h"
/* The frame count of a model's motion `index`.
 * cf. KFIV's Motion_FrameCount (kfiv-decomp src/game/entity/entity_ai.c). */

u16 Model_GetMotionFrames(Actor *model, u8 index) {
    return model->part_defs[index]->value;
}
