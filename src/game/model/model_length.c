#include "game/mdl.h"

f32 Mdl_GetMotionLength(MdlRes *t, u16 i) {
    f32 r;

    if (t->motion_count == 0) {
        r = 0.0f;
    } else {
        r = 0.00041666668f * (f32) *
            (s32 *)(t->file->addr +
                    ((MdlMotion *)((MdlMesh *)((s32)t + 0x40) + t->mesh_count))[i].data + 4);
    }
    return r;
}
