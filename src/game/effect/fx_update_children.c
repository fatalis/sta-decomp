#include "common.h"

typedef struct {
    Vec vectors[2];
    f32 rate;
    f32 values[3];
} __attribute__((aligned(16))) FxTrackSample;

typedef struct {
    u16 period;
    u8 pad02[5];
    u8 flags;
    u8 pad08[0x20];
    u16 curveMask;
} FxChildTrack;

typedef struct {
    u8 pad00[4];
    f32 emitted;
    u8 pad08[5];
    s8 nextChild;
    u8 pad0E[0x42];
    FxTrackSample sample;
} FxChildChannel;

typedef struct {
    u8 pad00[0x174];
    f32 time;
    u8 pad178[0xC];
    f32 rateScale;
    u8 pad188[0x88];
    FxChildTrack *tracks[24];
    FxChildChannel channels[24];
} FxChildManager;

typedef struct {
    u8 pad00[0x8C];
    f32 time;
    FxChildManager *manager;
    u8 pad94[2];
    u8 emitted[8];
} FxChildOwner;

void Fx_EvalTrackB_1_00162CE0(FxTrackSample *, FxChildTrack *, f32);
s32 Fx_SpawnBurst_1_00162F30(FxChildOwner *, s32, FxChildManager *, FxChildTrack *, FxTrackSample *, FxChildChannel *, s32);

static inline u16 childSpawnCount(s32 frame, s32 period, f32 rate, u8 loop, s32 emitted) {
    s32 count;
    f32 periodFrames;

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

    periodFrames = period;
    if (rate < periodFrames) {
        s32 interval = (s32)(periodFrames / rate);

        /* Schedule the next child relative to the start of this period. */
        emitted -= rate * (f32)(frame / period);
        count = (s32)((u32)interval * (u32)emitted) <= frame % period;
    } else if (frame % period < (s32)rate % period) {
        count = (s32)(1.0f + rate / periodFrames);
    } else {
        count = (s32)(rate / periodFrames);
    }
    return count;
}

void Fx_UpdateChildren_1_00162700(FxChildManager *manager, s32 index, f32 dt) {
    FxChildChannel *channel;
    FxChildTrack *track;
    FxTrackSample *sample;
    FxTrackSample evaluated;
    s32 count;
    s32 remaining;

    channel = &manager->channels[index];
    track = manager->tracks[index];
    if (track->curveMask != 0) {
        evaluated = channel->sample;
        sample = &evaluated;
        Fx_EvalTrackB_1_00162CE0(&evaluated, track, manager->time);
    } else {
        sample = &channel->sample;
    }
    count = childSpawnCount((s32)(30.0f * manager->time), track->period,
                            sample->rate * manager->rateScale, track->flags & 1, (s32)channel->emitted);
    channel->emitted += (f32)count;
    remaining = Fx_SpawnBurst_1_00162F30(NULL, count, manager, track, sample, channel, index);
    if (remaining) {
        channel->emitted -= (f32)remaining;
    }
    if (manager->channels[index].nextChild != 0) {
        Fx_UpdateChildren_1_00162700(manager, manager->channels[index].nextChild, dt);
    }
}

void Fx_UpdateChildrenEx_1_001629E0(FxChildOwner *owner, s32 index, s32 depth, f32 dt) {
    FxChildManager *manager;
    FxChildChannel *channel;
    FxChildTrack *track;
    FxTrackSample *sample;
    FxTrackSample evaluated;
    s32 count;
    s32 remaining;

    manager = owner->manager;
    channel = &manager->channels[index];
    track = manager->tracks[index];
    if (track->curveMask != 0) {
        evaluated = channel->sample;
        sample = &evaluated;
        Fx_EvalTrackB_1_00162CE0(&evaluated, track, owner->time);
    } else {
        sample = &channel->sample;
    }
    count = childSpawnCount((s32)(30.0f * owner->time), track->period,
                            sample->rate * manager->rateScale, track->flags & 1, owner->emitted[depth]);
    owner->emitted[depth] += count;
    remaining = Fx_SpawnBurst_1_00162F30(owner, count, manager, track, sample, channel, index);
    if (remaining) {
        owner->emitted[depth] -= remaining;
    }
    if (manager->channels[index].nextChild != 0) {
        Fx_UpdateChildrenEx_1_001629E0(owner, manager->channels[index].nextChild, depth + 1, dt);
    }
}
