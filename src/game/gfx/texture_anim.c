#include "game/texture.h"
#include "game/core.h"
#include "game/gfx.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/model.h"

TexAnimState tex_anim_state;

#define SET_PRIM(prim, iip, tme, fge, abe, aa1, fst, ctxt, fix)                                    \
    ((u64)(prim) | ((u64)(iip) << 3) | ((u64)(tme) << 4) | ((u64)(fge) << 5) | ((u64)(abe) << 6) | \
            ((u64)(aa1) << 7) | ((u64)(fst) << 8) | ((u64)(ctxt) << 9) | ((u64)(fix) << 10))
#define SET_TAG(nloop, eop, pre, prim, flg, nreg)                                   \
    ((u64)(nloop) | ((u64)(eop) << 15) | ((u64)(pre) << 46) | ((u64)(prim) << 47) | \
            ((u64)(flg) << 58) | ((u64)(nreg) << 60))

void Gfx_InitGifTagTables(void) {
    Qword giftag;
    s32 i;
    s32 iip;
    s32 tme;
    s32 fge;
    s32 abe_in;
    s32 aa1_in;
    s32 aa1;
    s32 abe;
    u32 prim;

    if (tex_anim_tables_ready == 0) {
        giftag.d[1] = 0x412;
        for (i = 0; i < 40; i++) {
            for (iip = 0; iip < 2; iip++) {
                for (tme = 0; tme < 2; tme++) {
                    for (fge = 0; fge < 2; fge++) {
                        for (abe_in = 0; abe_in < 2; abe_in++) {
                            for (aa1_in = 0; aa1_in < 2; aa1_in++) {
                                aa1 = aa1_in;
                                abe = abe_in;
                                if (abe_in) {
                                    aa1 = 0;
                                }
                                if (aa1) {
                                    abe = 1;
                                }
                                prim = SET_PRIM(4, iip, tme, fge, abe, aa1, 0, 0, 0);
                                giftag.d[0] = SET_TAG(i, 1, 1, prim, 0, 3);
                                model_emit_bss_0042DDC0[(i << 5) | (iip << 4) | (tme << 3) |
                                                        (fge << 2) | (abe_in << 1) | aa1_in][0] =
                                        giftag;
                                prim = SET_PRIM(5, iip, tme, fge, abe, aa1, 0, 0, 0);
                                giftag.d[0] = SET_TAG(i, 1, 1, prim, 0, 3);
                                model_emit_bss_0042DDC0[(i << 5) | (iip << 4) | (tme << 3) |
                                                        (fge << 2) | (abe_in << 1) | aa1_in][1] =
                                        giftag;
                            }
                        }
                    }
                }
            }
            giftag.d[0] = SET_TAG(i, 1, 1, 0x25C, 0, 3);
            model_emit_bss_0042D8C0[i][0] = giftag;
            giftag.d[0] = SET_TAG(i, 1, 1, 0x25D, 0, 3);
            model_emit_bss_0042D8C0[i][1] = giftag;
        }
        tex_anim_tables_ready = 1;
        model_emit_sbss_00202008 = model_draw_sbss_00201F48;
    }
}

void TexAnim_DrawFrame(TexAnim *anim, s32 layer, TexAnimFrame *frame, TexAnimLayer *lay) {
    SpriteRect rect;
    s32 im;
    f32 sx, sy, ox, oy;
    f32 wu0, wv0, wu1, wv1;
    f32 u0, u1, x0, x1;
    s32 i, j, i1m;
    u64 alpha;
    u64 pabe;

    pabe = frame->pabe;
    memset(&rect, 0, 0x50);
    rect.gouraud = 1;
    rect.textured = 1;
    alpha = (u64)frame->alpha.a | ((u64)frame->alpha.b << 2) | ((u64)frame->alpha.c << 4) |
            ((u64)frame->alpha.d << 6) | ((u64)frame->alpha_fix << 32);
    if (layer == 0) {
        rect.blend = 0;
    } else {
        rect.blend = 1;
    }
    GsPkt_BeginAD();
    GsPkt_SetReg(0x42, alpha);
    GsPkt_SetReg(0x49, pabe);
    GsPkt_Flush();
    Tex_BindFlush(lay->texture);
    rect.color = frame->color;
    if (lay->wave != 0) {
        sx = u2f(anim->width) / 4.0f;
        sy = u2f(anim->height) / 4.0f;
        ox = lay->size_u / 4.0f;
        oy = lay->size_v / 4.0f;
        for (i = 0; i < 4; i++) {
            j = 0;
            im = i % 4;
            i1m = (i + 1) % 4;
            u0 = sx * i;
            x0 = ox * i;
            u1 = sx * (i + 1);
            x1 = ox * (i + 1);
            for (; j < 4; j++) {
                wu0 = sinf(WRAP(lay->phase_u + im));
                wv0 = sinf(WRAP(lay->phase_v + j % 4));
                wu1 = sinf(WRAP(lay->phase_u + i1m));
                wv1 = sinf(WRAP(lay->phase_v + (j + 1) % 4));
                wu0 *= wu0;
                wu1 *= wu1;
                wv0 *= wv0;
                wv1 *= wv1;
                wu0 *= frame->wave_u;
                wu1 *= frame->wave_u;
                wv0 *= frame->wave_v;
                wv1 *= frame->wave_v;
                rect.x0 = (s32)((0x800 - (s32)((u32)anim->width >> 1)) + u0) << 4;
                rect.y0 = (s32)((0x800 - (s32)((u32)anim->height >> 1)) + sy * j) << 4;
                rect.z0 = 0;
                rect.x1 = (s32)((0x800 - (s32)((u32)anim->width >> 1)) + u1) << 4;
                rect.y1 = (s32)((0x800 - (s32)((u32)anim->height >> 1)) + sy * (j + 1)) << 4;
                rect.z1 = 0;
                rect.u0 = wu0 + (lay->u + x0);
                rect.v0 = wv0 + (lay->v + oy * j);
                rect.u1 = wu1 + (lay->u + x1);
                rect.v1 = wv1 + (lay->v + oy * (j + 1));
                Draw_Sprite(&rect);
            }
        }
    } else {
        rect.x0 = (0x800 - (s32)((u32)anim->width >> 1)) << 4;
        rect.y0 = (0x800 - (s32)((u32)anim->height >> 1)) << 4;
        rect.z0 = 0;
        rect.x1 = ((s32)((u32)anim->width >> 1) + 0x800) << 4;
        rect.y1 = ((s32)((u32)anim->height >> 1) + 0x800) << 4;
        rect.z1 = 0;
        rect.u0 = lay->u;
        rect.v0 = lay->v;
        rect.u1 = lay->u + lay->size_u;
        rect.v1 = lay->v + lay->size_v;
        Draw_Sprite(&rect);
    }
}

void TexAnim_Draw(TexAnim *anim) {
    u32 w = anim->width;
    u32 h = anim->height;
    u64 frame = (s64)(s32)((u32)(anim->texture->tex0.TBP0) >> 5) | ((s64)(s32)((u32)w >> 6) << 16);
    u32 i;

    GsPkt_BeginAD();
    GsPkt_SetReg(0x4C, frame);
    GsPkt_SetReg(0x40, ((s64)(s32)((u16)w - 1) << 16) | ((s64)(s32)((u16)h - 1) << 48));
    GsPkt_SetReg(0x18,
            (s32)((0x800 - (w >> 1)) << 4) | ((s64)(s32)((0x800 - ((u32)(u16)h >> 1)) << 4) << 32));
    GsPkt_SetReg(8, 0);
    GsPkt_SetReg(0x47, 0x31001);
    GsPkt_Flush();
    for (i = 0; i < anim->count; i++) {
        TexAnim_DrawFrame(anim, i, &anim->frames[i], &anim->layers[i]);
    }
}

static inline f32 TexAnim_Mul(s32 x, f32 k) {
    f32 f = x;

    return f * k;
}

void TexAnim_Update(void) {
    TexAnimFrame *frame;
    s32 k;
    u32 i;
    TexAnimLayer *lay;
    TexAnim *anim;
    f32 *uv;
    f32 fw, fh;

    for (k = 0; k < 4; k++) {
        anim = &tex_anim_state.anims[k];
        for (i = 0; i < anim->count; i++) {
            frame = &anim->frames[i];
            lay = &anim->layers[i];
            uv = &lay->u;
            fw = lay->width << 4;
            fh = lay->height << 4;
            lay->u += frame->step_u * lay->scroll_u;
            lay->v += frame->step_v * lay->scroll_v;
            lay->phase_u += 0.05f + 0.0005f * frame->wave_speed;
            lay->phase_v += 0.05f + 0.0005f * frame->wave_speed;
            if (uv[0] > fw) {
                uv[0] = uv[0] - TexAnim_Mul((s32)(uv[0] / fw), fw);
            }
            if (uv[1] > fh) {
                uv[1] = uv[1] - TexAnim_Mul((s32)(uv[1] / fh), fh);
            }
            if (uv[0] < 0.0f) {
                uv[0] = uv[0] - TexAnim_Mul((s32)(uv[0] / fw) - 1, fw);
            }
            if (uv[1] < 0.0f) {
                uv[1] = uv[1] - TexAnim_Mul((s32)(uv[1] / fh) - 1, fh);
            }
        }
    }
}

void TexAnim_Build(TexAnim *anim, s32 find_tex) {
    TexAnimLayer *lay;
    TexAnimFrame *frame;
    u32 i;

    for (i = 0; i < anim->count; i++) {
        frame = &anim->frames[i];
        lay = &anim->layers[i];
        if (find_tex != 0) {
            lay->texture = Tex_Find(frame->hash, anim->file);
            lay->height = 1 << lay->texture->tex0.TH;
            lay->width = 1 << lay->texture->tex0.TW;
        }
        lay->u = 16.0f * (frame->u * (f32)lay->width);
        lay->v = 16.0f * (frame->v * (f32)lay->height);
        lay->scroll_u = 1.0f;
        lay->scroll_v = 1.0f;
        lay->phase_u = 0.0f;
        lay->phase_v = 0.0f;
        lay->size_u = 16.0f * ((f32)lay->width * frame->size_u);
        lay->size_v = 16.0f * ((f32)lay->height * frame->size_v);
        lay->wave = 0;
        if (frame->wave_u != 0 || frame->wave_v != 0) {
            lay->wave = 1;
        }
        if (i == 0) {
            Texture *tex = lay->texture;
            s32 h = 1 << tex->tex0.TH;
            s32 w = 1 << tex->tex0.TW;

            anim->width = w;
            anim->height = h;
            anim->tex0 = lay->texture->tex0;
            anim->tex0.PSM = 0;
            anim->tex0.CBP = 0;
            anim->tex1 = lay->texture->tex1;
            anim->size = (w * h * 4 + 0xFF) / 256;
        }
    }
}

static inline TexAnim *TexAnim_FindInline(s32 id) {
    s32 i;
    TexAnim *e;

    for (i = 0; i < 4; i++) {
        e = &tex_anim_state.anims[i];
        if (e->id == id) {
            return e;
        }
    }
    return NULL;
}

void TexAnim_SetScroll(s32 id, s32 layer, f32 scroll_u, f32 scroll_v) {
    TexAnim *anim;

    if (layer < 0 || layer >= 8) {
        return;
    }
    anim = TexAnim_FindInline(id);
    if (anim != NULL) {
        anim->layers[layer].scroll_u = scroll_u;
        anim->layers[layer].scroll_v = scroll_v;
    }
}

Texture *TexAnim_GetFrame(s32 id) {
    TexAnim *anim = TexAnim_FindInline(id);

    return anim ? anim->texture : NULL;
}

static inline TexAnim *TexAnim_FindInFile(s32 id, MemPoolBlock *file) {
    s32 i;

    for (i = 0; i < 4; i++) {
        TexAnim *e = &tex_anim_state.anims[i];

        if (file != 0) {
            if (e->id == id && e->file == file) {
                return e;
            }
        } else {
            if (e->id == id) {
                return e;
            }
        }
    }
    return NULL;
}

void TexAnim_Release(s32 id, MemPoolBlock *file) {
    TexAnim *e = TexAnim_FindInFile(id, file);
    u32 i;

    if (e->ref >= 2) {
        e->ref--;
        return;
    }
    if (e->ref == 1) {
        tex_anim_state.count--;
        e->ref = 0;
        e->id = -1;
        for (i = 0; i < e->count; i++) {
            if (e->layers[i].texture != NULL) {
                Tex_Release(e->layers[i].texture);
            }
        }
    }
}

static inline TexAnim *TexAnim_FindFree(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        TexAnim *e = &tex_anim_state.anims[i];

        if (e->id == -1) {
            return e;
        }
    }
    return NULL;
}

void TexAnim_Register(s32 id, u32 n, TexAnimFrame *src, MemPoolBlock *file) {
    TexAnim *e = TexAnim_FindInFile(id, file);

    if (e != NULL) {
        e->ref++;
        return;
    }
    e = TexAnim_FindFree();
    e->id = id;
    e->ref = 1;
    if (n >= 8) {
        n = 8;
    }
    e->count = n;
    e->file = file;
    memcpy(e->frames, src, n * sizeof(TexAnimFrame));
    TexAnim_Build(e, 1);
    tex_anim_state.count++;
}

void TexAnim_Tick(f32 dt) {
    if (dt != 0.0f) {
        TexAnim_Update();
    }
}

void TexAnim_FreeAll(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        TexAnim *anim = &tex_anim_state.anims[i];

        if (anim->id != -1) {
            Tex_Release(anim->texture);
            anim->texture = NULL;
        }
    }
}

void TexAnim_DrawAll(void) {
    s32 i;
    TexAnim *e;

    GsPkt_SetLayerRange(0, 0);
    for (i = 0; i < 4; i++) {
        e = &tex_anim_state.anims[i];
        if (e->id != -1) {
            e->texture = Tex_Resident(e->size, &e->tex0, &e->tex1);
        }
    }
    GsPkt_CloseChain();
    for (i = 0; i < 4; i++) {
        e = &tex_anim_state.anims[i];
        if (e->id != -1) {
            TexAnim_Draw(e);
        }
    }
    Tex_FlushAll();
    GsPkt_EndLayer();
}

void TexAnim_Init(void) {
    int i;

    memset(&tex_anim_state, 0, sizeof(TexAnimState));
    for (i = 3; i >= 0; i--) {
        tex_anim_state.anims[i].id = -1;
    }
}
