#include "game/data.h"
#include "game/ui.h"
#include "game/texture.h"
#include "game/ee.h"
#include "game/core.h"

/* A glyph of the font file: GsGlyph's layout, its sizes read unsigned here. */
typedef struct {
    f32 u0, v0, u1, v1;
    u16 bearing, width, advance, tag;
} FontGlyph;

static FontGlyph *Font_FindGlyph(GsFont *font, u16 c);

u8 equip_draw_bss_00496B60[0x1000];
u8 equip_draw_bss_00495B60[0x1000];
TextGlyph menu_draw_bss_0048DB60[0x400];
/* .rodata */

/* .bss */
u16 text_render_bss_0048D360[0x400];
Texture *font_load_bss_0048D350[0x4];
MemPoolBlock *font_load_sbss_002020D0;
GsFont **font_load_sbss_002020CC;
GsFont *font_load_sbss_002020C8;
MemPool *font_load_sbss_002020C4;
s32 menu_draw_sbss_002020C0;

/* The glyph's texel size (du, dv) is finished before the entry is written:
 * du = tw * (r->u1 - u0) - 0.5f as one expression, ahead of the e->tex /
 * e->rect[] stores. Kept as separate subtract / multiply / bias steps at the
 * e->uv[] stores, the 22.0f and 0.5f constants and the du/dv/tw registers
 * come out in each other's places. */

s32 Text_Render(TextParam *t, UiColor col) {
    f32 x;
    f32 y;
    s32 ret;
    s32 n;
    u16 c;
    const u16 *s;
    u32 cc;
    u8 a;
    FontGlyph *r;
    f32 f;
    Texture *g;
    TextGlyph *e;

    y = x = 0.0f;
    ret = 0;
    n = 0;
    s = 0;
    if (t->len == 0) {
        return 0;
    }
    if (t->text == 0) {
        return 0;
    }
    switch (t->wide) {
    case 0:
        Sjis_ToWide((u16 *)(text_render_bss_0048D360), (s32)(0x800), t->text, t->len);
        s = text_render_bss_0048D360;
        break;
    case 1:
        s = t->text;
        break;
    }
    c = 0xFFFF;
    switch (t->align) {
    case 0:
        x = 4.0f;
        break;
    case 1:
        x = 4.0f - 0.5f * Text_MeasureWidth(s, t->spacing, t->scale, t->width_scale);
        break;
    case 2:
        x = 4.0f - Text_MeasureWidth(s, t->spacing, t->scale, t->width_scale);
        break;
    }
    while (c) {
        a = col.c.a;
        s = Text_ParseEscape(s, col.b);
        c = *s;
        f = t->fade_rate * (t->fade_time - (f32)n * t->fade_delay);
        if (!(f <= 1.0f)) {
            f = 1.0f;
        }
        if (f < 0.0f) {
            f = 0.0f;
        }
        col.c.a = u2fScale(col.c.a, f);
        if (col.c.a >= 0x80) {
            ret = 1;
        } else {
            ret = 0;
        }
        if (t->period_break == 0) {
            cc = (u16)c;
            if (cc == 10) {
                switch (t->align) {
                case 0:
                    x = 4.0f;
                    break;
                case 1:
                    x = 4.0f -
                        0.5f * Text_MeasureWidth(s + 1, t->spacing, t->scale, t->width_scale);
                    break;
                case 2:
                    x = 4.0f - Text_MeasureWidth(s + 1, t->spacing, t->scale, t->width_scale);
                    break;
                }
                y += 24.0f * t->scale;
                goto next;
            }
        } else {
            cc = (u16)c;
            if (cc == 10) {
                goto next;
            }
        }
        if (t->wrap_width != 0 && !(x <= u2f(t->wrap_width))) {
            switch (t->align) {
            case 0:
                x = 4.0f;
                break;
            case 1:
                x = 4.0f - 0.5f * Text_MeasureWidth(s, t->spacing, t->scale, t->width_scale);
                break;
            case 2:
                x = 4.0f - Text_MeasureWidth(s, t->spacing, t->scale, t->width_scale);
                break;
            }
            y += 24.0f * t->scale;
        }
        if (cc != 0) {
            n++;
            r = Font_FindGlyph(font_load_sbss_002020C8, c);
            if (r == 0) {
                r = Font_FindGlyph(font_load_sbss_002020C8, 0xFF1F);
            }
            if (r != 0) {
                Vec v = { 0 };
                f32 u0, v0, th, tw, du, dv;

                v.x = t->x + x;
                v.y = t->y + y;
                v.z = t->x + x +
                      (text_render_sdata_00201CEC / 22.0f) *
                              (t->width_scale * u2fScale(r->width, t->scale));
                v.w = t->y + y + text_render_sdata_00201CEC * t->scale;
                g = font_load_bss_0048D350[r->tag];
                u0 = r->u0;
                v0 = r->v0;
                th = 1 << g->tex0.TH;
                e = &menu_draw_bss_0048DB60[menu_draw_sbss_002020C0];
                tw = 1 << g->tex0.TW;
                du = tw * (r->u1 - u0) - 0.5f;
                dv = th * (r->v1 - v0) - 0.5f;
                e->tex = g;
                e->rect[0] = v.x;
                e->rect[1] = v.y;
                e->rect[2] = v.z;
                e->rect[3] = v.w;
                e->uv[0] = u0 * tw;
                e->uv[1] = v0 * th;
                e->uv[2] = du;
                e->uv[3] = dv;
                e->color.w = col.w;
                menu_draw_sbss_002020C0++;
                if (t->fixed_pitch) {
                    x += (f32)t->spacing;
                } else {
                    x += (f32)(t->spacing + 2) +
                         (text_render_sdata_00201CEC / 22.0f) *
                                 (t->width_scale * u2fScale(r->advance, t->scale));
                }
            }
            col.c.a = a;
            if (t->period_break && cc == 0x3002) {
                switch (t->align) {
                case 0:
                    x = 4.0f;
                    break;
                case 1:
                    x = 4.0f - 0.5f * Text_MeasureWidth(s, t->spacing, t->scale, t->width_scale);
                    break;
                case 2:
                    x = 4.0f - Text_MeasureWidth(s, t->spacing, t->scale, t->width_scale);
                    break;
                }
                y += 24.0f * t->scale;
            }
        }
next:
        s++;
    }
    return ret;
}

void Font_Load(MemPool *pool) {
    u32 x;

    font_load_sbss_002020C4 = pool;
    Arc_LoadFile(0x84A34CE9, pool, &font_load_sbss_002020D0, &x);
    Arc_LoadFile(0x84A23D27, pool, &font_load_sbss_002020CC, &x);
    font_load_bss_0048D350[0] = Tex_Find(Tex_HashName("sta_font_00"), font_load_sbss_002020D0);
    font_load_bss_0048D350[1] = Tex_Find(Tex_HashName("sta_font_01"), font_load_sbss_002020D0);
    font_load_bss_0048D350[2] = Tex_Find(Tex_HashName("sta_font_02"), font_load_sbss_002020D0);
    font_load_sbss_002020C8 = *font_load_sbss_002020CC;
    font_load_sbss_002020C8->ranges =
            (s32)((u8 *)font_load_sbss_002020C8 + font_load_sbss_002020C8->ranges);
    font_load_sbss_002020C8->glyphs =
            (s32)((u8 *)font_load_sbss_002020C8 + font_load_sbss_002020C8->glyphs);
}

static FontGlyph *Font_FindGlyph(GsFont *font, u16 c) {
    GsFontRange *e;
    s32 lo;
    s32 hi;
    s32 mid;

    if (font == NULL) {
        return NULL;
    }
    lo = 0;
    hi = font->range_count - 1;
    for (;;) {
        mid = (lo + hi) / 2;
        e = &((GsFontRange *)font->ranges)[mid];
        if (c < e->lo) {
            if (!(lo < hi)) {
                break;
            }
            hi = mid - 1;
        } else if (e->hi < c) {
            if (!(lo < hi)) {
                break;
            }
            lo = mid + 1;
        } else {
            return &((FontGlyph *)font->glyphs)[e->base + c - e->lo];
        }
    }
    return NULL;
}

f32 Text_MeasureWidth(const u16 *s, s32 a1, f32 scale, f32 k) {
    f32 w;
    FontGlyph *g;
    s32 tmp;

    w = 0.0f;
    while (*s != 10 && *s != 0) {
        s = Text_ParseEscape(s, (u8 *)&tmp);
        g = Font_FindGlyph(font_load_sbss_002020C8, (u32)*s);
        if (g == NULL) {
            g = Font_FindGlyph(font_load_sbss_002020C8, 0xFF1F);
        }
        if (g != NULL) {
            w += (f32)(a1 + 2) +
                 (text_render_sdata_00201CEC / 22.0f) * (k * u2fScale(g->advance, scale));
        }
        s++;
    }
    return w;
}

f32 text_render_sdata_00201CEC = 22.0f;
