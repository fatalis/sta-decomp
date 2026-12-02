#include "game/fx.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/math.h"
#include "game/player.h"
#include "game/effect.h"

static inline FxEmitter *Fx_GetEmitterInline(FxInstance **inst, u16 *node) {
    return (*inst)->emitters[*node];
}

static inline u32 Fx_ColorByte(f32 x, s32 shift) {
    x = 255.0f * x / 255.0f;
    return (u32)x << shift;
}

static inline void Fx_SetCellUv(FxPrim *prim, FxParticle *part, FxEmitter *emitter, u8 mode) {
    u16 cols;
    u16 rows;
    u16 col;
    u16 row;
    s32 cell;
    u16 cell_w;
    u16 cell_h;
    u16 cell_count;

    cell_w = emitter->draw.cells.w;
    cell_h = emitter->draw.cells.h;
    cell_count = emitter->draw.cells.count;
    cols = (u16)(1 << emitter->draw.tex_w_log2) / cell_w;
    rows = (u16)(1 << emitter->draw.tex_h_log2) / cell_h;
    cell = part->frame;
    if (cell_count) {
        cell %= cell_count * 2;
    }
    if (mode == 2 && cell_count <= cell) {
        cell = cell_count * 2 - cell - 1;
    }
    col = cell % cols;
    row = (cell / cols) % rows;
    prim->uv[0] = 0.5f + col * cell_w;
    prim->uv[1] = 0.5f + row * cell_h;
    prim->uv[2] = (col + 1) * cell_w - 0.5f;
    prim->uv[3] = (row + 1) * cell_h - 0.5f;
}

s32 Fx_UpdateParticle(FxParticle *part, FxPrim *prim, f32 dt) {
    Vec prev;
    Mtx world_mtx;
    Vec world_vel;
    Vec accel_world;
    Mtx yaw_mtx;
    Vec accel_step;
    Vec drag_step;
    Vec move_step;
    Vec moved;
    Vec world_pos;
    Mtx world_mtx2;
    Mtx world_mtx3;
    FxProcFlags proc_flags;
    FxProcFlags flags;
    FxInstance *inst;
    u16 curves;
    FxMod *mods;
    s8 *keys;
    s32 loop;
    FxEmitter *emitter;
    FxParticle *parent;
    f32 age;
    f32 period;
    s32 hit;
    s32 proc_moves;
    u16 cols;
    u16 rows;
    u16 col;
    u16 row;
    s32 n;
    f32 ang;
    f32 scale;
    s32 child;
    s32 rgba;
    u32 byte;
    u8 anim;
    s32 tex_anim;
    u16 tw;
    u16 th;
    u16 nf;

    emitter = part->inst->emitters[part->node];
    inst = *(FxInstance *volatile *)&part->inst;
    flags = FxTable_GetFlags(emitter->proc);
    proc_flags = flags;
    if (part->dead) {
        return 1;
    }
    if (part->endless) {
        if (u2f(emitter->period) * 0.033333335f < part->time) {
            part->time = 0.0f;
            part->emitted[0] = 0;
            part->emitted[1] = 0;
            part->emitted[2] = 0;
            part->emitted[3] = 0;
            part->emitted[4] = 0;
            part->emitted[5] = 0;
            part->emitted[6] = 0;
            part->emitted[7] = 0;
        }
        if (part->inst->stop == 1) {
            return 1;
        }
    } else {
        part->life -= dt;
        if (part->life < 0.0f) {
            return 1;
        }
    }
    parent = (part->parent == 0xFFFF) ? NULL : &fx_particles[part->parent];
    if (parent != NULL && parent->dead) {
        if (part->local) {
            Fx_GetWorldMatrix(part, &world_mtx);
            Fx_GetWorldVel(part, &world_vel);
            sceVu0CopyVector(&part->pos, &world_mtx.m[3]);
            sceVu0CopyVector(&part->vel, &world_vel);
            sceVu0CopyMatrix(&part->m, &world_mtx);
            sceVu0CopyVector(&part->m.m[3], &vec_origin);
            part->local = 0;
        }
        if (part->die_with_parent) {
            return 1;
        }
        part->parent = 0xFFFF;
    }
    mods = emitter->mods;
    keys = (s8 *)&mods[emitter->mod_count];
    keys = emitter->b1 ? keys + 0x40 : keys;
    keys = emitter->b2 ? keys + 0xA0 : keys;
    age = part->time;
    loop = !(0.0f < emitter->life.v);
    period = u2f(emitter->period);
    curves = emitter->particle_curves;
    if (curves & 0x1) {
        Fx_EvalCurveVec(age, &part->scale, &emitter->scale, mods, (f32 *)keys, loop, period);
    }
    if (curves & 0x2) {
        Fx_EvalCurveVec(
                age, (Vec *)part->spin, &emitter->spin_axis, mods, (f32 *)keys, loop, period);
    }
    if (curves & 0x8) {
        Fx_EvalCurveVec(age, &part->color, &emitter->color, mods, (f32 *)keys, loop, period);
    }
    if (curves & 0x80) {
        Fx_EvalCurveVec(age, &part->accel, &emitter->accel, mods, (f32 *)keys, loop, period);
    }
    if (curves & 0x100) {
        Fx_EvalCurveVec(
                age, &part->param_vec, &emitter->param_vec, mods, (f32 *)keys, loop, period);
    }
    if (curves & 0x10) {
        Fx_EvalCurve(age, &part->color.w, &emitter->alpha, mods, (f32 *)keys, loop, period);
    }
    if (curves & 0x20) {
        Fx_EvalCurve(age, &part->drag, &emitter->drag, mods, (f32 *)keys, loop, period);
    }
    if (curves & 0x40) {
        Fx_EvalCurve(age, &part->frame, &emitter->frame, mods, (f32 *)keys, loop, period);
    }
    if (curves & 0x200) {
        Fx_EvalCurve(age, &part->params[0], &emitter->param_0, mods, (f32 *)keys, loop, period);
    }
    if (curves & 0x400) {
        Fx_EvalCurve(age, &part->params[1], &emitter->param_1, mods, (f32 *)keys, loop, period);
    }
    if (curves & 0x800) {
        Fx_EvalCurve(age, &part->params[2], &emitter->param_2, mods, (f32 *)keys, loop, period);
    }
    if (curves & 0x1000) {
        Fx_EvalCurve(age, &part->params[3], &emitter->param_3, mods, (f32 *)keys, loop, period);
    }
    if (curves & 0x4) {
        Fx_EvalCurve(age, &part->spin[3], &emitter->spin_speed, mods, (f32 *)keys, loop, period);
        part->spin[3] = DegToRad(part->spin[3]);
    }
    FxTable_CallUpdate(emitter->proc, part, dt);
    if (!inst->in_range) {
        return 0;
    }
    if (!proc_flags.sizes && emitter->draw.type != 2) {
        scale = inst->scale;
        prim->size[0] = part->scale.x * scale;
        prim->size[1] = part->scale.y * scale;
    }
    proc_moves = proc_flags.moves;
    if (!proc_moves && part->spin[3] != 0.0f) {
        part->angle += part->spin[3] * dt;
        part->angle = Angle_Wrap2Pi(part->angle);
    }
    if (!proc_moves) {
        sceVu0CopyVector(&prev, &part->pos);
        if (part->accel.x || part->accel.y || part->accel.z) {
            if (0.999f < part->m.m[2].y || part->m.m[2].y < -0.999f) {
                sceVu0CopyVector(&accel_world, (Vec *)&part->accel.x);
            } else {
                sceVu0ApplyMatrix(&yaw_mtx.m[2], &part->m, &axis_z);
                sceVu0OuterProduct(&yaw_mtx.m[0], &axis_y, &yaw_mtx.m[2]);
                sceVu0CopyVector(&yaw_mtx.m[1], &axis_y);
                sceVu0CopyVector(&yaw_mtx.m[3], &vec_origin);
                sceVu0ApplyMatrix(&accel_world, &yaw_mtx, (Vec *)&part->accel.x);
            }
            sceVu0ScaleVector(&accel_step, &accel_world, dt);
            sceVu0AddVector(&part->vel, &accel_step, &part->vel);
        }
        sceVu0ScaleVector(&drag_step, &part->vel, -0.01f * part->drag);
        sceVu0AddVector(&part->vel, &drag_step, &part->vel);
        sceVu0ScaleVector(&move_step, &part->vel, dt);
        sceVu0AddVector(&part->pos, &move_step, &part->pos);
    }
    if (!proc_flags.faces && emitter->face_motion) {
        sceVu0SubVector(&moved, &part->pos, &prev);
        if (sqrtf(sceVu0InnerProduct(&moved, &moved)) != 0.0f) {
            Mtx_LookDir(&part->m, moved.x, moved.y, moved.z);
        }
    }
    if (part->local) {
        Fx_GetWorldMatrix(part, &world_mtx2);
        sceVu0CopyVector(&world_pos, &world_mtx2.m[3]);
    } else {
        sceVu0CopyVector(&world_pos, &part->pos);
    }
    prim->x = world_pos.x;
    prim->y = world_pos.y;
    prim->z = world_pos.z;
    if (emitter->draw.type != 2) {
        ang = TWO_PI - part->angle;
        if ((s32)(0.31830987f * ang) % 2) {
            prim->angle = -CosTable_Lookup(ang);
            prim->b12 = 0;
        } else {
            prim->angle = CosTable_Lookup(ang);
            prim->b12 = 1;
        }
    }
    tex_anim = emitter->draw.tex_anim;
    if (tex_anim) {
        anim = tex_anim;
        Fx_SetCellUv(prim, part, emitter, anim);
    }
    if (!(inst->alpha == 1.0f) || part->force_color || (emitter->particle_curves & 0x18)) {
        rgba = Fx_ColorByte(inst->alpha * (part->color.w * inst->header->values[4].v), 24);
        rgba |= Fx_ColorByte(part->color.z, 16);
        byte = Fx_ColorByte(part->color.y, 8);
        rgba = byte | rgba;
        byte = Fx_ColorByte(part->color.x, 0);
        prim->rgba = byte | rgba;
    }
    if (inst->enabled) {
        child = inst->nodes[part->node].child;
        if (child) {
            Fx_EmitChildNodes(part, child, 0, dt);
        }
    }
    hit = emitter->b1 ? Attack_TraceProjectile(part, dt) : 0;
    if (part->local) {
        Fx_GetWorldMatrix(part, &world_mtx3);
        sceVu0CopyVector(&part->prev_pos, &world_mtx3.m[3]);
    } else {
        sceVu0CopyVector(&part->prev_pos, &part->pos);
    }
    part->time += dt;
    return hit;
}
