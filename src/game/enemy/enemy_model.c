#include "game/gfx.h"
#include "game/core.h"
#include "actor.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "game/math.h"
#include "game/enemy.h"
#include "game/effect.h"

#define WRAPV(x, y)                                            \
    ((((PI + (x)) - TWO_PI * (s32)(INV_TWO_PI * (PI + (x)))) + \
             ((PI + (y)) < 0.0f ? TWO_PI : 0.0f)) -            \
            PI)

void Enemy_UpdateModelMatrix(Actor *actor) {
    ActorCtl *ctl;
    f32 *angle;

    if (actor == NULL || actor->body == NULL) {
        return;
    }
    ctl = &actor->body->ctl;
    ctl->model = actor->model;
    ctl->base = actor->body;
    ctl->parts = actor->parts;
    ctl->body = ctl->base;
    ctl->def = actor->def;
    ctl->motions = actor->motions;
    ctl->inst_handle = ctl->base->inst;
    if (ctl->inst_handle != NULL) {
        ctl->inst = *ctl->inst_handle;
    }
    ctl->frame = Mdl_GetFrameData(ctl->inst_handle);
    angle = &ctl->base->rot.x;
    *angle = WRAPV(ctl->base->rot.x, *angle);
    angle = &ctl->base->rot.y;
    *angle = WRAPV(ctl->base->rot.y, *angle);
    angle = &ctl->base->rot.z;
    *angle = WRAPV(ctl->base->rot.z, *angle);
    sceVu0CopyVector(&ctl->base->prev_pos, &ctl->base->pos);
    sceVu0CopyVector(&ctl->base->prev_rot, &ctl->base->rot);
    sceVu0CopyMatrix(&ctl->body->m, &mtx_identity);
    ctl->scale[0] = (f32)(u32)actor->def->scale_x * ctl->body->scale.x / 4096.0f;
    ctl->scale[1] = (f32)(u32)actor->def->scale_y * ctl->body->scale.y / 4096.0f;
    ctl->scale[2] = (f32)(u32)actor->def->scale_z * ctl->body->scale.z / 4096.0f;
    ctl->body->m.m[0].x = ctl->scale[0];
    ctl->body->m.m[1].y = ctl->scale[1];
    ctl->body->m.m[2].z = ctl->scale[2];
    sceVu0RotMatrixY(&ctl->orient, &ctl->body->m, WRAP(ctl->body->rot.y));
    sceVu0CopyMatrix(&ctl->body->m, &ctl->orient);
    sceVu0CopyVector(&ctl->body->m.m[3], &ctl->body->pos);
    ctl->body->m.m[3].w = 1.0f;
    sceVu0CopyVector(&ctl->pos, &ctl->base->pos);
    sceVu0CopyVector(&ctl->velocity, &ctl->base->velocity);
    sceVu0CopyVector(&ctl->root_motion, &vec_zero);
    ctl->ground_hit.group_counts = 0;
}

void ActorList_Init(MemPool *pool, struct MdlPool *models) {
    u16 i;

    enemy_pool = pool;
    enemy_mdl_pool = models;
    memset(&actor_list, 0, sizeof(ActorList));
    for (i = 0; i < 0x81; i++) {
        actor_list.free_slots[i] = i;
    }
    actor_list.free_count = 0x81;
}

EnemyType *EnemyType_Get(s32 id) {
    if (id < 0 || id > 0xFF) {
        return NULL;
    }
    if (!enemy_type_file) {
        return NULL;
    }
    return &((EnemyType *)(enemy_type_file + 16))[id];
}

s32 EnemyType_LoadTable(MemPool *pool) {
    u32 size;
    u8 **data;

    Arc_LoadFile(0x3F114AF, pool, &data, &size);
    enemy_type_file = *data;
    return 0;
}

void Enemy_UpdateSfxTransform(Actor *actor) {
    f32 mtx[16];
    f32 local[16];
    MdlFrame *frame;
    s32 i;
    ActorEffectDef *effect;
    s32 def_off;
    s32 fx_off;
    ActorBody *body;
    ActorCtl *ctl;
    MdlInst *inst;

    if (actor != NULL) {
        body = actor->body;
        ctl = &body->ctl;
        if (body->ctl.def->has_effects) {
            inst = *body->inst;
            i = 0;
            def_off = 0;
            fx_off = 0;
            frame = (MdlFrame *)((s32)inst->data +
                                 gs_dbuff_index * (inst->bone_count * 0x140 + 0x200));
            do {
                effect = ((ActorDef *)((s8 *)ctl->def + def_off))->effects;
                if (effect->sfx_id != 0) {
                    sceVu0CopyMatrix(mtx, &frame->bones[effect->part + 1].m);
                    Mtx_Compose(local, &effect->pos, &effect->rot, &effect->scale);
                    sceVu0MulMatrix(mtx, mtx, local);
                    Sfx_SetTransform(((ActorBody *)((s8 *)ctl->body + fx_off))->effects[0], mtx);
                }
                i++;
                def_off += sizeof(ActorEffectDef);
                fx_off += sizeof(FxInstance *);
            } while (i < 8);
        }
    }
}

u8 *enemy_type_file;
