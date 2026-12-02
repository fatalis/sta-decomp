#include "game/gfx.h"
#include "game/effect.h"
#include "sdk/math.h"
#include "game/player.h"

static inline f32 Fx_DegToRad(f32 x) {
    return x ? 0.01745f * x : 0.0f;
}

static inline f32 Fx_DegToRadB(f32 x) {
    f32 r = 0.0f;

    if (x == r) {
    } else {
        r = 0.01745f * x;

        return r;
    }

    return r;
}

#define SPAWN_IN_SHAPE(OUT, T)                                                                 \
    {                                                                                          \
        FxShape shape_buf;                                                                     \
        Vec line_pos;                                                                          \
        Vec on_line;                                                                           \
        Vec in_box;                                                                            \
        Vec box_x;                                                                             \
        Vec box_y;                                                                             \
        Vec box_z;                                                                             \
        Vec box_center;                                                                        \
        Vec box_dx;                                                                            \
        Vec box_dy;                                                                            \
        Vec box_dz;                                                                            \
        header = inst->header;                                                                 \
        inst_time = inst->time;                                                                \
        shape = &shape_buf;                                                                    \
        if (header->curveMask) {                                                               \
            shape_buf = inst->shape;                                                           \
            Fx_EvalShapeCurves(shape, header, inst_time);                                      \
        } else {                                                                               \
            shape = &inst->shape;                                                              \
        }                                                                                      \
        if (inst->use_line) {                                                                  \
            CollSegment *l = &inst->line;                                                      \
            line_t = 1.5259022e-05f * (f32)(u32)(Rand_Next() & 0xFFFF);                        \
            sceVu0ScaleVector(&line_pos, l->d, l->d[3] * line_t);                              \
            sceVu0AddVector(&line_pos, &line_pos, l->p);                                       \
            Fx_RandomInSphere(OUT, l->p[3], 1.0f);                                             \
            sceVu0AddVector(OUT, OUT, &line_pos);                                              \
            OUT->w = 1.0f;                                                                     \
        } else {                                                                               \
            switch (header->shape) {                                                           \
            case 0:                                                                            \
                Fx_RandomInSphere(OUT, shape->radius0, shape->exp0);                           \
                OUT->x += shape->p0.x;                                                         \
                OUT->y += shape->p0.y;                                                         \
                OUT->z += shape->p0.z;                                                         \
                break;                                                                         \
            case 1:                                                                            \
                T = 1.5259022e-05f * (f32)(u32)(Rand_Next() & 0xFFFF);                         \
                on_line.x = shape->p0.x + T * (shape->p1.x - shape->p0.x);                     \
                on_line.y = shape->p0.y + T * (shape->p1.y - shape->p0.y);                     \
                on_line.z = shape->p0.z + T * (shape->p1.z - shape->p0.z);                     \
                Fx_RandomInSphere(OUT, shape->radius0 + T * (shape->radius1 - shape->radius0), \
                        shape->exp0 + T * (shape->exp1 - shape->exp0));                        \
                sceVu0AddVector(OUT, OUT, &on_line);                                           \
                break;                                                                         \
            case 2:                                                                            \
                rand_x = -1.0f + 2.0f * (1.5259022e-05f * (f32)(u32)(Rand_Next() & 0xFFFF));   \
                rand_y = -1.0f + 2.0f * (1.5259022e-05f * (f32)(u32)(Rand_Next() & 0xFFFF));   \
                rand_z = -1.0f + 2.0f * (1.5259022e-05f * (f32)(u32)(Rand_Next() & 0xFFFF));   \
                sceVu0CopyVector(&box_x, &shape->r[0]);                                        \
                sceVu0CopyVector(&box_y, &shape->r[1]);                                        \
                sceVu0CopyVector(&box_z, &shape->r[2]);                                        \
                sceVu0CopyVector(&box_center, &shape->r[3]);                                   \
                sceVu0CopyVector(&in_box, &box_center);                                        \
                sceVu0ScaleVector(&box_dx, &box_x, rand_x);                                    \
                sceVu0AddVector(&in_box, &box_dx, &in_box);                                    \
                sceVu0ScaleVector(&box_dy, &box_y, rand_y);                                    \
                sceVu0AddVector(&in_box, &box_dy, &in_box);                                    \
                sceVu0ScaleVector(&box_dz, &box_z, rand_z);                                    \
                sceVu0AddVector(&in_box, &box_dz, &in_box);                                    \
                Fx_RandomInSphere(OUT, shape->radius0, shape->exp0);                           \
                sceVu0AddVector(OUT, OUT, &in_box);                                            \
                break;                                                                         \
            }                                                                                  \
            OUT->w = 1.0f;                                                                     \
        }                                                                                      \
        sceVu0AddVector((Vec *)part, (Vec *)part, OUT);                                        \
    }

s32 Fx_SpawnParticle(s32 part_id, s32 node_idx, FxParticle *parent, FxInstance *inst,
        FxEmitter *emitter, FxNode *node, FxSample *sample) {
    Vec offset;
    Mtx parent_mtx;
    Vec offset2;
    Vec parent_vel;
    Vec inherited;
    Mtx spread_mtx;
    Vec spread_axis;
    Mtx world_mtx;
    FxParticle *part;
    s32 i;
    FxPrim *prim;
    MdlInst **model_inst;
    f32 spread;
    f32 spread_angle;
    f32 spread_exp;
    f32 x;
    FxHeader *header;
    FxShape *shape;
    f32 line_t;
    f32 inst_time;
    f32 rand_x, rand_y, rand_z;
    u16 id;

    id = part_id;
    part = &fx_particles[id];
    if (emitter->draw.type == 2 && sfx_mdl_pool.pool->free_count < 2) {
        return 0;
    }

    part->accel.x = emitter->accel.v[0];
    part->accel.y = emitter->accel.v[1];
    part->accel.z = emitter->accel.v[2];
    part->accel.w = 0.0f;
    part->spin[0] = emitter->spin_axis.v[0];
    part->spin[1] = emitter->spin_axis.v[1];
    part->spin[2] = emitter->spin_axis.v[2];
    part->spin[3] = 0.0f;
    part->spin[3] = Fx_DegToRad(emitter->spin_speed.v);
    part->color.x = emitter->color.v[0];
    part->color.y = emitter->color.v[1];
    part->color.z = emitter->color.v[2];
    part->color.w = 0.0f;
    part->color.w = emitter->alpha.v;
    part->param_vec.x = emitter->param_vec.v[0];
    part->param_vec.y = emitter->param_vec.v[1];
    part->param_vec.z = emitter->param_vec.v[2];
    part->param_vec.w = 0.0f;
    part->params[0] = emitter->param_0.v;
    part->params[1] = emitter->param_1.v;
    part->params[2] = emitter->param_2.v;
    part->params[3] = emitter->param_3.v;
    part->scale.x = emitter->scale.v[0];
    part->scale.y = emitter->scale.v[1];
    part->scale.z = emitter->scale.v[2];
    part->scale.w = 0.0f;
    part->drag = emitter->drag.v;
    part->frame = emitter->frame.v;
    part->life = emitter->life.v;
    part->emitted[0] = 0;
    part->emitted[1] = 0;
    part->emitted[2] = 0;
    part->emitted[3] = 0;
    part->emitted[4] = 0;
    part->emitted[5] = 0;
    part->emitted[6] = 0;
    part->emitted[7] = 0;
    part->active = 1;
    part->b1 = 1;
    part->dead = 0;
    part->force_color = 0;
    part->endless = inst->emitters[node_idx]->life.v == 0.0f;
    part->local = emitter->local;
    part->die_with_parent = emitter->die_with_parent;
    part->at_origin = emitter->at_origin;
    part->time = 0.0f;
    part->node = node_idx;
    part->inst = inst;
    part->id = part_id;
    part->parent = parent ? parent->id : 0xFFFF;
    part->sound = -1;
    if (part->local) {
        sceVu0CopyVector((Vec *)part, (Vec *)sample);
        if (parent == 0) {
            if (part->at_origin) {
                sceVu0AddVector((Vec *)part, (Vec *)part, &vec_origin);
            } else {
                SPAWN_IN_SHAPE((&offset), rand_x)
            }
        }

        part->pos.w = 1.0f;
        sceVu0CopyMatrix(&part->m, &mtx_identity);
    } else {
        if (parent) {
            Fx_GetWorldMatrix(parent, &parent_mtx);
            sample->v[0].w = 1.0f;
            sceVu0ApplyMatrix((Vec *)part, &parent_mtx, (Vec *)sample);
            Fx_GetWorldMatrix(parent, &part->m);
        } else {
            sceVu0CopyVector((Vec *)part, (Vec *)sample);
            if (!part->at_origin) {
                SPAWN_IN_SHAPE((&offset2), x)
            }

            part->pos.w = 1.0f;
            sceVu0ApplyMatrix((Vec *)part, (Mtx *)inst, (Vec *)part);
            sceVu0CopyMatrix(&part->m, (Mtx *)inst);
        }

        sceVu0CopyVector(&part->m.m[3], &vec_origin);
    }

    part->life = sample->values[0];
    spread_exp = sample->values[1];
    spread_angle = sample->v[1].w;
    spread_axis.x = 1.5259022e-05f * (f32)(u32)(Rand_Next() & 0xFFFF) - 0.5f;
    spread_axis.y = 1.5259022e-05f * (f32)(u32)(Rand_Next() & 0xFFFF) - 0.5f;
    spread_axis.z = 1.5259022e-05f * (f32)(u32)(Rand_Next() & 0xFFFF) - 0.5f;
    spread_axis.w = 0.0f;
    sceVu0Normalize(&spread_axis, &spread_axis);
    sceVu0OuterProduct(&spread_axis, &spread_axis, &sample->v[1]);
    spread = 1.5259022e-05f * (f32)(u32)(Rand_Next() & 0xFFFF);
    if (1.0f != spread_exp && !(spread <= 0.01f)) {
        spread = powf(spread, spread_exp);
    }

    spread *= Fx_DegToRadB(spread_angle);
    Mtx_AxisAngle((f32 *)&spread_mtx, &spread_axis, spread);
    sceVu0ApplyMatrix(&part->vel, &spread_mtx, &sample->v[1]);
    part->vel.w = 0.0f;
    sceVu0ApplyMatrix(&part->vel, &part->m, &part->vel);
    if (parent && !part->local) {
        Fx_GetWorldVel(parent, &parent_vel);
        sceVu0ScaleVector(&inherited, &parent_vel, 0.01f * sample->values[2]);
        sceVu0AddVector(&part->vel, &inherited, &part->vel);
    }

    if (emitter->draw.type == 1) {
        part->angle = Fx_DegToRad(part->spin[2]);
        x = 0.0f;
        if (x < part->spin[1]) {
            x = Fx_DegToRad(part->spin[1]);
            part->angle = part->angle + x * (1.5259022e-05f * (f32)(u32)(Rand_Next() & 0xFFFF));
        }
    } else {
        part->angle = 0.0f;
    }

    if (emitter->proc) {
        FxTable_CallInit(emitter->proc, part);
    }

    if (part->local) {
        Fx_GetWorldMatrix(part, &world_mtx);
        sceVu0CopyVector(&part->prev_pos, &world_mtx.m[3]);
    } else {
        sceVu0CopyVector(&part->prev_pos, (Vec *)part);
    }

    if (emitter->draw.type == 2) {
        model_inst = Mdl_CreateInstance(&sfx_mdl_pool, node->model, -1, -1);
        fx_model_count++;
        for (i = 0; i < 2; i++) {
            prim = &fx_prims[id][i];
            prim->x = part->pos.x;
            prim->y = part->pos.y;
            prim->z = part->pos.z;
            prim->uv[2] = 0;
            prim->uv[1] = 0;
            prim->uv[0] = 0;
            prim->scale[0] = part->scale.x;
            prim->scale[1] = part->scale.y;
            prim->scale[2] = part->scale.z;
            prim->r = part->color.x;
            prim->g = part->color.y;
            prim->b = part->color.z;
            prim->a = part->color.w * inst->header->values[4].v;
            prim->b10 = 1;
            prim->c0 = 1;
            prim->inst = model_inst;
            prim->prim_lo &= ~0x20;
        }
    } else {
        for (i = 0; i < 2; i++) {
            prim = &fx_prims[id][i];
            *prim = node->prim;
            if (i != gs_dbuff_index) {
                prim->c1 = 1;
                prim->b11 = 0;
            } else {
                prim->c1 = 0;
                prim->b11 = 1;
                Fx_UpdateParticle(part, prim, 0.0f);
            }

            prim->c0 = 0;
        }
    }

    if (emitter->b2) {
        Attack_TriggerSfxEvent(part, 2);
    }

    return 1;
}

void Fx_EvalShapeCurves(FxShape *out, FxHeader *header, f32 t) {
    FxMod *mods;
    f32 *keys;
    u16 mask;

    mods = header->mods;
    mask = header->curveMask;
    keys = (f32 *)&mods[header->modCount];
    if (mask & 0x1) {
        Fx_EvalCurveVec(t, &out->v[0], &header->vecs[0], mods, keys, 0, 0.0f);
    }

    if (mask & 0x2) {
        Fx_EvalCurveVec(t, &out->v[1], &header->vecs[1], mods, keys, 0, 0.0f);
    }

    if (mask & 0x4) {
        Fx_EvalCurveVec(t, &out->v[2], &header->vecs[2], mods, keys, 0, 0.0f);
    }

    if (mask & 0x8) {
        Fx_EvalCurveVec(t, &out->v[3], &header->vecs[3], mods, keys, 0, 0.0f);
    }

    if (mask & 0x10) {
        Fx_EvalCurveVec(t, &out->v[4], &header->vecs[4], mods, keys, 0, 0.0f);
    }

    if (mask & 0x20) {
        Fx_EvalCurveVec(t, &out->v[5], &header->vecs[5], mods, keys, 0, 0.0f);
    }

    if (mask & 0x40) {
        Fx_EvalCurve(t, &out->radius0, &header->values[0], mods, keys, 0, 0.0f);
    }

    if (mask & 0x80) {
        Fx_EvalCurve(t, &out->radius1, &header->values[1], mods, keys, 0, 0.0f);
    }

    if (mask & 0x100) {
        Fx_EvalCurve(t, &out->exp0, &header->values[2], mods, keys, 0, 0.0f);
    }

    if (mask & 0x200) {
        Fx_EvalCurve(t, &out->exp1, &header->values[3], mods, keys, 0, 0.0f);
    }

    if (mask & 0x400) {
        Fx_EvalCurve(t, &out->x70, &header->values[4], mods, keys, 0, 0.0f);
    }
}

static inline u16 Fx_DueCount(s32 frame, s32 period, f32 rate, u8 loop, s32 emitted) {
    s32 count;
    f32 period_f;

    if (rate == 0.0f) {
        return 0;
    }

    if (!loop) {
        if (rate <= (f32)emitted) {
            return 0;
        }

        if (period < frame) {
            return 0;
        }
    }

    if (0.0f < rate && rate <= 1.0f && emitted == 0) {
        return 1;
    }

    period_f = period;
    if (rate < period_f) {
        s32 interval = (s32)(period_f / rate);

        emitted -= rate * (f32)(frame / period);
        count = (s32)((u32)interval * (u32)emitted) <= frame % period;
    } else if (frame % period < (s32)rate % period) {
        count = (s32)(1.0f + rate / period_f);
    } else {
        count = (s32)(rate / period_f);
    }

    return count;
}

void Fx_EmitNodes(FxInstance *inst, s32 node_idx, f32 dt) {
    FxNode *node;
    FxEmitter *emitter;
    FxSample *sample;
    FxSample eval;
    s32 count;
    s32 left;

    node = &inst->nodes[node_idx];
    emitter = inst->emitters[node_idx];
    if (emitter->curveMask != 0) {
        eval = node->sample;
        sample = &eval;
        Fx_EvalEmitterCurves(&eval, emitter, inst->time);
    } else {
        sample = &node->sample;
    }

    count = Fx_DueCount((s32)(30.0f * inst->time), emitter->period, sample->rate * inst->rate_scale,
            emitter->x7 & 1, (s32)node->emitted);
    node->emitted += (f32)count;
    left = Fx_SpawnBurst(NULL, count, inst, emitter, sample, node, node_idx);
    if (left) {
        node->emitted -= (f32)left;
    }

    if (inst->nodes[node_idx].next != 0) {
        Fx_EmitNodes(inst, inst->nodes[node_idx].next, dt);
    }
}

void Fx_EmitChildNodes(FxParticle *part, s32 node_idx, s32 depth, f32 dt) {
    FxInstance *inst;
    FxNode *node;
    FxEmitter *emitter;
    FxSample *sample;
    FxSample eval;
    s32 count;
    s32 left;

    inst = part->inst;
    node = &inst->nodes[node_idx];
    emitter = inst->emitters[node_idx];
    if (emitter->curveMask != 0) {
        eval = node->sample;
        sample = &eval;
        Fx_EvalEmitterCurves(&eval, emitter, part->time);
    } else {
        sample = &node->sample;
    }

    count = Fx_DueCount((s32)(30.0f * part->time), emitter->period, sample->rate * inst->rate_scale,
            emitter->x7 & 1, part->emitted[depth]);
    part->emitted[depth] += count;
    left = Fx_SpawnBurst(part, count, inst, emitter, sample, node, node_idx);
    if (left) {
        part->emitted[depth] -= left;
    }

    if (inst->nodes[node_idx].next != 0) {
        Fx_EmitChildNodes(part, inst->nodes[node_idx].next, depth + 1, dt);
    }
}
