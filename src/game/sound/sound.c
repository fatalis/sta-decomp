#include "common.h"
#include "game/math.h"
#include "game/map.h"
#include "game/player.h"
#include "m2c.h"
#include "actor.h"
#include "game/data.h"
#include "game/sound.h"
#include "game/ui.h"
#include "game/sound_types.h"
#include "sdk/libvu0.h"
#include "obj3d.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"
#include "sdk/libsdr.h"
#include "game/core.h"

/* .bss, from the top down (CodeWarrior writes it in reverse) */
u8 snd_upload_buf_0022F090[0x40000];
SndBankUpload snd_upload_0022F080;
SndBankLoad snd_bank_load_0022F040[4];
SeVoiceParam snd_voice_params_0022EC50[63];
SndLoadCtl snd_load_0022EC40;
SndState snd_state_0022EBC0;
SndCh snd_ch_0022CBC0[64];
SndSeDef sound_bank_load_bss_00222BC0[0x2800];
u8 sound_sbss_00201ED4[4];
SndCh *snd_request_00201ED0;
s32 sound_sbss_00201ECC;
s32 sound_sbss_00201EC8;
f32 D_00201EC4;
f32 sound_bank_load_sbss_00201EC0;
u8 **sound_start_sbss_00201EBC;

void Snd_LoadBankWrap(MapObjArea *a) {
    Snd_LoadBank(a);
}

s32 Snd_CountActiveVoices(void) {
    s32 i;
    s32 n = 0;

    for (i = 0; i < 64; i++) {
        if (Se_IsVoiceActive(i) == 1) {
            n++;
        }
    }
    return n;
}

void SndCh_StopAllUnlooped(void) {
    s32 i;

    for (i = 0; i < 63; i++) {
        if (snd_ch_0022CBC0[i].active && !snd_ch_0022CBC0[i].looped) {
            snd_ch_0022CBC0[i].state = 1;
        }
    }
}

void SndCh_ResumePaused(void) {
    s32 i;

    for (i = 0; i < 63; i++) {
        if (snd_ch_0022CBC0[i].active && snd_ch_0022CBC0[i].looped &&
                snd_ch_0022CBC0[i].state == 2) {
            snd_ch_0022CBC0[i].restart = 1;
            snd_ch_0022CBC0[i].state = 3;
            snd_ch_0022CBC0[i].fade = 0;
        }
    }
}

void SndCh_PauseAll(void) {
    s32 i;

    for (i = 0; i < 63; i++) {
        if (snd_ch_0022CBC0[i].active && snd_ch_0022CBC0[i].looped &&
                snd_ch_0022CBC0[i].state != 1) {
            snd_ch_0022CBC0[i].saved_state = snd_ch_0022CBC0[i].state;
            snd_ch_0022CBC0[i].state = 2;
        }
    }
}

void Snd_StopAll(void) {
    s32 i;

    Snd_RequestStopAll();
    SndEmit_StopAllB();
    for (i = 0; i < 63; i++) {
        if (snd_ch_0022CBC0[i].active) {
            snd_ch_0022CBC0[i].state = 1;
        }
    }
}

void Snd_Shutdown(void) {
    s32 var_16;

    if (snd_state_0022EBC0.bgm_playing != 0) {
        snd_state_0022EBC0.bgm_playing = 0;
        do {
        } while (Bgm_Stop() == 0);
    }
    SndEmit_KillAll();
    var_16 = 0;
    do {
        Se_StopGroup(var_16);
        var_16 += 1;
    } while (var_16 < 4);
}

s32 Snd_GetStreamFlag(u32 i) {
    if (i >= 4) {
        return 0;
    }
    return sound_sbss_00201ED4[i];
}

void Snd_SetMuteFlag(void) {
    snd_state_0022EBC0.unk_57 = 1;
}

void SndCh_OffsetPositions(f32 *a) {
    s32 n = 0x3F;
    SndCh *s = snd_ch_0022CBC0;

    while (n--) {
        if (s->active && !s->pos_base && !s->attach_pos) {
            sceVu0AddVector(&s->pos, &s->pos, a);
        }
        s++;
    }
}

s32 Snd_UpdateStreams(void) {
    s32 ret;

    ret = 0;
    if (sound_sbss_002022B8 == 0) {
        if (snd_state_0022EBC0.unk_58 > 0) {
            s32 a = sound_bank_load_bss_00222B54[0];
            s32 c = snd_bank_load_0022F040[1].offset;

            if (c != 0) {
                SndBank_UploadIndexed(a + c + 0x10, 1);
            } else {
                goto skip;
            }
            sound_sbss_00201ED4[1] = 0;
        }
skip:
        snd_state_0022EBC0.unk_58 = 0;
        return 0;
    }
    if (sound_sbss_002022B8 / 10 != snd_state_0022EBC0.unk_58) {
        Snd_RequestStopAll();
        if (snd_state_0022EBC0.unk_58 > 0) {
            SndBank_UploadIndexed(
                    sound_bank_load_bss_00222B54[0] + snd_bank_load_0022F040[1].offset + 0x10, 1);
            sound_sbss_00201ED4[1] = 0;
        }
        snd_state_0022EBC0.unk_57 = 0;
        snd_state_0022EBC0.unk_58 = sound_sbss_002022B8 / 10;
        if (snd_load_0022EC40.flags[1].b & 1) {
            Snd_StopStream(1);
        }
        if (snd_load_0022EC40.flags[2].b & 1) {
            Snd_StopStream(2);
        }
        MapSe_Request(sound_sbss_002022B8, 0);
        if (player_sbss_002022BC != NULL) {
            Snd_LoadBank(*player_sbss_002022BC);
        }
        ret = 1;
    }
    if (sound_sbss_002022B8 != snd_state_0022EBC0.unk_5C) {
        if (snd_state_0022EBC0.unk_5C > 0) {
            if (ret != 0) {
                SndEmit_KillAll();
            } else {
                SndEmit_StopAllB();
            }
            SndEmit_SpawnFromMap(*player_sbss_002022BC);
        }
        snd_state_0022EBC0.unk_5C = sound_sbss_002022B8;
        ret = (ret > 0) ? ret : 2;
    }
    return ret;
}

void Snd_SetFlagEC15(void) {
    snd_state_0022EBC0.unk_55 = 1;
}

void Snd_SetAllPortVolume(s32 v) {
    s32 i;

    snd_state_0022EBC0.unk_55 = 0;
    for (i = 0; i < 4; i++) {
        Se_SetPortParam(i, v);
    }
}

void Snd_SetSeVolume(s32 arg0) {
    snd_state_0022EBC0.se_volume = arg0 & 0x7F;
}

void Snd_SetBgmVolume(s32 arg0) {
    u16 temp_16;

    snd_state_0022EBC0.bgm_volume = arg0 & 0x7F;
    temp_16 = (snd_state_0022EBC0.bgm_volume * 0x81) & 0xFFFF;
    Strm_SetVolume(temp_16);
    if (snd_state_0022EBC0.bgm_playing != 0) {
        Bgm_SetVolume(temp_16, temp_16);
    }
}

void Snd_SetStreamId(s32 arg0) {
    snd_state_0022EBC0.unk_50 = arg0;
}

void Snd_SetBank2Offset(s32 arg0, s32 unused1) {
    snd_bank_load_0022F040[2].offset = arg0;
}

void Snd_SetBank1Offset(s32 arg0, s32 unused1) {
    snd_bank_load_0022F040[1].offset = arg0;
}

#define SCAN()                                                  \
    {                                                           \
        s32 j;                                                  \
        for (j = 0; j < 4; j++) {                               \
            if (!(snd_load_0022EC40.flags[j].f.b0 != 0) == 0) { \
                snd_load_0022EC40.pending = 1;                  \
                break;                                          \
            }                                                   \
        }                                                       \
    }
#define FAIL(F)                        \
    {                                  \
        snd_load_0022EC40.pending = 0; \
        F.f.b0 = 0;                    \
        F.f.b2 = 0;                    \
        SCAN();                        \
        return -1;                     \
    }
#define DONE(F)                    \
    snd_load_0022EC40.loading = 0; \
    snd_load_0022EC40.pending = 0; \
    F.f.b1 = 0;                    \
    F.f.b0 = 0;                    \
    F.f.b2 = 0;                    \
    SCAN();
#define CHAIN(b) (*(s32 *)*(s8 **)(*(s8 **)*(s8 **)*(s8 **)(b) + 0x10))

static inline s32 init(void) {
    if (Se_PollTransferB()) {
        return 0;
    }
    if (Se_WaitDma()) {
        return 0;
    }
    if (Se_PollTransfer()) {
        return 0;
    }
    snd_upload_0022F080.state = 0;
    return 1;
}

static inline s8 *pick(void) {
    ActorCtl *p = &player_sbss_002022E4->body->ctl;

    return (p->status->flags.b & 1) == 0 ? ((s8 *)p->unk_3C0) : ((s8 *)p->unk_3C4);
}

s32 Snd_UpdateBgm(void) {
    s32 i;
    s32 r;
    s8 *pk;
    s8 *q;
    s8 *d;
    s32 v;

    if (snd_load_0022EC40.pending == 0) {
        return 1;
    }
    if (snd_load_0022EC40.reset_pending != 0) {
        if (init()) {
            snd_load_0022EC40.reset_pending = 0;
            snd_load_0022EC40.loading = 0;
        } else {
            return 0;
        }
    }
    if (snd_load_0022EC40.loading == 0 && (snd_load_0022EC40.flags[3].b & 1)) {
        if (!snd_load_0022EC40.flags[3].f.b2) {
            SndCh_StopGroup(3);
            snd_load_0022EC40.flags[3].f.b2 = 1;
            return 0;
        }
        pk = pick();
        if (pk == NULL || **(s32 **)(pk + 0x84) == 0) {
            snd_load_0022EC40.flags[3].f.b0 = 0;
            return -1;
        }
        if (snd_bank_load_0022F040[3].offset == 0) {
            FAIL(snd_load_0022EC40.flags[3]);
        }
        if (SndBank_RegisterSet(CHAIN(*(s8 **)(pk + 0x84)) + snd_bank_load_0022F040[3].offset, 3) ==
                -1) {
            FAIL(snd_load_0022EC40.flags[3]);
        }
        snd_load_0022EC40.loading = 1;
        snd_load_0022EC40.flags[3].f.b1 = 1;
        return 0;
    }
    if (snd_load_0022EC40.loading != 0 && snd_load_0022EC40.flags[3].f.b1) {
        pk = pick();
        q = (s8 *)(CHAIN(*(s8 **)(pk + 0x84)) + snd_bank_load_0022F040[3].offset + 0x10);
        if (q == NULL) {
            FAIL(snd_load_0022EC40.flags[3]);
        }
        d = q + *(s32 *)q;
        if (d == NULL) {
            FAIL(snd_load_0022EC40.flags[3]);
        }
        r = SndBank_LoadStep((StamBlock *)d, 3);
        if (r == 1) {
            DONE(snd_load_0022EC40.flags[3]);
            sound_sbss_00201ED4[3] = 1;
            v = Option_GetBgmVolume() * 2;
            if (v > 0x7F) {
                v = 0x7F;
            }
            Se_SetPortParam(snd_state_0022EBC0.port[3], v);
        } else {
            return -(r == -1);
        }
    }
    if (snd_load_0022EC40.loading == 0 && (snd_load_0022EC40.flags[1].b & 1)) {
        if (!MapSe_GetState()) {
            return -1;
        }
        if (!snd_load_0022EC40.flags[1].f.b2) {
            SndCh_StopGroup(1);
            snd_load_0022EC40.flags[1].f.b2 = 1;
            return 0;
        }
        if (SndBank_RegisterSet(
                    sound_bank_load_bss_00222B54[0] + snd_bank_load_0022F040[1].offset, 1) == -1) {
            FAIL(snd_load_0022EC40.flags[1]);
        }
        snd_load_0022EC40.loading = 1;
        snd_load_0022EC40.flags[1].f.b1 = 1;
        return 0;
    }
    if (snd_load_0022EC40.loading != 0 && snd_load_0022EC40.flags[1].f.b1) {
        if (!MapSe_GetState()) {
            return -1;
        }
        q = (s8 *)(sound_bank_load_bss_00222B54[0] + snd_bank_load_0022F040[1].offset + 0x10);
        if (q == NULL) {
            FAIL(snd_load_0022EC40.flags[1]);
        }
        d = q + *(s32 *)q;
        if (d == NULL) {
            FAIL(snd_load_0022EC40.flags[1]);
        }
        r = SndBank_LoadStep((StamBlock *)d, 1);
        if (r == 1) {
            DONE(snd_load_0022EC40.flags[1]);
            sound_sbss_00201ED4[1] = 1;
            v = Option_GetBgmVolume() * 2;
            if (v > 0x7F) {
                v = 0x7F;
            }
            Se_SetPortParam(snd_state_0022EBC0.port[1], v);
        } else {
            return -(r == -1);
        }
    }
    if (snd_load_0022EC40.loading == 0 && (snd_load_0022EC40.flags[2].b & 1)) {
        if (!MapSe_GetState()) {
            return -1;
        }
        if (snd_state_0022EBC0.bgm_playing != 0) {
            return 0;
        }
        if (!Bgm_Stop()) {
            return 0;
        }
        if (Bgm_DrvGetStatus()) {
            return 0;
        }
        snd_state_0022EBC0.bgm_playing = 0;
        if (SndBank_RegisterSet(
                    sound_bank_load_bss_00222B54[0] + snd_bank_load_0022F040[2].offset, 2) == -1) {
            FAIL(snd_load_0022EC40.flags[2]);
        }
        snd_load_0022EC40.loading = 1;
        snd_load_0022EC40.flags[2].f.b1 = 1;
        return 0;
    }
    if (snd_load_0022EC40.loading != 0 && snd_load_0022EC40.flags[2].f.b1) {
        if (!MapSe_GetState()) {
            return -1;
        }
        q = (s8 *)(sound_bank_load_bss_00222B54[0] + snd_bank_load_0022F040[2].offset + 0x10);
        if (q == NULL) {
            FAIL(snd_load_0022EC40.flags[2]);
        }
        d = q + *(s32 *)q;
        if (d == NULL) {
            FAIL(snd_load_0022EC40.flags[2]);
        }
        r = SndBank_TransferStep((s32)d, 2);
        if (r == 1) {
            DONE(snd_load_0022EC40.flags[2]);
            sound_sbss_00201ED4[2] = 1;
            Snd_SetMasterVolume(snd_state_0022EBC0.bgm_volume);
        } else if (r == -1) {
            FAIL(snd_load_0022EC40.flags[2]);
        } else {
            return 0;
        }
    }
    return 1;
}

typedef struct {
    u8 pad0[0x10];
    u8 **x10;
} Src;

void Snd_Update(void) {
    s32 i;
    SndCh *s;
    SeVoiceParam *o;
    u16 v;
    s32 w;
    s32 j;

    Se_ReadStatus();
    Se_UpdateStatus();
    if (snd_state_0022EBC0.bgm_playing) {
        if (snd_state_0022EBC0.bgm_fading == 1) {
            if (!Bgm_Poll()) {
                snd_state_0022EBC0.bgm_playing = 0;
            } else {
                snd_state_0022EBC0.bgm_fade_volume -= 4;
                if (snd_state_0022EBC0.bgm_fade_volume < 0) {
                    snd_state_0022EBC0.bgm_fade_volume = 0;
                }
                v = (snd_state_0022EBC0.bgm_fade_volume * 0x81) & 0xFFFF;
                Bgm_SetVolume(v, v);
                if (snd_state_0022EBC0.bgm_fade_volume <= 0) {
                    Bgm_Update();
                }
            }
        } else if (!Bgm_Poll()) {
            snd_state_0022EBC0.bgm_playing = 0;
        }
    }
    Bgm_UpdateWrap();
    s = snd_ch_0022CBC0;
    i = 0;
    o = snd_voice_params_0022EC50;
    for (; i < 0x3F; i++) {
        if (s->active == 1 && s->looped == 0 && Se_IsVoiceActive(s->voice) != 1) {
            s->active = 0;
        }
        if (s->active) {
            if (s->looped && s->restart && Se_IsVoiceActive(s->voice) == 0) {
                Se_SetVoiceParams(s->voice, snd_state_0022EBC0.port[s->group], s->unk_04, s->unk_06,
                        s->looped);
                s->restart = 0;
            }
            switch (s->state) {
            case 0:
                break;
            case 1:
                s->volume -= 4;
                if (s->volume < 4) {
                    Se_StopVoice(s->voice);
                    s->volume = 0;
                    s->active = 0;
                }
                break;
            case 2:
                s->volume -= 4;
                if (s->volume < 4) {
                    Se_StopVoice(s->voice);
                    s->volume = 0;
                }
                break;
            case 3:
                SndCh_Update3D(s);
                s->fade += 4;
                if (!(s->fade < 0x7B)) {
                    s->fade = 0x7F;
                    s->state = s->saved_state;
                }
                s->volume = s->volume * s->fade / 127;
                break;
            case 4:
                SndCh_Update3D(s);
                break;
            }
            o->volume = s->volume * snd_state_0022EBC0.se_volume / 127;
            if (!snd_state_0022EBC0.output_mode) {
                o->pan = -0x100;
            } else {
                o->pan = s->pan;
            }
            o->pitch = s->pitch;
        }
        s++;
        o++;
    }
    Se_SendVoiceParams(0x3F, snd_voice_params_0022EC50);
    Snd_UpdateStreams();
    if (snd_state_0022EBC0.unk_55 && !Se_GetFlag()) {
        snd_state_0022EBC0.unk_55 = 0;
        w = snd_state_0022EBC0.se_volume;
        for (j = 0; j < 4; j++) {
            Se_SetPortParam(j, w);
        }
        snd_state_0022EBC0.se_volume = 0x7F;
    }
    if (snd_state_0022EBC0.sfx_pending && !Se_GetFlag() && !snd_state_0022EBC0.bgm_playing &&
            Se_SetPortVolume(snd_state_0022EBC0.sfx)) {
        snd_state_0022EBC0.sfx_pending = 0;
    }
    if (!snd_state_0022EBC0.unk_55) {
        SndEmit_Update();
    }
    Se_FlushQueue();
}

void Snd_SetOutputMode(s32 arg0) {
    snd_state_0022EBC0.output_mode = (s8)(arg0 % 3);
}

void Snd_StopStream3(void) {
    Snd_StopStream(3);
}

s32 Snd_BindMapSe(void) {
    ActorCtl *s = &player_sbss_002022E4->body->ctl;
    Obj3D *o;
    Src ****p;
    u8 *base;
    StamChunk *c;
    s32 cnt;
    s32 i;
    s32 j;
    StamChunk *d;
    StamBlock *h;

    o = s->status->flags.f.b0 == 0 ? s->unk_3C0 : s->unk_3C4;
    if (o == NULL || (p = (Src ****)o->mdl) == NULL || *p == NULL || **p == NULL || ***p == NULL ||
            (***p)->x10 == NULL || (base = *(***p)->x10) == NULL) {
        return -1;
    }
    switch (*(s32 *)base) {
    case 0x4D415453:
        c = (StamChunk *)(base + ((StamChunk *)base)->child_offset);
        cnt = ((StamChunk *)base)->child_count;
        for (i = 0; i < cnt; i++) {
            if (c->tag == ("STSE"[0] | ("STSE"[1] << 8) | ("STSE"[2] << 16) | ("STSE"[3] << 24))) {
                d = (StamChunk *)((u8 *)c + c->child_offset);
                for (j = 0; j < c->child_count; j++) {
                    switch (d->tag) {
                    case 0x61444E53:
                        h = (StamBlock *)d;
                        if (*(s32 *)(Stam_GetData(h) + 4) != 0) {
                            snd_bank_load_0022F040[3].offset = (u8 *)d - base;
                        } else {
                            snd_bank_load_0022F040[3].offset = 0;
                        }
                        break;
                    }
                    d = (StamChunk *)((u8 *)d + d->size);
                }
                break;
            }
            c = (StamChunk *)((u8 *)c + c->size);
        }
        break;
    }
    sound_sbss_00201ED4[3] = 0;
    Se_StopGroup(3);
    if (snd_load_0022EC40.flags[3].f.b1) {
        snd_bank_load_0022F040[3].state = 0;
        snd_load_0022EC40.reset_pending = 1;
        snd_load_0022EC40.flags[3].f.b1 = 0;
    }
    snd_load_0022EC40.pending = 1;
    snd_load_0022EC40.flags[3].f.b0 = 1;
    snd_load_0022EC40.flags[3].f.b2 = 0;
    return 0;
}

void Snd_StartStream1(s32 a0) {
    sound_sbss_00201ED4[1] = 0;
    Se_StopGroup(1);
    if (snd_load_0022EC40.flags[1].f.b1) {
        snd_bank_load_0022F040[1].state = 0;
        snd_load_0022EC40.reset_pending = 1;
        snd_load_0022EC40.flags[1].f.b1 = 0;
    }
    snd_load_0022EC40.pending = 1;
    snd_load_0022EC40.flags[1].f.b0 = 1;
    snd_load_0022EC40.flags[1].f.b2 = 0;
    snd_state_0022EBC0.unk_58 = a0 / 10;
}

void Snd_StartStream2(void) {
    if (snd_state_0022EBC0.unk_57 == 0 && sound_sbss_002022B8 == snd_state_0022EBC0.unk_50) {
        sound_sbss_00201ED4[2] = 0;
        Se_StopGroup(2);
        if (snd_load_0022EC40.flags[2].f.b1) {
            snd_bank_load_0022F040[2].state = 0;
            snd_load_0022EC40.reset_pending = 1;
            snd_load_0022EC40.flags[2].f.b1 = 0;
        }
        snd_load_0022EC40.pending = 1;
        snd_state_0022EBC0.unk_57 = 1;
        snd_load_0022EC40.flags[2].f.b0 = 1;
        snd_load_0022EC40.flags[2].f.b2 = 0;
    }
}

s32 Snd_LoadSystemBank(MemPool *pool) {
    s32 sz;
    u8 *p;

    sound_sbss_00201ED4[0] = 1;
    SndCh_StopGroup(0);
    Arc_LoadFile(0xE728760E, pool, &sound_start_sbss_00201EBC, (u32 *)(&sz));
    p = *sound_start_sbss_00201EBC;
    switch (*(s32 *)p) {
    case 0x4D415453:
        if (SndBank_LoadStam(p) == -1) {
            Pool_Free(pool, sound_start_sbss_00201EBC);
            return -1;
        }
    }
    Pool_Free(pool, sound_start_sbss_00201EBC);
    return 0;
}

static s32 SndBank_ParseHeader(StamBlock *a0, s32 idx);

s32 Snd_Init(void) {
    s32 s1;
    s32 s0;
    s32 i;
    SndCh *p;

    if (SndDrv_IsInitialized()) {
        SndDrv_Shutdown();
    }
    if (!SndDrv_Bind()) {
        return 0;
    }
    Se_Init();
    sceSdRemoteInit();
    sceSdRemote(1, 0x8010, 0x801, 0xFCF);
    s1 = sceSdRemote(1, 0x8040, 0x1B01);
    s0 = sceSdRemote(1, 0x8040, 0x1901);
    sceSdRemote(1, 0x8030, 0x1B01, s1 & ~3);
    sceSdRemote(1, 0x8030, 0x1901, s0 & ~3);
    Se_AllocIopHeap();
    Se_Start();
    SndDrv_SetParam(10, 0x800);
    Se_Stop();
    Se_SetMasterVolume(0x3FFF);
    Se_SetSpuBase(0xD010);
    Se_SendCommand(1, 0);
    Se_SendCommand(1, 1);
    SndDrv_FlushEffects();
    Bgm_Init();
    SndDrv_AllocBuffer();
    SndDrv_SetPortParam(0, SndDrv_AllocIopBuffer(0x40000), 0x40000);
    SndDrv_SetPortParam(1, SndDrv_AllocIopBuffer(0x40000), 0x40000);
    SndDrv_SetReverb(0, 1, 0);
    SndDrv_SetReverb(1, 1, 1);
    snd_request_00201ED0 = &snd_ch_0022CBC0[63];
    snd_state_0022EBC0.unk_10[0] = -1;
    snd_state_0022EBC0.port[0] = -1;
    snd_state_0022EBC0.bank[0] = -1;
    snd_state_0022EBC0.unk_10[1] = -1;
    snd_state_0022EBC0.port[1] = -1;
    snd_state_0022EBC0.bank[1] = -1;
    snd_state_0022EBC0.unk_10[2] = -1;
    snd_state_0022EBC0.port[2] = -1;
    snd_state_0022EBC0.bank[2] = -1;
    snd_state_0022EBC0.unk_10[3] = -1;
    snd_state_0022EBC0.port[3] = -1;
    snd_state_0022EBC0.bank[3] = -1;
    snd_state_0022EBC0.unk_1C = snd_state_0022EBC0.unk_18 = 0;
    snd_state_0022EBC0.se_volume = 0x7F;
    snd_state_0022EBC0.bgm_volume = 0x7F;
    snd_state_0022EBC0.output_mode = 1;
    snd_state_0022EBC0.spu_addr[0] = 0xD010;
    snd_state_0022EBC0.spu_addr[1] = 0x12C010;
    snd_state_0022EBC0.spu_addr[2] = 0x5010;
    snd_state_0022EBC0.spu_addr[3] = 0x102010;
    sceVu0CopyVector(&snd_state_0022EBC0.unk_40, &zero_vec_003139A0);
    snd_state_0022EBC0.unk_50 = 0;
    snd_state_0022EBC0.unk_58 = -1;
    snd_state_0022EBC0.bgm_fade_volume = 0;
    snd_state_0022EBC0.bgm_playing = 0;
    snd_state_0022EBC0.bgm_fading = 0;
    snd_state_0022EBC0.unk_57 = 0;
    snd_state_0022EBC0.unk_5C = 0;
    snd_state_0022EBC0.sfx = 0;
    snd_state_0022EBC0.unk_55 = 0;
    snd_state_0022EBC0.sfx_pending = 0;
    bzero(snd_ch_0022CBC0, 0x2000);
    p = snd_ch_0022CBC0;
    for (i = 0; i < 64; i++) {
        p->sound_id = -1;
        p->unk_06 = -1;
        p->unk_04 = -1;
        p->group = -1;
        p->voice = -1;
        p->state = 0;
        p->looped = 0;
        p->volume = 0x7F;
        p->base_volume = 0x7F;
        p->pan = -0x100;
        p->falloff = 5000.0f;
        p->inner_radius = 800.0f;
        p->fade = 0;
        p++;
    }
    for (i = 0x27FF; i >= 0; i--) {
        sound_bank_load_bss_00222BC0[i].word = -1;
    }
    snd_upload_0022F080.state = 0;
    snd_upload_0022F080.remaining = 0;
    snd_upload_0022F080.size = 0;
    snd_upload_0022F080.offset = 0;
    bzero(snd_upload_buf_0022F090, 0x40000);
    snd_bank_load_0022F040[0].state = 0;
    snd_bank_load_0022F040[0].offset = 0;
    snd_bank_load_0022F040[0].unk_08 = 0;
    snd_bank_load_0022F040[0].flags.f.b0 = 0;
    sound_bank_load_sbss_00201EC0 = 5000.0f;
    D_00201EC4 = 800.0f;
    bzero(&snd_load_0022EC40, 0xC);
    SndEmit_Init();
    SndDrv_CallRpcSyncWaitB();
    return 0;
}

typedef struct {
    u8 pad[0x10];
    StamChunk **chunks;
} SoundBankSource;

typedef struct {
    s32 unused;
    SoundBankSource **source;
} SoundBankRequest;

#define BANK_TAG(s) ((s)[0] | ((s)[1] << 8) | ((s)[2] << 16) | ((s)[3] << 24))

void Snd_LoadBank(void *request_in) {
    SoundBankRequest *request = (SoundBankRequest *)request_in;
    StamBlock *data;
    StamChunk *root;
    u32 i;
    u32 j;
    StamChunk *section;
    SndSfxParams params;

    if (request == NULL) {
        return;
    }
    root = *(*request->source)->chunks;
    if (root->tag != BANK_TAG("STAM")) {
        return;
    }
    section = (StamChunk *)((u8 *)root + root->child_offset);
    for (i = 0; i < root->child_count; i++) {
        if (section->tag == BANK_TAG("STMI")) {
            StamChunk *chunk;
            s32 result;

            chunk = (StamChunk *)((u8 *)section + section->child_offset);
            for (j = 0; j < section->child_count; j++) {
                data = &chunk->block;
                if (chunk->tag == BANK_TAG("SEEa")) {
                    if (data->size != 0) {
                        u8 *payload;

                        payload = Stam_GetData(data);
                        params.active = 1;
                        params.bank = *(u16 *)payload;
                        params.param2 = *(s16 *)(payload + 2);
                        params.param4 = *(s16 *)(payload + 4);
                        params.param6 = (s8)payload[6];
                        params.param7 = (s8)payload[7];
                        Se_FreeSfx(snd_state_0022EBC0.sfx);
                        result = Se_RegisterSfx(params.bank, params.param2, params.param4,
                                params.param6, params.param7, params.active);
                        if (result < 0) {
                            return;
                        }
                        snd_state_0022EBC0.sfx = result;
                        snd_state_0022EBC0.sfx_pending = 1;
                        snd_state_0022EBC0.sfx_params = params;
                    }
                    return;
                }
                chunk = (StamChunk *)((u8 *)chunk + chunk->size);
            }
        }
        section = (StamChunk *)((u8 *)section + section->size);
    }
}

#undef BANK_TAG

s32 SndBank_RegisterSet(s32 arg0_in, s32 arg1) {
    StamChunk *chunk = (StamChunk *)arg0_in;
    StamBlock *block;

    block = &chunk->block;
    if ((s32)chunk->unk_0C < 4) {
        return -1;
    }
    if (block->size == 0) {
        return -1;
    }
    SndBank_ParseHeader(block, arg1);
    snd_bank_load_0022F040[arg1].state = 0;
    return 0;
}

s32 SndBank_LoadStam(u8 *a_in) {
    StamChunk *a = (StamChunk *)a_in;
    StamBlock *p = &a->block;

    if (a->unk_0C != 4) {
        return -1;
    }
    SndBank_ParseHeader(p, 0);
    p = (StamBlock *)((u8 *)p + p->next);
    snd_bank_load_0022F040[0].state = 0;
    while (SndBank_LoadStep(p, 0) == 0) {
    }
    return 0;
}

void SndCh_StopGroup(s32 arg0) {
    s32 n;
    SndCh *s;

    n = 0x3F;
    s = snd_ch_0022CBC0;
    while (n--) {
        if (s->active != 0 && s->group == arg0) {
            s->active = 0;
        }
        s++;
    }
    Se_StopGroup(arg0);
    if (snd_state_0022EBC0.port[arg0] != -1) {
        Se_FreeBank(snd_state_0022EBC0.port[arg0]);
    }
    snd_state_0022EBC0.port[arg0] = -1;
    if (snd_state_0022EBC0.bank[arg0] != -1) {
        Se_UnloadBank(snd_state_0022EBC0.bank[arg0]);
    }
    snd_state_0022EBC0.bank[arg0] = -1;
}

s32 SndBank_UploadIndexed(s32 arg0_in, s32 arg1) {
    H_SndBank_UploadIndexed *arg0 = (H_SndBank_UploadIndexed *)arg0_in;
    s32 i;
    s32 n;
    s32 v;
    Flags8 *f;
    s32 *d;

    d = (s32 *)((s32)arg0->data + ((arg0->xC + 0xF) & ~0xF));
    f = &snd_bank_load_0022F040[arg1].flags;
    if (!f->f.b0) {
        return 0;
    }
    if (arg0->x4 == 0) {
        return -1;
    }
    n = *d++;
    i = 0;
    if (0 < n) {
        do {
            v = *d;
            if (!(v < 0x2800)) {
                return -1;
            }
            sound_bank_load_bss_00222BC0[v].word = -1;
            i++;
            d += 2;
        } while (i < n);
    }
    f->f.b0 = 0;
    return 0;
}

static s32 SndBank_ParseHeader(StamBlock *a0, s32 idx) {
    s32 i;
    s32 *p;
    s32 *end;
    s32 n;
    s32 k;

    p = (s32 *)Stam_GetData(a0);
    end = (s32 *)((u8 *)p + a0->size);
    if (a0->size == 0) {
        return -1;
    }
    n = *p++;
    for (i = 0; i < n; i++) {
        if (!(p < end)) {
            return -1;
        }
        k = p[0];
        if (!(p + 1 < end)) {
            return -1;
        }
        if (k >= 0x2800) {
            return -1;
        }
        sound_bank_load_bss_00222BC0[k].word = p[1];
        p += 2;
    }
    FlushCache(0);
    snd_bank_load_0022F040[idx].flags.f.b0 = 1;
    return 0;
}

s32 SndBank_TransferStep(s32 a0_in, s32 idx_in) {
    StamBlock *a0 = (StamBlock *)a0_in;
    u32 idx = (u32)idx_in;
    StamBlock *s3;
    StamBlock *s2;
    s32 ret;
    SndBankLoad *s0;
    s32 x0, x1, x2;
    BgmTrack b;
    u16 v;

    s0 = &snd_bank_load_0022F040[idx];
    s3 = (StamBlock *)((u8 *)a0 + a0->next);
    s2 = (StamBlock *)((u8 *)s3 + s3->next);
    x0 = a0->size;
    x1 = s3->size;
    x2 = s2->size;
    if (x0 == 0 || x1 == 0 || x2 == 0) {
        return -1;
    }
    ret = -1;
    switch (s0->state) {
    case 0:
        if (Bgm_Play(Stam_GetData(s2), Stam_GetData(a0), Stam_GetData(s3), x1,
                    sound_bank_load_bss_00222BC0[0].unk_00, sound_bank_load_bss_00222BC0[0].unk_01,
                    &b) == 0) {
            s0->state = 0;
            break;
        }
        Dma_SprCopy(snd_upload_buf_0022F090, b.data, ((b.size + 15) & ~15) >> 4);
        if (Bgm_SetTrackParam(0, snd_upload_buf_0022F090, b.size, b.unk_04, b.vol_r, b.vol_l) ==
                0) {
            s0->state = 0;
            break;
        }
        s0->state = 1;
        ret = 0;
        break;
    case 1:
        v = snd_state_0022EBC0.bgm_volume * 129;
        if (Bgm_ApplyVolume(v, v) == 0) {
            s0->state = 0;
            break;
        }
        s0->state = 2;
        ret = 0;
        break;
    case 2:
        if (Bgm_GetState() == 7) {
            s0->state = 3;
        } else {
            ret = 0;
            break;
        }
    case 3:
        if (Bgm_Play(Stam_GetData(s2), Stam_GetData(a0), Stam_GetData(s3), x1,
                    sound_bank_load_bss_00222BC0[1].unk_00, sound_bank_load_bss_00222BC0[1].unk_01,
                    &b) == 0) {
            s0->state = 0;
            break;
        }
        Dma_SprCopy(snd_upload_buf_0022F090, b.data, ((b.size + 15) & ~15) >> 4);
        if (Bgm_SetTrackParam(1, snd_upload_buf_0022F090, b.size, b.unk_04, b.vol_r, b.vol_l) ==
                0) {
            s0->state = 0;
            break;
        }
        s0->state = 4;
        ret = 0;
        break;
    case 4:
        v = snd_state_0022EBC0.bgm_volume * 129;
        Bgm_ApplyVolume(v, v);
        s0->state = 5;
        ret = 0;
        break;
    case 5:
        if (Bgm_GetState() == 7) {
            s0->state = 6;
        } else {
            ret = 0;
            break;
        }
    case 6:
        s0->state = 0;
        ret = 1;
        break;
    default:
        s0->state = 0;
        break;
    }
    return ret;
}
