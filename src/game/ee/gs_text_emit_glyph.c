#include "game/ee.h"
#include "sdk/string.h"

/* 8-aligned: retail copies it with doubleword moves (ld/sd). */
typedef struct {
    f32 x, y;
} GlyphPoint __attribute__((aligned(8)));

s32 GsText_EmitGlyph(GsGlyph *glyph) {
    Vec saved_pos;
    Vec uv0;
    Vec uv1;
    Vec top_left;
    Vec bottom_right;
    GsTextPacket packet;
    f32 offset;
    s32 bearing;

    memset(&top_left, 0, sizeof(Vec));
    top_left.w = 1.0f;
    memset(&bottom_right, 0, sizeof(Vec));
    bottom_right.w = 1.0f;
    offset = 0.0f;
    if (gs_text->font->format == 0x200 && glyph->tag != gs_text->tag) {
        gs_text->tag = glyph->tag;
    }
    if (gs_text_style->attr.bold != 0) {
        Vu0_CopyQword(&saved_pos, &gs_text_style->pos);
        gs_text_style->attr.bold = 0;
        GsText_EmitGlyph(glyph);
        gs_text_style->attr.bold = 1;
        Vu0_CopyQword(&gs_text_style->pos, &saved_pos);
        if (gs_text_style->attr.ruby != 0) {
            gs_text_style->ruby_pos.x += gs_text_style->scale_x * gs_text_style->ruby_scale_x;
        } else {
            gs_text_style->pos.x += gs_text_style->scale_x;
        }
    }
    uv0.x = glyph->u0;
    uv0.y = glyph->v0;
    uv1.x = glyph->u1;
    uv1.y = glyph->v1;
    /* GsText_Init starts with the unscaled path. The hint lets ee-gcc put
     * its coordinate-bias load in the branch-likely delay slot. */
    if (__builtin_expect(gs_text_style->attr.ruby, 0)) {
        bearing = glyph->bearing < 0 ? 0 : glyph->bearing;
        gs_text_style->ruby_pos.x +=
                (f32)bearing * gs_text_style->scale_x * gs_text_style->ruby_scale_x;
        top_left.x = gs_text_style->ruby_pos.x - gs_text_subpixel_bias;
        bottom_right.x = (gs_text_style->ruby_pos.x - gs_text_subpixel_bias) +
                         (f32)glyph->width * gs_text_style->scale_x * gs_text_style->ruby_scale_x;
        top_left.y = gs_text_style->ruby_pos.y - gs_text_subpixel_bias;
        bottom_right.y =
                (gs_text_style->ruby_pos.y - gs_text_subpixel_bias) +
                (f32)gs_text->font->height * gs_text_style->scale_y * gs_text_style->ruby_scale_y;
        gs_text_style->ruby_pos.x +=
                (f32)glyph->advance * gs_text_style->scale_x * gs_text_style->ruby_scale_x;
    } else {
        gs_text_style->ruby_pos.x = gs_text_style->pos.x;
        gs_text_style->ruby_pos.y = gs_text_style->pos.y - (f32)gs_text->font->height *
                                                                   gs_text_style->scale_y *
                                                                   gs_text_style->ruby_scale_y;
        bearing = glyph->bearing < 0 ? 0 : glyph->bearing;
        gs_text_style->pos.x += (f32)bearing * gs_text_style->scale_x;
        top_left.x = gs_text_style->pos.x - gs_text_subpixel_bias;
        bottom_right.x = (gs_text_style->pos.x - gs_text_subpixel_bias) +
                         (f32)glyph->width * gs_text_style->scale_x;
        top_left.y = gs_text_style->pos.y - gs_text_subpixel_bias;
        bottom_right.y = (gs_text_style->pos.y - gs_text_subpixel_bias) +
                         (f32)gs_text->font->height * gs_text_style->scale_y;
        gs_text_style->pos.x += (f32)glyph->advance * gs_text_style->scale_x;
    }
    {
        GsTextStyle *style = gs_text_style;
        GlyphPoint corners[2] = { { top_left.x + offset, top_left.y },
            { bottom_right.x + offset, bottom_right.y } };

        if (style->clip_right < corners[0].x || corners[1].x < style->clip_left ||
                style->clip_bottom < corners[0].y || corners[1].y < style->clip_top) {
            packet.clip = 1;
        } else {
            packet.clip = 0;
        }
    }
    if (packet.clip == 1) {
        return 0;
    }
    offset = (f32)gs_text_style->attr.italic * gs_text_style->italic_slant * gs_text_style->scale_x;
    GsText_SetVertex(&packet, 0, top_left.x + offset, top_left.y, uv0.x, uv0.y);
    GsText_SetVertex(&packet, 1, bottom_right.x + offset, top_left.y, uv1.x, uv0.y);
    GsText_SetVertex(&packet, 2, top_left.x, bottom_right.y, uv0.x, uv1.y);
    GsText_SetVertex(&packet, 3, bottom_right.x, bottom_right.y, uv1.x, uv1.y);
    packet.tag = gs_text->tag;
    if (gs_text->packet_base != 0) {
        GsText_EmitQuad(&packet);
    }
    if (gs_text->queue_cursor != 0) {
        *gs_text->queue_cursor++ = packet;
        gs_text->queued++;
        if ((u32)gs_text->queue_cursor >= gs_text->queue_base + gs_text->queue_bytes) {
            gs_text->queue_cursor = 0;
        }
    }
    return 1;
}
