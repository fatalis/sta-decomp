#include "game/effect.h"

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
