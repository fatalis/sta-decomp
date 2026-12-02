#include "game/data.h"
#include "game/sound.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"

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

static s32 Bgm_FindTrack(BgmBankFile *a, u8 *base, s32 end, u32 i, u32 j, u32 k, BgmTrack *out);
static void Bgm_Tick(void);
static s32 *Bgm_RpcCallback(u32 cmd, s32 *p, s32 unused, s32 *size);

/* .bss */
u8 bgm_bss_004B9FC0[0x40];
BgmState bgm_bss_004B9FA0;
BgmPort bgm_bss_004B9F20[4];
s32 bgm_sbss_0020231C;
s32 sound_driver_flush_sbss_00202318;
s32 bgm_sbss_00202314;
u8 *bgm_sbss_00202310;

s32 Bgm_DrvGetStatus(void) {
    SndDrv_Call(3, 1, 0x02070000);
}

s32 Bgm_GetState(void) {
    return bgm_bss_004B9FA0.state;
}

s32 Bgm_Play(u8 *bank, u8 *index, u8 *data, s32 size, u32 i, u32 j, BgmTrack *out) {
    s32 ch = -1;
    s32 b1 = -1;
    s32 b2 = -1;
    BgmSeqChunk *t;
    BgmSeqSet *e;
    BgmSeq *r;
    u8 *p;
    s32 len;
    u8 *start;
    u8 c;
    s32 R, L, R2, L2, L3, R3;
    s32 fl, fr, lr, rr;
    s32 v;
    s8 pan;

    if (isZero((s32)data & ((s32)bank & (s32)index))) {
        return 0;
    }
    t = (BgmSeqChunk *)(bank + ((BgmSeqFile *)bank)->sequences);
    if (t->max_index < i) {
        return 0;
    }
    e = (BgmSeqSet *)((u8 *)t + t->offsets[i]);
    if (e->max_index < j) {
        return 0;
    }
    r = (BgmSeq *)((u8 *)t + e->offsets[j]);
    p = (u8 *)r + r->data;
    len = r->size;
    start = p;
    if (0 < len) {
        do {
            while (*p++ & 0x80) {
            }
            c = *p;
            if (c == 0xFF) {
                break;
            }
            if ((c & 0xF0) == 0x80 || (c & 0xF0) == 0x90) {
                b1 = p[1];
                b2 = p[2];
                ch = c & 0xF;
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
    v = t->volume;
    pan = t->pan;
    L = v * 0x3FFF / 127;
    R = L;
    if (pan >= 0) {
        if (pan < 0x41) {
            L = L * pan >> 6;
        } else {
            R = L * (0x7F - pan) >> 6;
        }
    } else {
        if (pan >= -0x40) {
            L = L * pan >> 6;
        } else {
            R = L * (-0x7F - pan) >> 6;
        }
    }
    L2 = e->volume;
    pan = e->pan;
    R2 = L2;
    if (pan >= 0) {
        if (pan < 0x41) {
            L2 = L2 * pan >> 6;
        } else {
            R2 = L2 * (0x7F - pan) >> 6;
        }
    } else {
        if (pan >= -0x40) {
            L2 = L2 * pan >> 6;
        } else {
            R2 = L2 * (-0x7F - pan) >> 6;
        }
    }
    L3 = r->volume;
    pan = r->pan;
    R3 = L3;
    if (pan >= 0) {
        if (pan < 0x41) {
            L3 = L3 * pan >> 6;
        } else {
            R3 = L3 * (0x7F - pan) >> 6;
        }
    } else {
        if (pan >= -0x40) {
            L3 = L3 * pan >> 6;
        } else {
            R3 = L3 * (-0x7F - pan) >> 6;
        }
    }
    lr = L * L2;
    rr = R * R2;
    fr = R3 * rr / 16129;
    fl = L3 * lr / 16129;
    out->vol_r = fr < 0 ? ((-fr & 0x3FFF) | 0x4000) : (fr & 0x3FFF);
    out->vol_l = fl < 0 ? ((-fl & 0x3FFF) | 0x4000) : (fl & 0x3FFF);
    return Bgm_FindTrack((BgmBankFile *)index, data, size, ch, b1, b2, out);
}

static s32 Bgm_FindTrack(BgmBankFile *a, u8 *base, s32 end, u32 i, u32 j, u32 k, BgmTrack *out) {
    BgmBankHead *h;
    BgmBankChunk *t;
    BgmTimbreSet *e;
    BgmTimbre *r;
    u16 *kp;
    BgmBankChunk *t2;
    BgmSample *s;

    if (isZero((s32)a & (s32)base)) {
        return 0;
    }
    t = (BgmBankChunk *)((u8 *)a + a->timbres);
    h = &a->head;
    if (t->max_index < i) {
        return 0;
    }
    e = (BgmTimbreSet *)((u8 *)t + t->offsets[i]);
    if (e->max_index < j) {
        return 0;
    }
    r = (BgmTimbre *)((u8 *)t + e->offsets[j]);
    if (r->first > k || k > r->last) {
        return 0;
    }
    kp = &r[k - r->first].sample;
    t2 = (BgmBankChunk *)((u8 *)a + h->samples);
    if (t2->max_index < *kp) {
        return 0;
    }
    s = (BgmSample *)((u8 *)t2 + t2->offsets[*kp]);
    out->data = base + s->data;
    out->unk_04 = s->unk_04;
    if (t2->max_index >= *kp + 1) {
        out->size = ((BgmSample *)((u8 *)t2 + t2->offsets[*kp + 1]))->data - s->data;
    } else {
        out->size = end - s->data;
    }
    return 1;
}

s32 Bgm_Poll(void) {
    u8 r;

    if (bgm_bss_004B9FA0.state == 0) {
        return 0;
    }
    r = SndDrv_Call(3, 1, 0x02070000);
    switch (r) {
    case 0:
    case 8:
        return 0;
    }
    return 1;
}

void Bgm_SetVolume(u16 a, u16 b) {
    bgm_bss_004B9FA0.volume[0] = a;
    bgm_bss_004B9FA0.volume[1] = b;
    SndDrv_CallArgs(3, 0, 0x2080000, bgm_bss_004B9FA0.volume[0], bgm_bss_004B9FA0.volume[1]);
}

s32 Bgm_Update(void) {
    BgmState *s = &bgm_bss_004B9FA0;

    if (s->state == 0) {
        return -1;
    }
    SndDrv_Call(3, 0, 0x020E0000);
    if (s->dma_id != 0) {
        if (sceSifDmaStat(s->dma_id) >= 0) {
            return 0;
        }
        s->dma_id = 0;
    }
    s->state = 0;
    s->unk_0E = 0;
    return 1;
}

s32 Bgm_Stop(void) {
    BgmState *s = &bgm_bss_004B9FA0;

    if (bgm_bss_004B9FA0.state == 0) {
        return -1;
    }
    SndDrv_Call(3, 0, 0x02060000);
    if (s->dma_id != 0) {
        if (sceSifDmaStat(s->dma_id) >= 0) {
            return 0;
        }
        s->dma_id = 0;
    }
    s->state = 0;
    s->unk_0E = 0;
    return 1;
}

s32 Bgm_Resume(void) {
    BgmState *s = &bgm_bss_004B9FA0;

    if (bgm_bss_004B9FA0.state == 7) {
        SndDrv_Call(3, 0, 0x02010000);
        s->unk_0E = 1;
        s->state = 2;
    } else if (s->state == 6) {
        s->state = 1;
    } else {
        return 0;
    }
    return 1;
}

s32 Bgm_ApplyVolume(u16 a, u16 b) {
    BgmState *s = &bgm_bss_004B9FA0;

    if (bgm_sbss_00202310 == NULL) {
        return 0;
    }
    switch (s->state) {
    case 1:
    case 2:
    case 3:
    case 6:
        return 0;
    }
    SndDrv_CallArgs(3, 0, 0x020A0000, s->unk_14, s->unk_10, a, b);
    s->state = 6;
    s->unk_0E = 0;
    return 1;
}

s32 Bgm_SetTrackParam(s32 i, void *p1_in, s32 p2, s32 p3, u16 p4, u16 p5) {
    s32 p1 = (s32)p1_in;
    BgmPort *e;

    if (i < 0 || i >= 4) {
        return 0;
    }
    e = &bgm_bss_004B9F20[i];
    if (e->unk_00 == 0) {
        return 0;
    }
    e->unk_08 = p1;
    e->unk_10 = p2;
    e->unk_0C = p3;
    e->unk_14 = p4;
    e->unk_16 = p5;
    SndDrv_CallArgs(3, 0, 0x20B0000, i, e->unk_00, p2, p3, e->unk_04, (u16)p4, (u16)p5);
    e->unk_18 = 1;
    return 1;
}

void Bgm_UpdateWrap(void) {
    Bgm_Tick();
}

s32 Bgm_Init(void) {
    SndDrv_SetCallback(3, (SndDrvRpcHandler)Bgm_RpcCallback);
    if (SndDrv_Call(3, 1, 0x10000) == 0) {
        return 0;
    }
    SndDrv_StartThread();
    memset(&bgm_bss_004B9FA0, 0, sizeof(BgmState));
    memset(bgm_bss_004B9F20, 0, sizeof(BgmPort));
    bgm_bss_004B9FA0.unk_00 = 0x40000;
    bgm_bss_004B9FA0.unk_10 = 0x8000;
    bgm_bss_004B9FA0.unk_14 = 0x2000;
    sound_driver_flush_sbss_00202318 = 0;
    bgm_bss_004B9FA0.volume[0] = 0x3FFF;
    bgm_sbss_00202310 = 0;
    bgm_bss_004B9FA0.volume[1] = 0x3FFF;
    bgm_sbss_00202314 = 0;
    bgm_bss_004B9F20[3].unk_04 = 0x40000;
    bgm_bss_004B9F20[2].unk_04 = 0x40000;
    bgm_bss_004B9F20[1].unk_04 = 0x40000;
    bgm_bss_004B9F20[0].unk_04 = 0x40000;
    return 1;
}

static inline s32 stop_9710(void) {
    BgmState *s = &bgm_bss_004B9FA0;

    if (bgm_bss_004B9FA0.state == 0) {
        return -1;
    }
    SndDrv_Call(3, 0, 0x02060000);
    if (s->dma_id != 0) {
        if (sceSifDmaStat(s->dma_id) >= 0) {
            return 0;
        }
        s->dma_id = 0;
    }
    s->state = 0;
    s->unk_0E = 0;
    return 1;
}

static void Bgm_Tick(void) {
    BgmState *s = &bgm_bss_004B9FA0;
    s32 r = SndDrv_Call(3, 1, 0x02070000);

    switch (bgm_bss_004B9FA0.state) {
    case 1:
        if (r == 3) {
            SndDrv_Call(3, 0, 0x02010000);
            s->unk_0E = 1;
            s->state = 2;
        }
        break;
    case 2:
        if (r == 8) {
            stop_9710();
        }
        break;
    case 6:
        if (r == 3) {
            s->state = 7;
        }
        break;
    }
    if (s->dma_id != 0 && sceSifDmaStat(s->dma_id) < 0) {
        if (s->state != 0) {
            SndDrv_Call(3, 0, 0x02050000);
        }
        s->dma_id = 0;
    }
}

static s32 Bgm_DmaChunk(s32 src, s32 n, s32 dst, s32 idx) {
    sceSifDmaData *d = (sceSifDmaData *)bgm_bss_004B9FC0;
    BgmState *s = &bgm_bss_004B9FA0;
    u32 i;
    u32 id;

    if (bgm_bss_004B9FA0.dma_id != 0) {
        return 0;
    }
    if ((u32)n > bgm_sbss_00202314) {
        return 0;
    }
    for (i = 0; i < (u32)n; i++) {
        bgm_sbss_00202310[i] = ((u8 *)src + bgm_bss_004B9F20[idx].unk_08)[i];
    }
    d->src = (u32)bgm_sbss_00202310;
    d->dest = dst;
    d->size = n;
    d->u.attr = 0;
    FlushCache(0);
    id = sceSifSetDma(d, 1);
    s->dma_id = id;
    return id != 0;
}

static s32 *Bgm_RpcCallback(u32 cmd, s32 *p, s32 unused, s32 *size) {
    switch (cmd & 0xFFF0000) {
    case 0x2040000:
        bgm_sbss_0020231C = Bgm_DmaChunk(p[0], p[1], p[2], p[3]);
        break;
    }
    *size = 4;
    return &bgm_sbss_0020231C;
}
