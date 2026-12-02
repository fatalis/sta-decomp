#include "game/math.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/enemy.h"
#include "game/player.h"
#include "game/map.h"
#include "game/map_object.h"

s32 MapObj_CheckFacing(MapObjArea *area, s32 idx) {
    f32 player_pos[4];
    f32 local[4];
    f32 delta[4];
    MtxF mtx;
    CollHit hit;
    Vec ray[2];
    MapObjState *state;
    MapObjNode *node;
    MapObjEntry *entry;
    MdlFrame *frame;
    ActorCtl *ctl;
    f32 d;

    state = &area->states[idx];
    entry = &area->entries[idx];
    node = &area->nodes[entry->node_index];
    frame = Mdl_GetFrameData(state->model);
    ctl = Player_GetBodyState();
    if (ctl == 0) {
        return 0;
    }
    if (!state->visible) {
        return 0;
    }
    if (state->status) {
        return 0;
    }
    Player_GetFootPos(player_pos);
    sceVu0SubVector(delta, player_pos, &frame->bones[1].m.m[3]);
    if (!node->unk_13.f.b3) {
        delta[1] = 0.0f;
    }
    d = sqrtf(sceVu0InnerProduct(delta, delta));
    if (!(d <= u2f(node->reach))) {
        return 0;
    }
    sceVu0CopyMatrix(&mtx, &frame->bones[1].m);
    sceVu0CopyVector(mtx.m[3], &vec_zero);
    mtx.m[3][3] = 1.0f;
    sceVu0InversMatrix(&mtx, &mtx);
    sceVu0ApplyMatrix(local, &mtx, delta);
    d = fabsf(atan2f(-local[0], -local[2]));
    if (!(d <= PI * u2f(node->unk_0C) / 180.0f)) {
        return 0;
    }
    if (!node->flags.f.b6) {
        sceVu0ScaleVector(delta, delta, -1.0f);
        d = atan2f(-delta[0], -delta[2]) - WRAP(ctl->body->rot.y);
        if (fabsf(WRAP(d)) <= 0.5235988f) {
            return 1;
        }
    } else {
        sceVu0RotMatrixX(&mtx, &mtx_identity, WRAP(WRAP(ctl->body->rot.x)));
        sceVu0RotMatrixZ(&mtx, &mtx, WRAP(WRAP(ctl->body->rot.z)));
        sceVu0RotMatrixY(&mtx, &mtx, WRAP(WRAP(PI + ctl->body->rot.y)));
        local[0] = 0.0f;
        local[1] = 0.0f;
        local[2] = u2f(node->reach);
        local[3] = 1.0f;
        sceVu0ApplyMatrix(local, &mtx, local);
        sceVu0CopyVector(&ray[0], ctl->body);
        sceVu0AddVector(&ray[1], ctl->body, local);
        memset(&hit, 0, 0x40);
        if (MapColl_CapsuleCast(area, &hit, ray, idx, 6, 1)) {
            return 1;
        }
    }
    return 0;
}

s32 MapObj_IsActorNear(Vec *center, s32 with_y, f32 radius) {
    Vec pos;
    Actor *actor;

    radius = radius * radius;
    Player_GetFootPos(&pos);
    if (with_y != 0) {
        if (Vec_DistSq(&pos, center) <= radius) {
            return 1;
        }
    } else {
        if (Vec_DistSqXZ(&pos, center) <= radius) {
            return 1;
        }
    }
    actor = ActorList_FirstActive();
    if (actor != NULL) {
        do {
            if (actor->id != 0) {
                Enemy_CopyPosition(actor, &pos);
                if (with_y != 0) {
                    if (Vec_DistSq(&pos, center) <= radius) {
                        return 1;
                    }
                } else {
                    if (Vec_DistSqXZ(&pos, center) <= radius) {
                        return 1;
                    }
                }
            }
            actor = ActorList_NextActive();
        } while (actor != NULL);
    }
    return 0;
}
