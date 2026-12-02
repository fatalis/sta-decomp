#include "game/mdl.h"

f32 Mdl_GetMotionLength(MdlRes *res, u16 motion) {
    f32 len;

    if (res->motion_count == 0) {
        len = 0.0f;
    } else {
        len = 0.00041666668f * (f32) *
              (s32 *)(res->file->addr +
                      ((MdlMotion *)((MdlMesh *)((s32)res + 0x40) + res->mesh_count))[motion].data +
                      4);
    }
    return len;
}
