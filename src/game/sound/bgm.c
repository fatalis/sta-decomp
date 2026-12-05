#include "game/sound.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"

/* The sequence file Bgm_Play reads: its header gives the offset of the sequence chunk, whose
   offset table leads to sets, whose offset tables lead to sequences. The chunk, each set and
   each sequence carry a volume and pan that Bgm_Play multiplies. */
typedef struct {
    u8 pad_00[0x28];
    s32 sequences; /* offset of the BgmSeqChunk */
} BgmSeqFile;

typedef struct {
    u8 pad_00[0xC];
    u32 max_index;
    u8 pad_10[4];
    u8 volume;
    s8 pan;
    u8 pad_16[0xA];
    s32 offsets[1]; /* of each BgmSeqSet, from the chunk */
} BgmSeqChunk;

typedef struct {
    u32 max_index;
    u8 pad_04[4];
    u8 volume;
    s8 pan;
    u8 pad_0A[6];
    s32 offsets[1]; /* of each BgmSeq, from the chunk */
} BgmSeqSet;

typedef struct {
    s32 data; /* offset of its event data, from the record */
    u8 volume;
    s8 pan;
    u8 pad_06[2];
    s32 size;
} BgmSeq;

/* The bank header file Bgm_FindTrack reads: a header chunk at 0x10 with the offsets of the
   sample table and the timbre chunk. */
typedef struct {
    u8 pad_00[0x20];
    s32 samples; /* offset of the sample BgmBankChunk */
} BgmBankHead;

typedef struct {
    u8 pad_00[0x10];
    BgmBankHead head;
    s32 timbres; /* offset of the timbre BgmBankChunk */
} BgmBankFile;

/* A chunk of the bank file: an offset table of max_index + 1 entries, from the chunk. */
typedef struct {
    u8 pad_00[0xC];
    u32 max_index;
    s32 offsets[1];
} BgmBankChunk;

typedef struct {
    u32 max_index;
    s32 offsets[1]; /* of each timbre list, from the timbre chunk */
} BgmTimbreSet;

/* A timbre list: entry 0 gives the range of keys it covers, entry key - first the sample. */
typedef struct {
    u8 pad_00[5];
    u8 first;
    u8 last;
    u8 pad_07;
    u16 sample;
    u8 pad_0A[0x28];
} BgmTimbre;

/* A sample: the offset of its data in the bank, and unk_04 (BgmTrack.unk_04). */
typedef struct {
    s32 data;
    u16 unk_04;
} BgmSample;

static s32 Bgm_FindTrack(
        BgmBankFile *file, u8 *base, s32 size, u32 channel, u32 timbre, u32 key, BgmTrack *out);
static void Bgm_Tick(void);
static s32 *Bgm_RpcCallback(u32 cmd, s32 *args, s32 unused, s32 *size);

u8 bgm_dma_data[64];
BgmState bgm_state;
BgmPort bgm_ports[4];
s32 bgm_rpc_reply;
sptr bgm_dma_alloc;
s32 bgm_dma_buf_size;
u8 *bgm_dma_buf;

s32 Bgm_DrvGetStatus(void) {
    return SndDrv_Call(SND_TARGET_BGM, 1, BGM_CMD_GET_STATUS);
}

s32 Bgm_GetState(void) {
    return bgm_state.state;
}

s32 Bgm_Play(u8 *bank, u8 *index, u8 *data, s32 size, u32 set_idx, u32 seq_idx, BgmTrack *out) {
    s32 ch = -1;
    s32 timbre = -1;
    s32 key = -1;
    BgmSeqChunk *chunk;
    BgmSeqSet *set;
    BgmSeq *seq;
    u8 *p;
    s32 len;
    u8 *start;
    u8 status;
    s32 chunk_r, chunk_l, set_r, set_l, seq_l, seq_r;
    s32 final_l, final_r, mix_l, mix_r;
    s32 volume;
    s8 pan;

    if (isZero((sptr)data & ((sptr)bank & (sptr)index))) {
        return 0;
    }

    chunk = (BgmSeqChunk *)(bank + ((BgmSeqFile *)bank)->sequences);
    if (chunk->max_index < set_idx) {
        return 0;
    }

    set = (BgmSeqSet *)((u8 *)chunk + chunk->offsets[set_idx]);
    if (set->max_index < seq_idx) {
        return 0;
    }

    seq = (BgmSeq *)((u8 *)chunk + set->offsets[seq_idx]);
    p = (u8 *)seq + seq->data;
    len = seq->size;
    start = p;
    if (0 < len) {
        do {
            while (*p++ & 0x80) {
            }

            status = *p;
            if (status == 0xFF) {
                break;
            }

            if ((status & 0xF0) == 0x80 || (status & 0xF0) == 0x90) {
                timbre = p[1];
                key = p[2];
                ch = status & 0xF;
                p += 4;
            } else {
                p += 3;
                switch (*p) {
                case 7:
                case 12:
                case 13:
                    while (*p++ & 0x80) {
                    }

                    p += 1;
                    break;
                case 14:
                case 15:
                    while (*p++ & 0x80) {
                    }

                    p += 2;
                    break;
                case 16:
                case 17:
                    p += 2;
                    break;
                case 18:
                case 34:
                    while (*p++ & 0x80) {
                    }

                    break;
                case 32:
                case 33:
                    p += 1;
                    break;
                default:
                    return 0;
                }
            }
        } while (p - start < len);
    }

    if (ch == -1) {
        return 0;
    }

    volume = chunk->volume;
    pan = chunk->pan;
    chunk_l = volume * 0x3FFF / 127;
    chunk_r = chunk_l;
    if (pan >= 0) {
        if (pan < 0x41) {
            chunk_l = chunk_l * pan >> 6;
        } else {
            chunk_r = chunk_l * (0x7F - pan) >> 6;
        }
    } else {
        if (pan >= -0x40) {
            chunk_l = chunk_l * pan >> 6;
        } else {
            chunk_r = chunk_l * (-0x7F - pan) >> 6;
        }
    }

    set_l = set->volume;
    pan = set->pan;
    set_r = set_l;
    if (pan >= 0) {
        if (pan < 0x41) {
            set_l = set_l * pan >> 6;
        } else {
            set_r = set_l * (0x7F - pan) >> 6;
        }
    } else {
        if (pan >= -0x40) {
            set_l = set_l * pan >> 6;
        } else {
            set_r = set_l * (-0x7F - pan) >> 6;
        }
    }

    seq_l = seq->volume;
    pan = seq->pan;
    seq_r = seq_l;
    if (pan >= 0) {
        if (pan < 0x41) {
            seq_l = seq_l * pan >> 6;
        } else {
            seq_r = seq_l * (0x7F - pan) >> 6;
        }
    } else {
        if (pan >= -0x40) {
            seq_l = seq_l * pan >> 6;
        } else {
            seq_r = seq_l * (-0x7F - pan) >> 6;
        }
    }

    mix_l = chunk_l * set_l;
    mix_r = chunk_r * set_r;
    final_r = seq_r * mix_r / 16129;
    final_l = seq_l * mix_l / 16129;
    out->vol_r = final_r < 0 ? ((-final_r & 0x3FFF) | 0x4000) : (final_r & 0x3FFF);
    out->vol_l = final_l < 0 ? ((-final_l & 0x3FFF) | 0x4000) : (final_l & 0x3FFF);

    return Bgm_FindTrack((BgmBankFile *)index, data, size, ch, timbre, key, out);
}

static s32 Bgm_FindTrack(
        BgmBankFile *file, u8 *base, s32 size, u32 channel, u32 timbre, u32 key, BgmTrack *out) {
    BgmBankHead *head;
    BgmBankChunk *timbres;
    BgmTimbreSet *set;
    BgmTimbre *list;
    u16 *sample_idx;
    BgmBankChunk *samples;
    BgmSample *sample;

    if (isZero((sptr)file & (sptr)base)) {
        return 0;
    }

    timbres = (BgmBankChunk *)((u8 *)file + file->timbres);
    head = &file->head;
    if (timbres->max_index < channel) {
        return 0;
    }

    set = (BgmTimbreSet *)((u8 *)timbres + timbres->offsets[channel]);
    if (set->max_index < timbre) {
        return 0;
    }

    list = (BgmTimbre *)((u8 *)timbres + set->offsets[timbre]);
    if (list->first > key || key > list->last) {
        return 0;
    }

    sample_idx = &list[key - list->first].sample;
    samples = (BgmBankChunk *)((u8 *)file + head->samples);
    if (samples->max_index < *sample_idx) {
        return 0;
    }

    sample = (BgmSample *)((u8 *)samples + samples->offsets[*sample_idx]);
    out->data = base + sample->data;
    out->unk_04 = sample->unk_04;
    if (samples->max_index >= *sample_idx + 1) {
        out->size = ((BgmSample *)((u8 *)samples + samples->offsets[*sample_idx + 1]))->data -
                    sample->data;
    } else {
        out->size = size - sample->data;
    }

    return 1;
}

s32 Bgm_Poll(void) {
    u8 status;

    if (bgm_state.state == 0) {
        return 0;
    }

    status = SndDrv_Call(SND_TARGET_BGM, 1, BGM_CMD_GET_STATUS);
    switch (status) {
    case 0:
    case 8:
        return 0;
    }

    return 1;
}

void Bgm_SetVolume(u16 volume0, u16 volume1) {
    bgm_state.volume[0] = volume0;
    bgm_state.volume[1] = volume1;
    SndDrv_CallArgs(
            SND_TARGET_BGM, 0, BGM_CMD_SET_VOLUME, bgm_state.volume[0], bgm_state.volume[1]);
}

s32 Bgm_StopAfterFade(void) {
    BgmState *bgm = &bgm_state;

    if (bgm->state == 0) {
        return -1;
    }

    SndDrv_Call(SND_TARGET_BGM, 0, BGM_CMD_STOP_AFTER_FADE);
    if (bgm->dma_id != 0) {
        if (sceSifDmaStat(bgm->dma_id) >= 0) {
            return 0;
        }

        bgm->dma_id = 0;
    }

    bgm->state = 0;
    bgm->unk_0E = 0;

    return 1;
}

s32 Bgm_Stop(void) {
    BgmState *bgm = &bgm_state;

    if (bgm_state.state == 0) {
        return -1;
    }

    SndDrv_Call(SND_TARGET_BGM, 0, BGM_CMD_STOP);
    if (bgm->dma_id != 0) {
        if (sceSifDmaStat(bgm->dma_id) >= 0) {
            return 0;
        }

        bgm->dma_id = 0;
    }

    bgm->state = 0;
    bgm->unk_0E = 0;

    return 1;
}

s32 Bgm_Resume(void) {
    BgmState *bgm = &bgm_state;

    if (bgm_state.state == 7) {
        SndDrv_Call(SND_TARGET_BGM, 0, BGM_CMD_RESUME);
        bgm->unk_0E = 1;
        bgm->state = 2;
    } else if (bgm->state == 6) {
        bgm->state = 1;
    } else {
        return 0;
    }

    return 1;
}

s32 Bgm_ApplyVolume(u16 volume0, u16 volume1) {
    BgmState *bgm = &bgm_state;

    if (bgm_dma_buf == NULL) {
        return 0;
    }

    switch (bgm->state) {
    case 1:
    case 2:
    case 3:
    case 6:
        return 0;
    }

    SndDrv_CallArgs(
            SND_TARGET_BGM, 0, BGM_CMD_APPLY_VOLUME, bgm->unk_14, bgm->unk_10, volume0, volume1);
    bgm->state = 6;
    bgm->unk_0E = 0;

    return 1;
}

s32 Bgm_SetTrackParam(s32 port, void *data_in, s32 size, s32 param, u16 vol_r, u16 vol_l) {
    s32 data = (sptr)data_in;
    BgmPort *entry;

    if (port < 0 || port >= 4) {
        return 0;
    }

    entry = &bgm_ports[port];
    if (entry->iop_addr == 0) {
        return 0;
    }

    entry->data_addr = data;
    entry->track_size = size;
    entry->track_param = param;
    entry->vol_r = vol_r;
    entry->vol_l = vol_l;
    SndDrv_CallArgs(SND_TARGET_BGM, 0, BGM_CMD_SET_TRACK, port, entry->iop_addr, size, param,
            entry->iop_size, (u16)vol_r, (u16)vol_l);
    entry->unk_18 = 1;

    return 1;
}

void Bgm_TickWrap(void) {
    Bgm_Tick();
}

s32 Bgm_Init(void) {
    SndDrv_SetCallback(3, (SndDrvRpcHandler)Bgm_RpcCallback);
    if (SndDrv_Call(SND_TARGET_BGM, 1, BGM_CMD_INIT) == 0) {
        return 0;
    }

    SndDrv_StartThread();
    memset(&bgm_state, 0, sizeof(BgmState));
    memset(bgm_ports, 0, sizeof(BgmPort));
    bgm_state.unk_00 = 0x40000;
    bgm_state.unk_10 = 0x8000;
    bgm_state.unk_14 = 0x2000;
    bgm_dma_alloc = 0;
    bgm_state.volume[0] = 0x3FFF;
    bgm_dma_buf = 0;
    bgm_state.volume[1] = 0x3FFF;
    bgm_dma_buf_size = 0;
    bgm_ports[3].iop_size = 0x40000;
    bgm_ports[2].iop_size = 0x40000;
    bgm_ports[1].iop_size = 0x40000;
    bgm_ports[0].iop_size = 0x40000;

    return 1;
}

static inline s32 Bgm_StopInline(void) {
    BgmState *bgm = &bgm_state;

    if (bgm_state.state == 0) {
        return -1;
    }

    SndDrv_Call(SND_TARGET_BGM, 0, BGM_CMD_STOP);
    if (bgm->dma_id != 0) {
        if (sceSifDmaStat(bgm->dma_id) >= 0) {
            return 0;
        }

        bgm->dma_id = 0;
    }

    bgm->state = 0;
    bgm->unk_0E = 0;

    return 1;
}

static void Bgm_Tick(void) {
    BgmState *bgm = &bgm_state;
    s32 status = SndDrv_Call(SND_TARGET_BGM, 1, BGM_CMD_GET_STATUS);

    switch (bgm_state.state) {
    case 1:
        if (status == 3) {
            SndDrv_Call(SND_TARGET_BGM, 0, BGM_CMD_RESUME);
            bgm->unk_0E = 1;
            bgm->state = 2;
        }

        break;
    case 2:
        if (status == 8) {
            Bgm_StopInline();
        }

        break;
    case 6:
        if (status == 3) {
            bgm->state = 7;
        }

        break;
    }

    if (bgm->dma_id != 0 && sceSifDmaStat(bgm->dma_id) < 0) {
        if (bgm->state != 0) {
            SndDrv_Call(SND_TARGET_BGM, 0, BGM_CMD_DMA_DONE);
        }

        bgm->dma_id = 0;
    }
}

static s32 Bgm_DmaChunk(sptr src, s32 size, s32 dst, s32 port) {
    sceSifDmaData *dma = (sceSifDmaData *)bgm_dma_data;
    BgmState *bgm = &bgm_state;
    u32 i;
    u32 id;

    if (bgm_state.dma_id != 0) {
        return 0;
    }

    if ((u32)size > bgm_dma_buf_size) {
        return 0;
    }

    for (i = 0; i < (u32)size; i++) {
        bgm_dma_buf[i] = ((u8 *)src + bgm_ports[port].data_addr)[i];
    }

    dma->src = (uptr)bgm_dma_buf;
    dma->dest = dst;
    dma->size = size;
    dma->u.attr = 0;
    FlushCache(0);
    id = sceSifSetDma(dma, 1);
    bgm->dma_id = id;

    return id != 0;
}

static s32 *Bgm_RpcCallback(u32 cmd, s32 *args, s32 unused, s32 *size) {
    switch (cmd & 0xFFF0000) {
    case 0x2040000:
        bgm_rpc_reply = Bgm_DmaChunk(args[0], args[1], args[2], args[3]);
        break;
    }

    *size = 4;

    return &bgm_rpc_reply;
}
