#include "actor.h"
#include "game/gfx.h"
#include "game/effect.h"
#include "game/math.h"
#include "sdk/math.h"
#include "sdk/libvu0.h"
#include "game/texture.h"
#include "game/enemy.h"

/* Declared top down: CodeWarrior emits .bss in reverse. */
FxInstance sfx_instances[0x100];
MdlRes **sfx_system_models[0x40];
u8 sfx_world_offset[0x10];
s32 sfx_system_offsets[0x400];
u32 fx_particle_max;

s32 Sfx_Release(void *ptr) {
    FxInstance *inst = ptr;

    if (ptr < (void *)sfx_instances || ptr > (void *)&sfx_instances[0xFF]) {
        return 0;
    }
    Sfx_Free(inst);
    inst->active = 1;
    inst->released = 1;
    inst->stop = 1;
    return 1;
}

void Sfx_Free(FxInstance *inst) {
    u32 n;
    u32 i;
    FxNode *node;

    if (inst->active) {
        if (!inst->released) {
            n = inst->node_count;
            for (i = 1; i < n; i++) {
                node = &inst->nodes[i];
                switch (inst->emitters[i]->draw.type) {
                case 1:
                    if (node->tex) {
                        Tex_Release(node->tex);
                        node->tex = NULL;
                    }
                    break;
                case 2:
                    break;
                }
            }
        }
        inst->active = 0;
        inst->visible = 0;
        inst->stop = 0;
        inst->released = 0;
        inst->in_range = 0;
    }
}

void Sfx_RequestStop(FxInstance *inst) {
    inst->stop = 1;
}

f32 Sfx_GetScale(FxInstance *inst) {
    return inst->scale;
}

void Sfx_SetScale(FxInstance *inst, f32 scale) {
    inst->scale = scale;
}

f32 Sfx_GetAlpha(FxInstance *inst) {
    return inst->alpha;
}

void Sfx_SetAlpha(FxInstance *inst, f32 alpha) {
    inst->alpha = alpha;
}

Attack *Sfx_GetAttack(FxInstance *inst) {
    return &inst->attack;
}

s32 Sfx_SetAttack(FxInstance *inst, Attack *attack) {
    if (!inst) {
        return 0;
    }
    inst->attack = *attack;
    inst->has_attack = 1;
    return 1;
}

inline s32 Sfx_PlayerHasBody(void) {
    s32 result = 0;

    if (player_sbss_002022E4 != NULL && player_sbss_002022E4->body != NULL) {
        result = 1;
    }
    return result;
}

inline s32 sgn(f32 v) {
    s32 s = 1;

    if (v < 0.0f) {
        s = -1;
    }
    return s;
}

void Sfx_AimMatrix(s8 *mtx, f32 max_yaw, f32 max_pitch) {
    f32 *rows;
    f32 yaw_to;
    f32 pitch_to;
    f32 rot_only[4][4];
    f32 rot[4][4];
    f32 yaw;
    f32 pitch;
    s32 unused;

    if (mtx != NULL) {
        rows = mtx;
        Vec_GetYawPitchBetween(rows + 12, rows + 8,
                Sfx_PlayerHasBody() ? &player_sbss_002022E4->body->ctl.pos : &vec_origin, &yaw_to,
                &pitch_to);
        yaw = yaw_to;
        yaw = fabsf(yaw) < max_yaw ? yaw : max_yaw * (f32)(yaw < 0.0f ? -1 : 1);
        pitch = pitch_to;
        pitch = fabsf(pitch) < max_pitch ? pitch : max_pitch * (f32)(pitch < 0.0f ? -1 : 1);
        sceVu0RotMatrixX(rot, &mtx_identity, WRAP(pitch));
        sceVu0RotMatrixY(rot, rot, WRAP(yaw));
        sceVu0CopyMatrix(rot_only, rows);
        sceVu0CopyVector(rot_only[3], &vec_origin);
        sceVu0MulMatrix(rot_only, rot_only, rot);
        sceVu0CopyVector(rows, rot_only[0]);
        sceVu0CopyVector(rows + 4, rot_only[1]);
        sceVu0CopyVector(rows + 8, rot_only[2]);
    }
}

void Sfx_ReleaseOwned(Actor *actor) {
    Actor **handle = Actor_GetHandle(actor);
    s32 i = 0;
    FxInstance *inst = sfx_instances;

    do {
        if ((s32)inst->owner == (s32)handle) {
            inst->owner = 0;
        }
        i++;
        inst++;
    } while (i < 0x100);
}

s32 Sfx_GetOwner(FxInstance *inst) {
    s32 *owner;

    if (inst == NULL) {
        return 0;
    }
    owner = inst->owner;
    if (owner != NULL) {
        return *owner;
    }
    return 0;
}

void Sfx_SetOwner(void *ptr, Actor *actor) {
    FxInstance *inst = ptr;

    if (ptr && actor) {
        inst->owner = (s32 *)Actor_GetHandle(actor);
    }
}

void Sfx_SetEnabled(FxInstance *inst, int on) {
    if (inst) {
        inst->enabled = on;
    }
}

void Sfx_SetLine(FxInstance *inst, CollSegment *line) {
    if (inst) {
        if (line) {
            inst->line = *line;
            inst->use_line = 1;
            return;
        }
        {
            int off = 0;

            inst->use_line = off;
        }
    }
}

void Sfx_GetMatrix(void *ptr, Mtx *dst) {
    FxInstance *inst = ptr;

    if (ptr) {
        sceVu0CopyMatrix(dst, &inst->m);
    }
}

void Sfx_SetPosition(FxInstance *inst, Vec *pos) {
    if (inst != 0) {
        sceVu0CopyVector(&inst->m.m[3], pos);
    }
}

void Sfx_SetMatrixOrAim(void *ptr, void *src) {
    Mtx *mtx = src;
    FxInstance *inst = ptr;

    if (ptr != NULL) {
        if (inst->header->aim) {
            Mtx_RotateToward(&inst->m, mtx->m[2].x, mtx->m[2].z);
            sceVu0CopyVector(&inst->m.m[3], &mtx->m[3]);
            return;
        }
        sceVu0CopyMatrix(&inst->m, mtx);
    }
}

void Sfx_SetTransform(FxInstance *inst, Mtx *src) {
    Mtx mtx;

    if (inst != NULL) {
        Mtx_FromTransform(&mtx, src);
        if (inst != NULL) {
            if (inst->header->aim) {
                Mtx_RotateToward(&inst->m, mtx.m[2].x, mtx.m[2].z);
                sceVu0CopyVector(&inst->m.m[3], &mtx.m[3]);
                return;
            }
            sceVu0CopyMatrix(&inst->m, &mtx);
        }
    }
}

void Sfx_OffsetAll(f32 *offset) {
    s32 i;
    FxInstance *inst;

    inst = sfx_instances;
    for (i = 0; i < 0x100; i++, inst++) {
        if (inst->active) {
            sceVu0AddVector(&inst->m.m[3], &inst->m.m[3], offset);
            inst->m.m[3].w = 1.0f;
        }
    }
    sceVu0CopyVector(sfx_world_offset, offset);
    for (i = 0; i < fx_particle_max; i++) {
        if (fx_particles[i].active && !fx_particles[i].local) {
            sceVu0AddVector(&fx_particles[i], &fx_particles[i], offset);
            sceVu0AddVector(&fx_particles[i].prev_pos, &fx_particles[i].prev_pos, offset);
            fx_prims[i][gs_dbuff_index].x += offset[0];
            fx_prims[i][gs_dbuff_index].y += offset[1];
            fx_prims[i][gs_dbuff_index].z += offset[2];
        }
    }
}
