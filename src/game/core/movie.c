#include "game/interrupt.h"
#include "game/data.h"
#include "game/core.h"
#include "game/sound.h"

/* the stream state Movie_ReadLoop reads: bytes remaining (x4) and the file offset (x8) */

#include "sdk/ctype.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/eekernel.h"
#include "sdk/sifdev.h"
#include "sdk/libcdvd.h"
#include "sdk/libsdr.h"
#include "sdk/libgraph.h"
#include "sdk/libmpeg.h"
#include "sdk/sifrpc.h"

typedef struct {
    u32 x, y, w, h;
} R;

typedef struct {
    u64 a, b;
    u64 pad[2];
} T_MovieCb_Image;

typedef union {
    u32 w;
    f32 f;
} T_MovieVideo_PutData;

typedef struct {
    s32 src;
    s32 dst;
    s32 size;
    s32 attr;
} Dma_MovieAudio_Transfer;

typedef struct {
    void *src;
    s32 dst;
    s32 size;
    s32 attr;
} Dma_MovieAudio_Create;

typedef ThreadParam TP;

static s32 MovieVideo_GetFrame(MovieViBuf *p, MovieTimeStamp *out);
static s32 MovieVideo_CheckTs(MovieViBuf *a0, s32 a1);
static s32 MovieVideo_DmaHandler(MovieViBuf *s);
static s32 MovieVideo_Reset(MovieViBuf *s);
static s32 MovieVideo_IpuHandler(MovieViBuf *f);
static void MovieVideo_GetSpace(MovieViBuf *s, s32 *a1, s32 *a2, s32 *a3, s32 *a4);
static s32 MovieVideo_Clear(MovieViBuf *p);
static s32 MovieAudio_Send(MovieAudioDec *s);

/* .bss from 0x004BD380, defined from the top down (CodeWarrior writes
   uninitialised objects in reverse order) */
/* .rodata */
/* .bss */
MovieParams movie_params;
MovieDisplay movie_display;
MovieStream movie_stream;
MovieBufs movie_bufs;
MovieArena movie_arena;
MovieVideoDec video_dec;
MovieAudioDec audio_dec;
VoBuf vo_buf;
s32 D_004BD6C0[0x200];
u32 D_004BD540[0x60];
u32 D_004BD380[0x70];
MovieFade movie_fade;
s32 movie_sbss_00202400;
s32 movie_sbss_002023FC;
s32 movie_sbss_002023F8;
s32 movie_sbss_002023F4;
s32 movie_sbss_002023F0;
s32 movie_sbss_002023EC;

const char movie_rodata_00201920[0x20] = { 0x73, 0x63, 0x65, 0x53, 0x69, 0x66, 0x46, 0x72, 0x65,
    0x65, 0x49, 0x6f, 0x70, 0x48, 0x65, 0x61, 0x70, 0x20, 0x45, 0x72, 0x72, 0x6f, 0x72, 0x20, 0x25,
    0x73, 0x20, 0x25, 0x64, 0xa, 0, 0 };

const char movie_rodata_00201940[0x10] = { 0x66, 0x73, 0x6c, 0x69, 0x62, 0x6d, 0x70, 0x67, 0x2e,
    0x63, 0, 0, 0, 0, 0, 0 };

const char str_cdrom0_00201950[0x7] = "cdrom0\000";
const char movie_rodata_00201958[0x8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
const char str1_00201960[0x8] = ";1\000\000\000\000\000\000";
const char str_ss_00201968[0x5] = "%s%s\000";
const char movie_rodata_00201970[0x8] = { 0x25, 0x73, 0x3a, 0x25, 0x73, 0, 0, 0 };
const char str_host0_00201978[0x6] = "host0\000";
s32 movie_sdata_00201E70 = 1;
T_MovieVideo_PutData movie_sdata_00201E74 = { 0xB7010000 };

s32 MovieFile_Open(MovieStrFile *f, const char *name) {
    sceCdRMode mode;
    char path[0x10C];
    char dev[0x40];
    char *colon;
    s32 len;
    s32 i;
    s32 n;

    colon = index(name, ':');
    len = colon - name;
    if (colon != NULL) {
        strncpy(dev, name, len);
        dev[len] = 0;
        if (strcmp(dev, str_cdrom0_00201950) == 0) {
            n = strlen(colon + 1);
            f->is_on_cd = 1;
            for (i = 0; i < n; i++) {
                char *p = colon + i + 1;

                if (*p == '/') {
                    *p = 0x5C;
                }
                *p = toupper(*p);
            }
            sprintf(path, str_ss_00201968, colon + 1,
                    index(name, ';') ? movie_rodata_00201958 : str1_00201960);
        } else {
            f->is_on_cd = 0;
            sprintf(path, movie_rodata_00201970, dev, colon + 1);
        }
    } else {
        strcpy(dev, str_host0_00201978);
        f->is_on_cd = 0;
        sprintf(path, movie_rodata_00201970, dev, name);
    }
    if (f->is_on_cd != 0) {
        sceCdDiskReady(0);
        f->iop_buf = sceSifAllocIopHeap(0x28010);
        if (f->iop_buf == 0) {
            printf("SifAllocIopHeap Error\n");
            return 0;
        }
        if (sceCdStInit(0x50, 5, (void *)((f->iop_buf + 0xF) & ~0xF)) != 1) {
            printf("sceCdStInit Error \n");
            if (sceSifFreeSysMemory(f->iop_buf) < 0) {
                printf(movie_rodata_00201920, movie_rodata_00201940, 0xF1A);
            }
            return 0;
        }
        if (sceCdSearchFile(&f->fp, path) == 0) {
            printf("Cannot open '%s'(sceCdSearchFile)\n", path);
            while (!sceCdStStop() != 0) {
            }
            if (sceSifFreeSysMemory(f->iop_buf) < 0) {
                printf(movie_rodata_00201920, movie_rodata_00201940, 0xF22);
            }
            return 0;
        }
        f->size = f->fp.size;
        mode.trycount = 0;
        mode.spindlctrl = 0;
        mode.datapattern = 0;
        while (!sceCdStStart(f->fp.lsn, &mode) != 0) {
        }
    } else {
        f->fd = sceOpen(path, 1);
        if (f->fd < 0) {
            printf("Cannot open '%s'(sceOpen)\n", path);
            return 0;
        }
        f->size = sceLseek(f->fd, 0, 2);
        if (f->size < 0) {
            printf("sceLseek() fails (%s): %d\n", path, f->size);
            sceClose(f->fd);
            return 0;
        }
        if (sceLseek(f->fd, 0, 0) < 0) {
            printf("sceLseek() fails (%s)\n", path);
            sceClose(f->fd);
            return 0;
        }
    }
    return 1;
}

s32 Movie_VblankHandler(void) {
    if (movie_sbss_002023EC) {
        if (movie_sbss_002023F4) {
            if (vo_buf.count > 0) {
                vo_buf.count--;
            }
            movie_sbss_002023F4 = 0;
        }
    }
    ExitHandler();
    return 0;
}

static inline void setreg_Movie_DisplayHandler(Q_Movie_BuildUploadPacket *p, u64 v, s32 r) {
    p->w[0] = v & 0xFFFFFFFF;
    p->w[1] = v >> 32;
    p->w[2] = r;
    p->w[3] = 0;
}

static inline u64 rgba_Movie_DisplayHandler(u8 r, u8 g, u8 b, u8 a) {
    return (u64)r | ((u64)g << 8) | ((u64)b << 16) | ((u64)a << 24);
}

static inline u64 color_Movie_DisplayHandler(void) {
    return rgba_Movie_DisplayHandler(movie_fade.r, movie_fade.g, movie_fade.b, movie_fade.alpha);
}

static inline u8 VoBuf_IsEmpty(VoBuf *b) {
    return b->count == 0;
}

static inline VoTag *VoBuf_GetTag(VoBuf *b) {
    VoTag *t;
    VoTag **pt = &t; /* unused: gives the frame retail's extra slot */

    if (VoBuf_IsEmpty(b)) {
        return 0;
    }
    return b->tag + (b->write - b->count + b->size) % b->size;
}

static inline void VoTag_StartDma(u8 *p) {
    *(volatile u32 *)0x1000A030 = (u32)p & 0x0FFFFFFF;
    *(volatile u32 *)0x1000A020 = 0;
    *(volatile u32 *)0x1000A000 = 0x105;
}

s32 Movie_DisplayHandler(void) {
    VoTag *t;
    s32 i;

    movie_sbss_002023F8 = (*(volatile u64 *)0x12001000 >> 13) & 1;
    for (i = 0; i < 5; i++) {
        if (movie_fade.colour_regs[i][0]) {
            setreg_Movie_DisplayHandler(
                    movie_fade.colour_regs[i][0], color_Movie_DisplayHandler(), 1);
        }
        if (movie_fade.colour_regs[i][1]) {
            setreg_Movie_DisplayHandler(
                    movie_fade.colour_regs[i][1], color_Movie_DisplayHandler(), 1);
        }
    }
    if (movie_sbss_002023EC) {
        movie_sbss_002023F0++;
        (*(volatile s32 *)&movie_sbss_002023FC) = sceGsSyncPath(1, 0);
        if ((*(volatile s32 *)&movie_sbss_002023FC) == 0) {
            t = VoBuf_GetTag(&vo_buf);
            if (t == 0) {
                movie_sbss_00202400++;
                ExitHandler();
                return 0;
            }
            if (movie_sbss_002023F8 == 0 && t->status == 2) {
                movie_display.disp.dispfb.FBP = movie_display.fbp[1];
                sceGsPutDispEnv(&movie_display.disp);
                VoTag_StartDma(t->v0);
                t->status = 1;
            } else if (movie_sbss_002023F8 != 0 && t->status == 1) {
                movie_display.disp.dispfb.FBP = movie_display.fbp[0];
                sceGsPutDispEnv(&movie_display.disp);
                VoTag_StartDma(t->v1);
                t->status = 0;
                movie_sbss_002023F4 = 1;
            }
        }
    }
    ExitHandler();
    return 0;
}

Q_Movie_BuildUploadPacket *Movie_BuildUploadPacket(
        Q_Movie_BuildUploadPacket *p, R *r, s32 i, s32 j) {
    u64 v;
    Q_Movie_BuildUploadPacket *a;
    Q_Movie_BuildUploadPacket *b;
    Q_Movie_BuildUploadPacket *c;
    Q_Movie_BuildUploadPacket *d;
    Q_Movie_BuildUploadPacket *e;

    p->w[0] = 0x146;
    p->w[1] = 0;
    p->w[2] = 0;
    p->w[3] = 0;
    a = p + 1;
    a->w[0] = 0x44;
    a->w[1] = 0;
    a->w[2] = 0x42;
    a->w[3] = 0;
    b = a + 1;
    v = (u64)r->x | ((u64)r->y << 16);
    b->w[0] = v & 0xFFFFFFFF;
    b->w[1] = v >> 32;
    b->w[2] = 5;
    b->w[3] = 0;
    c = b + 1;
    movie_fade.colour_regs[j][i] = c;
    v = (u64)movie_fade.r | ((u64)movie_fade.g << 8) | ((u64)movie_fade.b << 16) |
        ((u64)movie_fade.alpha << 24);
    c->w[0] = v & 0xFFFFFFFF;
    c->w[1] = v >> 32;
    c->w[2] = 1;
    c->w[3] = 0;
    d = c + 1;
    v = (u64)(u32)(r->x + r->w) | ((u64)(u32)(r->y + r->h) << 16);
    d->w[0] = v & 0xFFFFFFFF;
    d->w[1] = v >> 32;
    d->w[2] = 5;
    d->w[3] = 0;
    e = d + 1;
    return e;
}

static inline Q_Movie_BuildUploadPacket *put_Movie_BuildClearPacket(
        Q_Movie_BuildUploadPacket *p, u64 v, s32 r) {
    p->w[0] = v & 0xFFFFFFFF;
    p->w[1] = v >> 32;
    p->w[2] = r;
    p->w[3] = 0;
    return p + 1;
}

Q_Movie_BuildUploadPacket *Movie_BuildClearPacket(Q_Movie_BuildUploadPacket *p, R *r, u32 c) {
    p = put_Movie_BuildClearPacket(p, 0x106, 0);
    p = put_Movie_BuildClearPacket(p, (u64)r->x | ((u64)r->y << 16), 5);
    p = put_Movie_BuildClearPacket(p,
            (u64)(c & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) | ((u64)((c >> 16) & 0xFF) << 16) |
                    ((u64)((c >> 24) & 0xFF) << 24),
            1);
    p = put_Movie_BuildClearPacket(p, (u64)(r->x + r->w) | ((u64)(r->y + r->h) << 16), 5);
    return p;
}

static inline Q_Movie_BuildCopyPacket *set_Movie_BuildCopyPacket(
        Q_Movie_BuildCopyPacket *p, u64 v, s32 r) {
    p->lo = v & 0xFFFFFFFF;
    p->hi = v >> 32;
    p->reg = r;
    p->pad = 0;
    return p + 1;
}

static inline Q_Movie_BuildCopyPacket *hdr(Q_Movie_BuildCopyPacket *p) {
    p->lo = 0x116;
    p->hi = 0;
    p->reg = 0;
    p->pad = 0;
    return p + 1;
}

Q_Movie_BuildCopyPacket *Movie_BuildCopyPacket(Q_Movie_BuildCopyPacket *p, R *b, R *a) {
    p = hdr(p);
    p = set_Movie_BuildCopyPacket(p, (u64)a->x | ((u64)a->y << 16), 3);
    p = set_Movie_BuildCopyPacket(p, (u64)b->x | ((u64)b->y << 16), 5);
    p = set_Movie_BuildCopyPacket(p, (u64)(a->x + a->w) | ((u64)(a->y + a->h) << 16), 3);
    p = set_Movie_BuildCopyPacket(p, (u64)(b->x + b->w) | ((u64)(b->y + b->h) << 16), 5);
    return p;
}

static inline u32 *setreg_Movie_ClearScreen(u32 *p, u64 v, s32 reg) {
    p[0] = v & 0xFFFFFFFF;
    p[1] = v >> 32;
    p[2] = reg;
    p[3] = 0;
    return p + 4;
}

static inline u32 *tag_Movie_ClearScreen(u32 *p) {
    p[0] = 0x8006;
    p[1] = 0x10000000;
    p[2] = 0xE;
    p[3] = 0;
    return p + 4;
}

void Movie_ClearScreen(MovieDisplay *o, s32 n) {
    Rec10D s;
    u32 a;
    u32 *p;

    s.a = 0;
    s.b = 0;
    s.c = o->w * 16;
    s.d = ((o->h * 2 + 31) / 32) << 9;
    a = (u32)D_004BD380 & 0x0FFFFFFF;
    p = (u32 *)(a | 0x20000000);
    p = tag_Movie_ClearScreen(p);
    p = setreg_Movie_ClearScreen(p, ((u64)(u32)(o->h << 1) << 48) | ((u64)(u32)o->w << 16), 0x40);
    p = (u32 *)Movie_BuildClearPacket((void *)p, (void *)&s, n);
    setreg_Movie_ClearScreen(p, ((u64)(u32)(o->h - 1) << 48) | ((u64)(u32)(o->w - 1) << 16), 0x40);
    *(volatile u32 *)0x1000A010 = a;
    *(volatile u32 *)0x1000A020 = 7;
    *(volatile u32 *)0x1000A000 = 0x101;
    sceGsSyncPath(0, 0);
}

static inline Q_Movie_BuildUploadPacket *dma_Movie_SetupDisplayPackets(
        Q_Movie_BuildUploadPacket *p, u64 v) {
    *(u64 *)p = v;
    return p + 1;
}

static inline Q_Movie_BuildUploadPacket *tag_Movie_SetupDisplayPackets(
        Q_Movie_BuildUploadPacket *p, s32 a, s32 b, s32 c, s32 d) {
    p->w[0] = a;
    p->w[1] = b;
    p->w[2] = c;
    p->w[3] = d;
    return p + 1;
}

static inline Q_Movie_BuildUploadPacket *ref(Q_Movie_BuildUploadPacket *p, u32 addr, s32 n) {
    *(u64 *)p = ((u64)(u32)((s32)addr & ~0xF) << 32) | 0x30000000 | n;
    return p + 1;
}

static inline Q_Movie_BuildUploadPacket *set_Movie_SetupDisplayPackets(
        Q_Movie_BuildUploadPacket *p, u64 v, s32 r) {
    p->w[0] = v & 0xFFFFFFFF;
    p->w[1] = v >> 32;
    p->w[2] = r;
    p->w[3] = 0;
    return p + 1;
}

void Movie_SetupDisplayPackets(MovieDisplay *o, u32 buf, u32 src, s32 i, s32 j) {
    R a;
    R b;
    Q_Movie_BuildUploadPacket *p;
    s32 tbp;
    s32 tbw;
    s32 ny;
    s32 w;
    s32 nx;
    s32 y;
    s32 x;
    u32 ad;
    u64 v;

    p = (Q_Movie_BuildUploadPacket *)((buf & 0x0FFFFFFF) | 0x20000000);
    ny = o->img_w >> 4;
    nx = o->img_h >> 4;
    w = (o->w + 63) / 64 * 64;
    tbp = w * ((o->h / 2 + 31) / 32 * 32) * 2 / 64;
    tbw = w / 64;
    if (i == 0) {
        a.x = o->x * 16;
        a.y = o->y * 16;
        a.w = o->w * 16;
        a.h = o->h / 2 * 16;
        b.x = 8;
        b.y = 0x18;
        b.w = o->img_w * 16;
        b.h = o->img_h * 16;
    } else {
        a.x = o->x * 16;
        a.y = (o->y + (o->h / 2 + 31) / 32 * 32) * 16;
        a.w = o->w * 16;
        a.h = o->h / 2 * 16;
        b.x = 8;
        b.y = 8;
        b.w = o->img_w * 16;
        b.h = o->img_h * 16;
    }
    if (i == 0) {
        p = dma_Movie_SetupDisplayPackets(p, 0x10000003);
        p = tag_Movie_SetupDisplayPackets(p, 2, 0x10000000, 0xE, 0);
        p = set_Movie_SetupDisplayPackets(p, ((u64)(u32)tbp << 32) | ((u64)(u32)tbw << 48), 0x50);
        p = set_Movie_SetupDisplayPackets(p, 0x0000001000000010ULL, 0x52);
        for (y = 0; y < ny; y++) {
            for (x = 0; x < nx; x++) {
                p = dma_Movie_SetupDisplayPackets(p, 0x10000004);
                p = tag_Movie_SetupDisplayPackets(p, 2, 0x10000000, 0xE, 0);
                v = ((u64)(u32)(y * 16) << 32) | ((u64)(u32)(x * 16) << 48);
                p = set_Movie_SetupDisplayPackets(p, v, 0x51);
                p = set_Movie_SetupDisplayPackets(p, 0, 0x53);
                p = tag_Movie_SetupDisplayPackets(p, 0x40, 0x08000000, 0, 0);
                ad = src & 0x0FFFFFFF;
                p = ref(p, ad, 0x40);
                src += 0x400;
            }
        }
    }
    p = dma_Movie_SetupDisplayPackets(p, 0x10000009);
    p = tag_Movie_SetupDisplayPackets(p, 8, 0x10000000, 0xE, 0);
    p = set_Movie_SetupDisplayPackets(p, 0, 0x3F);
    p = set_Movie_SetupDisplayPackets(p, (u64)(u32)tbp | ((u64)(u32)tbw << 14) | 0xAA8000000ULL, 6);
    p = set_Movie_SetupDisplayPackets(p, 0x60, 0x14);
    p = (Q_Movie_BuildUploadPacket *)Movie_BuildCopyPacket((void *)p, &a, &b);
    p = dma_Movie_SetupDisplayPackets(p, 0x70000006);
    p = tag_Movie_SetupDisplayPackets(p, 0x8005, 0x10000000, 0xE, 0);
    Movie_BuildUploadPacket(p, &a, i, j);
}

static inline u32 *setreg_Movie_InitDisplay(u32 *p, u64 v, s32 reg) {
    p[0] = v & 0xFFFFFFFF;
    p[1] = v >> 32;
    p[2] = reg;
    p[3] = 0;
    return p + 4;
}

static inline u32 *tag_Movie_InitDisplay(u32 *p) {
    p[0] = 0x8007;
    p[1] = 0x10000000;
    p[2] = 0xE;
    p[3] = 0;
    return p + 4;
}

void Movie_InitDisplay(MovieDisplay *o, s32 a1, s32 a2, s32 w, s32 h, s32 a5, s32 a6) {
    s32 h2;
    s32 w64;
    u32 a;
    u32 *p;

    movie_sbss_002023EC = 0;
    movie_sbss_002023F0 = 0;
    movie_sbss_002023F4 = 0;
    movie_sbss_002023F8 = 0;
    movie_sbss_002023FC = 0;
    o->fbp[0] = 0;
    h2 = h / 2;
    w64 = (w + 63) / 64 * 64;
    o->fbp[1] = (w64 * ((h2 + 31) / 32 * 32)) >> 11;
    o->x = a1;
    o->y = a2;
    o->w = w;
    o->h = h;
    o->img_w = a5;
    o->img_h = a6;
    sceGsSyncV(0);
    sceGsResetGraph(0, 1, movie_params.omode, 1);
    sceGsSetDefDispEnv(&o->disp, 0, w, h2, movie_params.dx, movie_params.dy);
    o->disp.dispfb.FBW = w64 / 64;
    FlushCache(0);
    sceGsSyncV(0);
    sceGsPutDispEnv(&o->disp);
    a = (u32)D_004BD540 & 0x0FFFFFFF;
    p = (u32 *)(((u32)D_004BD540 & 0x0FFFFFFF) | 0x20000000);
    p = tag_Movie_InitDisplay(p);
    p = setreg_Movie_InitDisplay(p, 1, 0x1A);
    p = setreg_Movie_InitDisplay(
            p, (u64)o->fbp[0] | ((u64)(u32)((o->w + 63) / 64 * 64 / 64) << 16), 0x4C);
    p = setreg_Movie_InitDisplay(p, (u64)o->fbp[0] | ((u64)0x3A << 24) | ((u64)1 << 32), 0x4E);
    p = setreg_Movie_InitDisplay(p, 0x30000, 0x47);
    p = setreg_Movie_InitDisplay(p, 0, 0x18);
    p = setreg_Movie_InitDisplay(
            p, ((u64)(u32)(o->h - 1) << 48) | ((u64)(u32)(o->w - 1) << 16), 0x40);
    setreg_Movie_InitDisplay(p, 5, 8);
    *(volatile u32 *)0x1000A010 = a;
    *(volatile u32 *)0x1000A020 = 8;
    *(volatile u32 *)0x1000A000 = 0x101;
    sceGsSyncPath(0, 0);
}

s32 MovieCb_Image(void *unused, sceMpegCbDataTimeStamp *o) {
    T_MovieCb_Image t;

    MovieVideo_GetFrame(&video_dec.vibuf, (void *)&t);
    o->pts = t.a;
    o->dts = t.b;
    return 1;
}

s32 MovieCb_Audio(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    MovieAudio_Send(&audio_dec);
    return 1;
}

s32 MovieCb_Nodata(void) {
    MovieVideo_DmaHandler(&video_dec.vibuf);
    return 1;
}

s32 MovieCb_Error(void) {
    MovieVideo_Reset(&video_dec.vibuf);
    return 1;
}

s32 MovieCb_AudioYield(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    MovieAudio_Send(&audio_dec);
    RotateThreadReadyQueue(1);
    MovieVideo_IpuHandler(&video_dec.vibuf);
    return 1;
}

s32 MovieCb_Nop(void) {
    return 1;
}

static inline u8 *getbuf(void) {
    if ((u8)(vo_buf.count == vo_buf.size) == 0) {
        return vo_buf.data + vo_buf.write * 0x118000;
    }
    return 0;
}

s32 Movie_DecodeFrame(MovieVideoDec *mp) {
    s32 r = 1;
    u8 *p;

    while (!sceMpegIsEnd(mp)) {
        if (mp->state == 1) {
            r = -1;
            break;
        }
        while ((p = getbuf()) == 0) {
            RotateThreadReadyQueue(1);
        }
        sceMpegGetPicture(mp, p, 0x460);
        DIntr();
        vo_buf.tag[vo_buf.write].status = 2;
        vo_buf.count++;
        vo_buf.write = (vo_buf.write + 1) % vo_buf.size;
        EIntr();
        RotateThreadReadyQueue(1);
    }
    sceMpegReset(mp);
    return r;
}

void Movie_DecodeWrap(MovieVideoDec *o) {
    MovieVideo_Clear(&o->vibuf);
    vo_buf.count = 0;
    vo_buf.write = 0;
    Movie_DecodeFrame((void *)o);
    while (vo_buf.count) {
    }
    o->state = 3;
}

static inline s32 put_MovieVideo_PutData(
        u8 *p1, s32 n1, u8 *p2, s32 n2, u8 *s1, s32 l1, u8 *s2, s32 l2) {
    if (n1 + n2 < l1 + l2) {
        return 0;
    }
    if (n1 <= l1) {
        memcpy(p1, s1, n1);
        memcpy(p2, s1 + n1, l1 - n1);
        memcpy(p2 + l1 - n1, s2, l2);
    } else if (!(l2 < n1 - l1)) {
        memcpy(p1, s1, l1);
        memcpy(p1 + l1, s2, n1 - l1);
        memcpy(p2, s2 + n1 - l1, l2 - (n1 - l1));
    } else {
        memcpy(p1, s1, l1);
        memcpy(p1 + l1, s2, l2);
    }
    return l1 + l2;
}

s32 MovieVideo_PutData(MovieVideoDec *p) {
    s32 a1;
    s32 a2;
    T_MovieVideo_PutData v;
    s32 n1;
    s32 n2;
    s32 r;
    u8 *p1;
    u8 *p2;

    v = movie_sdata_00201E74;
    MovieVideo_GetSpace(&p->vibuf, &a1, &n1, &a2, &n2);
    if (n1 + n2 < 4) {
        return 0;
    }
    p1 = (u8 *)(((u32)a1 & 0x0FFFFFFF) | 0x20000000);
    p2 = (u8 *)(((u32)a2 & 0x0FFFFFFF) | 0x20000000);
    r = put_MovieVideo_PutData(p1, n1, p2, n2, (u8 *)&v, 4, NULL, 0);
    WaitSema(video_dec.vibuf.sema);
    video_dec.vibuf.read_bytes += r;
    video_dec.vibuf.total_bytes += r;
    SignalSema(video_dec.vibuf.sema);
    WaitSema(p->vibuf.sema);
    p->vibuf.read_bytes = (p->vibuf.read_bytes + 0x7FF) / 0x800 * 0x800;
    SignalSema(p->vibuf.sema);
    if (p->state == 0) {
        p->state = 2;
    }
    return 1;
}

static s32 MovieVideo_GetFrame(MovieViBuf *p, MovieTimeStamp *out) {
    s32 madr;
    s32 a;
    u32 ctrl;
    u32 size;
    s32 found;
    s32 cnt;
    s32 n;
    s32 i;
    s32 base;
    s32 last;
    s32 idx;
    s32 m;
    u32 pos;
    u32 t;

    found = 0;
    madr = *(volatile s32 *)0x1000B410;
    cnt = 0;
    ctrl = *(volatile u32 *)0x10002020;
    a = p->env.ipubp & 0x7F;
    size = p->n << 11;
    WaitSema(p->sema);
    out->pts = -1;
    out->dts = -1;
    n = p->count_ts;
    t = ((ctrl >> 16) & 3);
    t += ((ctrl >> 8) & 0xF);
    madr = madr - t * 16;
    pos = (size + (madr + (a >> 3)) - p->data) % size;
    last = p->wt_ts;
    if (n > 0) {
        base = last - n;
        pos += size;
        for (i = 0; i < n && found == 0; i++) {
            idx = (i + (p->n_ts + base)) % p->n_ts;
            if ((s32)(pos - p->ts[idx].pos) % (s32)size < p->ts[idx].len) {
                if (p->ts[idx].pts >= 0) {
                    out->pts = p->ts[idx].pts;
                    out->dts = p->ts[idx].dts;
                    p->ts[idx].pts = -1;
                    p->ts[idx].dts = -1;
                }
                found = 1;
            } else {
                cnt++;
            }
        }
        m = p->count_ts;
        m = (m < cnt) ? m : cnt;
        p->count_ts -= m;
    }
    SignalSema(p->sema);
    return 1;
}

static inline void rel(MovieTimeStamp *e) {
    if (e->pts >= 0) {
        e->pts = -1;
        e->dts = -1;
        e->pos = 0;
        e->len = 0;
    }
}

static inline void dec(MovieViBuf *o) {
    s32 c = o->count_ts - 1;

    o->count_ts = c < 0 ? 0 : c;
}

s32 MovieVideo_FindTimestamp(MovieViBuf *o, MovieTimeStamp *b) {
    MovieTimeStamp *e;
    s32 i;
    s32 sz;
    s32 go = 1;
    s32 d;

    i = (o->n_ts + (o->wt_ts - o->count_ts)) % o->n_ts;
    sz = o->n << 11;
    if (o->count_ts > 0) {
        do {
            e = &o->ts[i];
            if (e->len == 0 || b->len == 0) {
                break;
            }
            if (MovieVideo_CheckTs((void *)o, b->pos)) {
                rel(e);
                dec(o);
            } else if ((e->pos + sz - b->pos) % sz < b->len) {
                d = b->pos + b->len - e->pos;
                e->pos = e->pos + d;
                e->len = e->len - d;
                if (e->len == 0) {
                    rel(e);
                    dec(o);
                }
            } else {
                go = 0;
            }
            i = (i + 1) % o->n_ts;
        } while (go);
    }
    return 0;
}

static s32 MovieVideo_CheckTs(MovieViBuf *a0, s32 a1) {
    s32 n;
    s32 r;
    s32 sz;
    s32 found;
    s32 last;
    s32 i;
    MovieTimeStamp *e;

    found = 0;
    n = a0->count_ts;
    r = 0;
    last = a0->wt_ts;
    sz = a0->n << 11;
    if (n > 0) {
        for (i = 0; i < n && found == 0; i++) {
            e = &a0->ts[(i + (a0->n_ts + (last - n))) % a0->n_ts];
            if ((a1 + sz - e->pos) % sz < e->len) {
                found = 1;
                r = 1;
            }
        }
    }
    return r;
}

#define R(a) (*(volatile u32 *)(a))
#define OR(a, b) ((a) | (b))

static s32 MovieVideo_DmaHandler(MovieViBuf *s) {
    s32 v;
    u32 cmd;
    u32 madr;
    u32 qwc;
    u32 tadr;
    u32 chcr;
    u32 ctrl;
    s32 fifo;
    u32 cur;
    s32 same;
    u32 sz;
    s32 n;
    u32 base;
    s32 d;
    u32 end;
    u32 i;
    u32 j;
    u32 a;

    ctrl = s->env.ipubp;
    a = (ctrl >> 16) & 3;
    cmd = ctrl & 0x7F;
    fifo = a + ((ctrl >> 8) & 0xF);
    madr = s->env.d4madr - fifo * 16;
    qwc = s->env.d4qwc + fifo;
    tadr = s->env.d4tadr;
    chcr = OR(s->env.d4chcr, 0x100);
    WaitSema(s->sema);
    if (madr < s->data) {
        qwc = (s->data - madr) >> 4;
        same = 1;
        n = s->n;
        tadr = s->tag & 0x0FFFFFFF;
        sz = n << 11;
        madr += sz;
        if (s->env.d4madr != s->data && s->env.d4madr != s->data + sz) {
            same = 0;
        }
        chcr = (s->env.d4chcr & 0x0FFFFFFF) | ((same ? 0 : 3) << 28) | 0x100;
        d = (n - s->dma_start) % n;
        if (0 > d || d >= s->dma_n) {
            s->dma_start = n - 1;
            s->dma_n++;
        }
    } else {
        n = (*s).n;
        base = s->tag;
        cur = s->env.d4madr;
        end = (base + (n + 1) * 16) & 0x0FFFFFFF;
        i = (cur == end) ? 0 : (cur - s->data) >> 11;
        j = (madr == end) ? 0 : (madr - s->data) >> 11;
        if (i != j) {
            tadr = (base + i * 16) & 0x0FFFFFFF;
            qwc = (s->data + (i << 11) - madr) >> 4;
            same = (s->data + (cur - s->data) % (u32)(n << 11) ==
                           s->data + (((s->dma_start + s->dma_n) % n) << 11))
                           ? 0
                           : 3;
            chcr = (s->env.d4chcr & 0x0FFFFFFF) | (same << 28) | 0x100;
            d = (s32)(j + n - s->dma_start) % n;
            if (0 > d || d >= s->dma_n) {
                s->dma_start = j;
                s->dma_n++;
            }
        }
    }
    if (s->env.d3madr && s->env.d3qwc) {
        R(0x1000B010) = s->env.d3madr;
        R(0x1000B020) = s->env.d3qwc;
        v = s->env.d3chcr | 0x100;
        DIntr();
        R(0x1000F590) = R(0x1000F520) | 0x10000;
        R(0x1000B000) = v;
        R(0x1000F590) = R(0x1000F520) & ~0x10000;
        EIntr();
    }
    if (s->dma_n) {
        while ((s32)R(0x10002010) < 0)
            ;
        R(0x10002000) = cmd;
        while ((s32)R(0x10002010) < 0)
            ;
    }
    R(0x1000B410) = madr;
    R(0x1000B430) = tadr;
    R(0x1000B420) = qwc;
    if (s->dma_n) {
        DIntr();
        R(0x1000F590) = R(0x1000F520) | 0x10000;
        R(0x1000B400) = chcr;
        R(0x1000F590) = R(0x1000F520) & ~0x10000;
        EIntr();
    }
    R(0x10002010) = s->env.ipuctrl;
    s->is_active = 1;
    SignalSema(s->sema);
    return 1;
}

#define R(a) (*(volatile u32 *)(a))

static s32 MovieVideo_Reset(MovieViBuf *s) {
    WaitSema(s->sema);
    s->is_active = 0;
    DIntr();
    R(0x1000F590) = R(0x1000F520) | 0x10000;
    R(0x1000B400) = 5;
    R(0x1000F590) = R(0x1000F520) & ~0x10000;
    EIntr();
    s->env.d4madr = R(0x1000B410);
    s->env.d4tadr = R(0x1000B430);
    s->env.d4qwc = R(0x1000B420);
    s->env.d4chcr = R(0x1000B400);
    while (R(0x10002010) & 0xF0)
        ;
    DIntr();
    R(0x1000F590) = R(0x1000F520) | 0x10000;
    R(0x1000B000) = 0;
    R(0x1000F590) = R(0x1000F520) & ~0x10000;
    EIntr();
    s->env.d3madr = R(0x1000B010);
    s->env.d3qwc = R(0x1000B020);
    s->env.d3chcr = R(0x1000B000);
    s->env.ipubp = R(0x10002020);
    s->env.ipuctrl = R(0x10002010);
    SignalSema(s->sema);
    return 1;
}

#define R(a) (*(volatile u32 *)(a))

static s32 MovieVideo_IpuHandler(MovieViBuf *f) {
    u32 chcr, madr;
    s32 isNew = 0;
    u64 hi;
    u32 e;
    s32 id, consume, rs, rn, i, last;

    WaitSema(f->sema);
    if (f->is_active == 0) {
        return 0;
    }
    DIntr();
    R(0x1000F590) = R(0x1000F520) | 0x10000;
    R(0x1000B400) = 5;
    R(0x1000F590) = R(0x1000F520) & ~0x10000;
    EIntr();
    chcr = R(0x1000B400);
    madr = R(0x1000B410);
    if (madr == ((f->tag + (f->n + 1) * 16) & 0x0FFFFFFF)) {
        id = 0;
    } else {
        id = (madr - f->data) >> 11;
    }
    consume = (id + f->n - f->dma_start) % f->n;
    f->dma_start = (f->dma_start + consume) % f->n;
    f->dma_n -= consume;
    rs = (f->dma_start + f->dma_n) % f->n;
    rn = f->read_bytes / 2048;
    f->read_bytes = f->read_bytes % 2048;
    if (rn > 0) {
        isNew = 1;
        last = (f->n + (f->dma_start + f->dma_n - 1)) % f->n;
        ((u64 *)f->tag)[last * 2] = ((u64)(f->data + last * 0x800) << 32) | 0x30000080;
    }
    for (i = 0; i < rn; i++) {
        hi = (u64)(f->data + rs * 0x800) << 32;
        if (i == rn - 1) {
            e = 0;
        } else {
            e = 3;
        }
        ((u64 *)f->tag)[rs * 2] = hi | ((u64)e << 28) | 0x80;
        rs = (rs + 1) % f->n;
    }
    f->dma_n += rn;
    if (f->dma_n != 0) {
        if (isNew) {
            chcr = (chcr & 0x0FFFFFFF) | 0x30000000;
        }
        DIntr();
        R(0x1000F590) = R(0x1000F520) | 0x10000;
        R(0x1000B400) = chcr | 0x100;
        R(0x1000F590) = R(0x1000F520) & ~0x10000;
        EIntr();
    }
    SignalSema(f->sema);
    return 1;
}

static void MovieVideo_GetSpace(MovieViBuf *s, s32 *a1, s32 *a2, s32 *a3, s32 *a4) {
    s32 b, a, r, n;

    WaitSema(s->sema);
    a = s->dma_n;
    b = s->read_bytes;
    r = (s32)((u8 *)((s->dma_start + a) * 0x800) + b) % s->buff_size;
    n = (s->n - 2 - a) * 0x800 - b;
    if (s->buff_size - r >= n) {
        *a1 = s->data + r;
        *a2 = n;
        *a3 = 0;
        *a4 = 0;
    } else {
        *a1 = s->data + r;
        *a2 = s->buff_size - r;
        *a3 = s->data;
        *a4 = n - (s->buff_size - r);
    }
    SignalSema(s->sema);
}

static s32 MovieVideo_Clear(MovieViBuf *p) {
    s32 i;

    p->dma_start = 0;
    p->dma_n = 0;
    p->read_bytes = 0;
    p->is_active = 1;
    p->total_bytes = 0;
    p->env.d4madr = 0;
    p->env.d4tadr = 0;
    p->env.d4qwc = 0;
    p->env.d4chcr = 0;
    for (i = 0; i < p->n; i++) {
        ((u64 *)p->tag)[i * 2] = ((u64)(p->data + i * 0x800) << 32) | 0x30000080;
    }
    ((u64 *)p->tag)[i * 2] = ((u64)(p->tag & 0x0FFFFFFF) << 32) | 0x20000000;
    *(volatile s32 *)0x1000B420 = 0;
    *(volatile s32 *)0x1000B410 = p->data & 0x0FFFFFFF;
    *(volatile s32 *)0x1000B430 = p->tag & 0x0FFFFFFF;
    DIntr();
    *(volatile s32 *)0x1000F590 = *(volatile s32 *)0x1000F520 | 0x10000;
    *(volatile s32 *)0x1000B400 = 5;
    *(volatile s32 *)0x1000F590 = *(volatile s32 *)0x1000F520 & ~0x10000;
    EIntr();
    return 1;
}

s32 MovieVideo_Create(void *o0, u32 addr0, void *tags0, s32 n, MovieTimeStamp *e, s32 cnt) {
    u32 t;
    MovieViBuf *o;
    s32 addr;
    Dword2 *tags;
    s32 i;
    struct SemaParam sp;
    s32 a;
    s32 b;

    o = o0;
    tags = tags0;
    t = (u32)tags0 & 0x0FFFFFFF;
    addr = addr0;
    o->data = addr;
    o->tag = t | 0x20000000;
    o->n = n;
    o->dma_start = 0;
    o->dma_n = 0;
    o->read_bytes = 0;
    o->buff_size = n << 11;
    o->is_active = 1;
    o->total_bytes = 0;
    o->ts = e;
    o->n_ts = cnt;
    o->count_ts = 0;
    o->wt_ts = 0;
    for (i = 0; i < cnt; i++) {
        o->ts[i].pts = -1;
        o->ts[i].dts = -1;
        o->ts[i].pos = 0;
        o->ts[i].len = 0;
    }
    sp.initCount = 1;
    sp.maxCount = 1;
    o->sema = CreateSema(&sp);
    for (i = 0; i < o->n; i++) {
        tags[i].a = ((u64)(u32)addr << 32) | 0x30000080;
        addr += 0x800;
    }
    tags[i].a = ((u64)t << 32) | 0x20000000;
    *(volatile s32 *)0x1000B420 = 0;
    *(volatile s32 *)0x1000B410 = o->data & 0x0FFFFFFF;
    *(volatile s32 *)0x1000B430 = o->tag & 0x0FFFFFFF;
    DIntr();
    b = *(s32 *)0x1000F520;
    a = b | 0x10000;
    *(s32 *)0x1000F590 = a;
    *(s32 *)0x1000B400 = 5;
    *(s32 *)0x1000F590 = (s32)(*(s32 *)0x1000F520 & 0xFFFEFFFF);
    EIntr();
    return 1;
}

static inline void dma_MovieAudio_Transfer(s32 src, s32 dst, s32 size) {
    Dma_MovieAudio_Transfer d;
    s32 id;

    d.src = src;
    d.dst = dst;
    d.size = size;
    d.attr = 0;
    FlushCache(0);
    id = sceSifSetDma(&d, 1);
    while (sceSifDmaStat(id) >= 0) {
    }
}

s32 MovieAudio_Transfer(s32 p1, s32 n1, s32 p2, s32 n2, s32 s1, s32 l1, s32 s2, s32 l2) {
    s32 e;

    if (n1 + n2 < l1 + l2) {
        e = (l1 + l2) - (n1 + n2);
        if (e >= l2) {
            l1 -= e - l2;
            l2 = 0;
        } else {
            l2 -= e;
        }
    }
    if (l1 >= n1) {
        if (n1 > 0) {
            dma_MovieAudio_Transfer(s1, p1, n1);
        }
        if (l1 - n1 > 0) {
            dma_MovieAudio_Transfer(s1 + n1, p2, l1 - n1);
        }
        if (l2 > 0) {
            dma_MovieAudio_Transfer(s2, p2 + l1 - n1, l2);
        }
    } else if (l2 >= n1 - l1) {
        if (l1 > 0) {
            dma_MovieAudio_Transfer(s1, p1, l1);
        }
        if (n1 - l1 > 0) {
            dma_MovieAudio_Transfer(s2, p1 + l1, n1 - l1);
        }
        if (l2 - (n1 - l1) > 0) {
            dma_MovieAudio_Transfer(s2 + n1 - l1, p2, l2 - (n1 - l1));
        }
    } else {
        if (l1 > 0) {
            dma_MovieAudio_Transfer(s1, p1, l1);
        }
        if (l2 > 0) {
            dma_MovieAudio_Transfer(s2, p1 + l1, l2);
        }
    }
    return l1 + l2;
}

static s32 MovieAudio_Send(MovieAudioDec *s) {
    s32 r;
    s32 src, n1, src2, n2;
    s32 b, t, d, m1, m2, q;

    r = 0;
    switch (s->state) {
    case 0:
        return 0;
    case 1:
        src = s->iop_buf + s->total_sent % s->iop_buf_size;
        n1 = s->iop_buf_size - s->total_sent;
        src2 = 0;
        n2 = 0;
        break;
    case 2:
        b = s->iop_buf;
        t = sceSdRemote(1, 0x8100, 0, 0) & 0xFFFFFF;
        src = s->iop_buf_size;
        t -= b;
        t = (t + src - s->iop_pos - 0x400) % src;
        t = t / 1024 * 1024;
        n1 = src - s->iop_pos;
        if (!(n1 < t)) {
            src = b + s->iop_pos;
            n1 = t;
            src2 = 0;
            n2 = 0;
        } else {
            src2 = s->iop_buf;
            n2 = t - n1;
            src = src2 + s->iop_pos;
        }
        break;
    case 3:
        return 0;
    }
    d = s->data + (s->size + (s->put - s->count)) % s->size;
    q = s->count / 1024 * 1024;
    m1 = s->data + s->size - d;
    if (q < m1) {
        m1 = q;
    }
    m2 = q - m1;
    if (n1 + n2 >= 0x400 && m1 + m2 >= 0x400) {
        r = MovieAudio_Transfer(src, n1, src2, n2, d, m1, s->data, m2);
    }
    s->count -= r;
    s->total_sent += r;
    s->iop_pos = (s->iop_pos + r) % s->iop_buf_size;
    return r;
}

void MovieAudio_GetSpace(MovieAudioDec *s, s32 *a1, s32 *a2, s32 *a3, s32 *a4) {
    s32 n;

    if (s->state == 0) {
        *a1 = s->hdr_count + (s32)s + 4;
        *a2 = 0x28 - s->hdr_count;
        *a3 = s->data;
        *a4 = s->size;
        return;
    }
    n = s->size - s->count;
    if (s->size - s->put >= n) {
        *a1 = s->data + s->put;
        *a2 = n;
        *a3 = 0;
        *a4 = 0;
    } else {
        *a1 = s->data + s->put;
        *a2 = s->size - s->put;
        *a3 = s->data;
        *a4 = n - (s->size - s->put);
    }
}

s32 MovieAudio_Reset(MovieAudioDec *p) {
    sceSdRemote(1, 0x8010, 0xF80, 0);
    sceSdRemote(1, 0x8010, 0x1080, 0);
    sceSdRemote(1, 0x8010, 0xF81, 0);
    sceSdRemote(1, 0x8010, 0x1081, 0);
    sceSdRemote(1, 0x8010, 0xD81, 0);
    sceSdRemote(1, 0x8010, 0xE81, 0);
    sceSdRemote(1, 0x8010, 0x980, 0);
    sceSdRemote(1, 0x8010, 0xA80, 0);
    sceSdRemote(1, 0x8010, 0x981, 0);
    sceSdRemote(1, 0x8010, 0xA81, 0);
    sceSdRemote(1, 0x80E0, 0, 2, 0, 0);
    sceSdRemote(1, 0x80E0, 1, 2, 0, 0);
    p->state = 0;
    p->hdr_count = 0;
    p->put = 0;
    p->count = 0;
    p->total_bytes = 0;
    p->total_sent = 0;
    p->iop_pos = 0;
    p->iop_pause_pos = 0;
    return 0;
}

s32 MovieAudio_Create(MovieAudioDec *a, s32 a1, s32 a2, s32 a3) {
    Dma_MovieAudio_Create d;
    s32 id;
    s32 v;

    a->state = 0;
    a->hdr_count = 0;
    a->data = a1;
    a->put = 0;
    a->count = 0;
    a->size = a2;
    a->total_bytes = 0;
    a->total_sent = 0;
    a->iop_buf_size = a3;
    a->iop_pos = 0;
    a->iop_pause_pos = 0;
    a->iop_buf = sceSifAllocIopHeap(a3);
    if (a->iop_buf < 0) {
        return 0;
    }
    a->iop_zero = sceSifAllocIopHeap(0x800);
    if (a->iop_zero < 0) {
        return 0;
    }
    memset(D_004BD6C0, 0, 0x800);
    v = a->iop_zero;
    d.src = D_004BD6C0;
    d.dst = v;
    d.size = 0x800;
    d.attr = 0;
    FlushCache(0);
    id = sceSifSetDma(&d, 1);
    while (sceSifDmaStat(id) >= 0) {
    }
    v = movie_params.volume;
    for (id = 0; id < 2; id++) {
        sceSdRemote(1, 0x8010, id | 0x980, v);
        sceSdRemote(1, 0x8010, id | 0xA80, v);
    }
    return 1;
}

s32 MovieCb_AudioStream(s32 a0, sceMpegCbDataStr *h, u8 *buf0) {
    u8 *D2;
    s32 t;
    u8 *buf;
    u8 *src;
    s32 rest;
    s32 total;
    u8 *D1;
    s32 n;
    s32 N1;
    s32 m;
    s32 size;
    u8 *end;
    u8 *d1;
    u8 *d2;
    s32 n1;
    s32 n2;
    u32 k;
    s32 left;

    buf = buf0;
    src = h->data + 4;
    size = *(s32 *)(buf + 0x50008);
    end = buf + size;
    if (src >= end) {
        src -= size;
    }
    n = end - src;
    m = h->len - 4;
    n = (m < n) ? m : n;
    rest = m - n;
    MovieAudio_GetSpace(&audio_dec, (void *)&d1, &n1, (void *)&d2, &n2);
    total = n + rest;
    D2 = d2;
    N1 = n1;
    D1 = d1;
    if (N1 + n2 < total) {
        total = 0;
    } else if (n >= N1) {
        memcpy(D1, src, N1);
        memcpy(D2, src + N1, n - N1);
        memcpy(D2 + n - N1, buf, rest);
    } else {
        t = N1 - n;
        if (rest >= t) {
            memcpy(D1, src, n);
            memcpy(D1 + n, buf, t);
            memcpy(D2, buf + N1 - n, rest - t);
        } else {
            memcpy(D1, src, n);
            memcpy(D1 + n, buf, rest);
        }
    }
    left = total;
    if (audio_dec.state == 0) {
        k = 0x28 - audio_dec.hdr_count;
        k = (k < (u32)total) ? k : total;
        audio_dec.hdr_count += k;
        if ((u32)audio_dec.hdr_count >= 0x28U) {
            audio_dec.state = 1;
        }
        left -= k;
    }
    audio_dec.put = (audio_dec.put + left) % audio_dec.size;
    audio_dec.count += left;
    audio_dec.total_bytes += left;
    return total > 0;
}

s32 MovieCb_VideoStream(s32 a0, sceMpegCbDataStr *p, u8 *buf) {
    s32 pb;
    s32 r;
    u8 *bb;
    u32 n1;
    s32 n2;
    s32 pa;
    s32 total;
    u8 *src;
    s32 n;
    u32 len;
    s32 a;
    s32 b;
    s32 an;
    s32 bn;
    MovieTimeStamp e;

    src = p->data;
    len = p->len;
    bb = buf;
    n1 = bb + *(s32 *)(bb + 0x50008) - src;
    n1 = len < n1 ? len : n1;
    n2 = len - n1;
    MovieVideo_GetSpace(&video_dec.vibuf, &a, &an, &b, &bn);
    n = an;
    total = n1 + n2;
    pa = ((u32)a & 0x0FFFFFFF) | 0x20000000;
    pb = ((u32)b & 0x0FFFFFFF) | 0x20000000;
    if (n + bn < total) {
        total = 0;
    } else if ((s32)n1 >= n) {
        memcpy((void *)pa, src, n);
        memcpy((void *)pb, (void *)((s32)src + n), n1 - n);
        memcpy((void *)(pb + n1 - n), bb, n2);
    } else {
        r = n - n1;
        if (n2 >= r) {
            memcpy((void *)pa, src, n1);
            memcpy((void *)(pa + n1), bb, r);
            memcpy((void *)pb, (void *)((s32)bb + n - n1), n2 - r);
        } else {
            memcpy((void *)pa, src, n1);
            memcpy((void *)(pa + n1), bb, n2);
        }
    }
    if (total > 0) {
        {
            s64 ta = p->pts;
            s64 tb = p->dts;

            e.pts = ta;
            e.dts = tb;
        }
        e.pos = a - video_dec.vibuf.data;
        e.len = total;
        WaitSema(video_dec.vibuf.sema);
        if (video_dec.vibuf.count_ts < video_dec.vibuf.n_ts) {
            MovieVideo_FindTimestamp(&video_dec.vibuf, (void *)&e);
            video_dec.vibuf.ts[video_dec.vibuf.wt_ts].pts = e.pts;
            video_dec.vibuf.ts[video_dec.vibuf.wt_ts].dts = e.dts;
            video_dec.vibuf.ts[video_dec.vibuf.wt_ts].pos = e.pos;
            video_dec.vibuf.ts[video_dec.vibuf.wt_ts].len = e.len;
            video_dec.vibuf.count_ts++;
            video_dec.vibuf.wt_ts = (video_dec.vibuf.wt_ts + 1) % video_dec.vibuf.n_ts;
        }
        SignalSema(video_dec.vibuf.sema);
    }
    WaitSema(video_dec.vibuf.sema);
    video_dec.vibuf.read_bytes += total;
    video_dec.vibuf.total_bytes += total;
    SignalSema(video_dec.vibuf.sema);
    return total > 0;
}

void Movie_IdleThread(void) {
loop_1:
    RotateThreadReadyQueue(1);
    goto loop_1;
}

void Movie_Shutdown(void) {
    s32 temp_4;
    s32 temp_5;
    s32 var_16;

    TerminateThread((movie_stream.decode_thread));
    DeleteThread((movie_stream.decode_thread));
    TerminateThread((movie_stream.idle_thread));
    DeleteThread((movie_stream.idle_thread));
    DisableDmac(2);
    RemoveDmacHandler(2, (video_dec.hid_endimage));
    DisableIntc(2);
    RemoveIntcHandler(2, (video_dec.hid_vblank));
    DIntr();
    temp_5 = *(s32 *)0x1000F520;
    temp_4 = temp_5 | 0x10000;
    *(s32 *)0x1000F590 = temp_4;
    *(s32 *)0x1000B400 = 5;
    *(s32 *)0x1000F590 = (s32)(*(s32 *)0x1000F520 & 0xFFFEFFFF);
    EIntr();
    *(s32 *)0x1000B420 = 0;
    *(s32 *)0x1000B410 = 0;
    *(s32 *)0x1000B430 = 0;
    DeleteSema((video_dec.vibuf.sema));
    sceMpegDelete(&video_dec);
    if (sceSifFreeSysMemory((audio_dec.iop_buf)) < 0) {
        printf(movie_rodata_00201920, movie_rodata_00201940, 0x407);
    }
    if (sceSifFreeSysMemory((audio_dec.iop_zero)) < 0) {
        printf(movie_rodata_00201920, movie_rodata_00201940, 0x409);
    }
    var_16 = 0;
    do {
        sceSdRemote(1, 0x8010, var_16 | 0x980, 0);
        sceSdRemote(1, 0x8010, var_16 | 0xA80, 0);
        var_16 += 1;
    } while (var_16 < 2);
    if (movie_stream.file.is_on_cd != 0) {
        do {
        } while (!sceCdStStop() != 0);
        if (sceSifFreeSysMemory((movie_stream.file.iop_buf)) < 0) {
            printf(movie_rodata_00201920, movie_rodata_00201940, 0xF6F);
        }
    } else {
        sceClose((movie_stream.file.fd));
    }
}

void Movie_Init(const char *path) {
    MovieReadBuf *rb;
    s32 c;
    s32 b;
    s32 a;
    s32 i;
    TP tp;

    *(volatile s32 *)0x1000E000 |= 3;
    *(volatile s32 *)0x1000E010 = 4;
    rb = movie_bufs.read_buf;
    rb->count = 0;
    rb->put = 0;
    rb->size = 0x50000;
    a = movie_bufs.timestamps;
    b = movie_bufs.video_tags;
    c = movie_bufs.video_data;
    sceMpegCreate(&video_dec.mpeg, (void *)movie_bufs.mpeg_work, 0x13C768);
    sceMpegAddCallback(&video_dec.mpeg, 0, MovieCb_Nop, 0);
    sceMpegAddCallback(&video_dec.mpeg, 1, MovieCb_AudioYield, 0);
    sceMpegAddCallback(&video_dec.mpeg, 2, MovieCb_Error, 0);
    sceMpegAddCallback(&video_dec.mpeg, 3, MovieCb_Nodata, 0);
    sceMpegAddCallback(&video_dec.mpeg, 4, MovieCb_Audio, 0);
    sceMpegAddCallback(&video_dec.mpeg, 5, MovieCb_Image, 0);
    video_dec.state = 0;
    MovieVideo_Create(&video_dec.vibuf, c, (void *)b, 0x80, (void *)a, 0x280);
    MovieAudio_Create(&audio_dec, movie_bufs.audio_data, 0xC000, 0x6000);
    sceMpegAddStrCallback(&video_dec.mpeg, 0, 0, MovieCb_VideoStream, movie_bufs.read_buf);
    if (movie_sdata_00201E70 != 0) {
        sceMpegAddStrCallback(&video_dec.mpeg, 2, 0, MovieCb_AudioStream, movie_bufs.read_buf);
    }
    vo_buf.count = 0;
    vo_buf.write = 0;
    vo_buf.data = (u8 *)((movie_bufs.images & 0x0FFFFFFF) | 0x20000000);
    vo_buf.size = 5;
    vo_buf.tag = movie_bufs.vo_tags;
    vo_buf.tag[0].status = 0;
    vo_buf.tag[1].status = 0;
    vo_buf.tag[2].status = 0;
    vo_buf.tag[3].status = 0;
    vo_buf.tag[4].status = 0;
    for (i = 0; i < vo_buf.size; i++) {
        Movie_SetupDisplayPackets(
                &movie_display, (u32)vo_buf.tag[i].v0, ((s32)vo_buf.data + i * 0x118000), 0, i);
        Movie_SetupDisplayPackets(
                &movie_display, (u32)vo_buf.tag[i].v1, ((s32)vo_buf.data + i * 0x118000), 1, i);
    }
    tp.entry = Movie_IdleThread;
    tp.stack = (void *)movie_bufs.idle_stack;
    tp.stackSize = 0x800;
    tp.initPriority = 1;
    tp.gpReg = &_gp;
    tp.option = 0;
    movie_stream.idle_thread = CreateThread(&tp);
    StartThread(movie_stream.idle_thread, NULL);
    tp.entry = Movie_DecodeWrap;
    tp.stack = (void *)movie_bufs.decode_stack;
    tp.stackSize = 0x4000;
    tp.initPriority = 1;
    tp.gpReg = &_gp;
    tp.option = 0;
    movie_stream.decode_thread = CreateThread(&tp);
    StartThread(movie_stream.decode_thread, &video_dec);
    while (!MovieFile_Open(&movie_stream.file, path) != 0) {
        printf("Can't Open file %s\n", path);
    }
    video_dec.hid_vblank = AddIntcHandler(2, Movie_DisplayHandler, 0);
    EnableIntc(2);
    video_dec.hid_endimage = AddDmacHandler(2, Movie_VblankHandler, 0);
    EnableDmac(2);
}

static inline s32 imin(s32 a, s32 b) {
    if (a < b) {
        return a;
    }
    return b;
}

s32 Movie_ReadLoop(MovieVideoDec *p, MovieReadBuf *buf, MovieStrFile *q, s32 (*cb)(void)) {
    u8 *src;
    s32 started;
    s32 rem2;
    s32 trig;
    s32 rem;
    u32 v;
    u8 *dst;
    s32 n;
    s32 m;
    s32 d;
    s32 c;
    s32 ok;
    s32 done;

    started = 0;
    trig = 0;
    rem = q->size;
    rem2 = rem;
    while (rem2 > 4 && p->state != 3) {
        if (cb != NULL && trig == 0 && p->mpeg.frameCount > 10 && cb() != 0) {
            trig = 1;
            movie_fade.start_frame = p->mpeg.frameCount;
        }
        if (trig != 0 && p->mpeg.frameCount > 10) {
            d = p->mpeg.frameCount - movie_fade.start_frame;
            if (movie_fade.frames == 0 || d >= movie_fade.frames) {
                video_dec.state = 1;
            } else {
                movie_fade.alpha = d * 127 / movie_fade.frames;
                if (movie_sdata_00201E70 != 0) {
                    v = movie_params.volume -
                        (u32)(movie_params.volume * d) / (u32)movie_fade.frames;
                    if (v > 0x3FFF) {
                        v = 0;
                    }
                    SndDrv_SetPan(0, v, v);
                    SndDrv_SetPan(1, v, v);
                }
            }
        }
        c = buf->size - buf->count;
        if (c != 0) {
            src = buf->data + buf->put;
        }
        if (rem > 0 && c >= 0x10000) {
            n = MovieFile_Read(
                    q, (void *)(src), (s32)(0x10000), q->fp.lsn + (q->size - rem) / 0x800);
            m = imin(n, buf->size - buf->count);
            rem -= n;
            buf->put = (buf->put + m) % buf->size;
            buf->count += m;
        }
        RotateThreadReadyQueue(1);
        c = buf->count;
        if (c != 0) {
            dst = buf->data + (buf->size + (buf->put - c)) % buf->size;
        }
        if (c > 0) {
            n = sceMpegDemuxPssRing(p, dst, c, buf, buf->size);
            m = imin(n, buf->count);
            rem2 -= n;
            buf->count -= m;
        }
        if (started == 0 && vo_buf.count == vo_buf.size) {
            if (movie_sdata_00201E70 != 0) {
                ok = !(audio_dec.total_sent < audio_dec.iop_buf_size);
            } else {
                ok = 1;
            }
            if (ok) {
                while (sceGsSyncV(0) == 1) {
                }
                movie_sbss_002023EC = 1;
                movie_sbss_00202400 = 0;
                movie_sbss_002023F0 = 0;
                if (movie_sdata_00201E70 != 0) {
                    sceSdRemote(1, 0x8010, 0x800, 0xC0);
                    sceSdRemote(1, 0x8010, 0x801, 0xC);
                    sceSdRemote(1, 0x80E0, 0, 0x10, audio_dec.iop_buf,
                            audio_dec.iop_buf_size / 1024 * 1024);
                    sceSdRemote(1, 0x8010, 0xF80, 0x7FFF);
                    sceSdRemote(1, 0x8010, 0x1080, 0x7FFF);
                    sceSdRemote(1, 0x8010, 0xF81, 0x7FFF);
                    sceSdRemote(1, 0x8010, 0x1081, 0x7FFF);
                    sceSdRemote(1, 0x8010, 0xD81, 0x7FFF);
                    sceSdRemote(1, 0x8010, 0xE81, 0x7FFF);
                    sceSdRemote(1, 0x8010, 0x980, movie_params.volume);
                    sceSdRemote(1, 0x8010, 0xA80, movie_params.volume);
                    sceSdRemote(1, 0x8010, 0x981, movie_params.volume);
                    sceSdRemote(1, 0x8010, 0xA81, movie_params.volume);
                    audio_dec.state = 2;
                }
                started = 1;
            }
        }
    }
    while (isZero(MovieVideo_PutData((void *)p))) {
        RotateThreadReadyQueue(1);
    }
    goto check;
    do {
        RotateThreadReadyQueue(1);
check:
        v = 0;
        WaitSema(p->vibuf.sema);
        rem = p->vibuf.read_bytes + (p->vibuf.dma_n << 11);
        SignalSema(p->vibuf.sema);
        if (rem == 0 && sceMpegIsRefBuffEmpty(p) != 0) {
            v = 1;
        }
    } while (v == 0 && p->state != 3);
    movie_sbss_002023EC = 0;
    movie_sbss_00202400 = 0;
    if (movie_sdata_00201E70 != 0) {
        MovieAudio_Reset(&audio_dec);
    }
    return 1;
}

s32 Movie_PlayFile(const char *path, s32 (*b)(void)) {
    s32 r;

    Movie_Init(path);
    r = Movie_ReadLoop(&video_dec, movie_bufs.read_buf, &movie_stream.file, b);
    Movie_Shutdown();
    return r;
}

static inline s32 al(u32 size) {
    u8 *p = (u8 *)((movie_arena.cur + 0x3F) & ~0x3F);

    if (movie_arena.end < (u32)(p + size)) {
        p = 0;
    } else {
        movie_arena.cur = (u32)(p + size);
    }
    return (s32)p;
}

s32 Movie_Start(const char *path, s32 arg1, s32 arg2, s32 (*arg3)(void), s32 arg4, s16 arg5,
        s16 arg6, s16 arg7) {
    movie_arena.base = arg1;
    movie_arena.cur = arg1;
    movie_arena.end = arg1 + arg2 - 1;
    if ((movie_bufs.idle_stack = al(0x800)) == 0) {
        return -1;
    }
    if ((movie_bufs.decode_stack = al(0x4000)) == 0) {
        return -1;
    }
    if ((movie_bufs.mpeg_work = al(0x13C768)) == 0) {
        return -1;
    }
    if ((movie_bufs.audio_data = al(0xC000)) == 0) {
        return -1;
    }
    if ((movie_bufs.video_data = al(0x40000)) == 0) {
        return -1;
    }
    if ((movie_bufs.video_tags = al(0x810)) == 0) {
        return -1;
    }
    if ((movie_bufs.images = al(0x578000)) == 0) {
        return -1;
    }
    if ((movie_bufs.vo_tags = (VoTag *)al(0x10AF40)) == 0) {
        return -1;
    }
    if ((movie_bufs.timestamps = al(0x3C00)) == 0) {
        return -1;
    }
    if ((movie_bufs.unk_24 = al(0x100)) == 0) {
        return -1;
    }
    if ((movie_bufs.read_buf = (MovieReadBuf *)al(0x5000C)) == 0) {
        return -1;
    }
    movie_params.dy = arg7;
    movie_params.omode = arg5;
    movie_params.dx = arg6;
    Movie_InitDisplay(&movie_display, 0, 0, 0x280, 0x1C0, 0x280, 0x1C0);
    Movie_ClearScreen(&movie_display, 0);
    if ((u32)arg4 > 0x3FFF) {
        arg4 = 0x3FFF;
    }
    movie_params.volume = arg4;
    Movie_PlayFile(path, arg3);
    Movie_ClearScreen(&movie_display, 0);
    movie_fade.r = 0;
    movie_fade.g = 0;
    movie_fade.b = 0;
    movie_fade.alpha = 0;
    movie_fade.frames = 0;
    movie_fade.start_frame = 0;
    memset(movie_fade.colour_regs, 0, 0x28);
    return 0;
}
