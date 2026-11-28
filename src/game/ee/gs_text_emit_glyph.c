#include "game/ee.h"

typedef struct {
    s32 format;
    u8 pad04[4];
    u16 height;
} Font;

typedef struct {
    f32 u0, v0, u1, v1;
    s16 bearing, width, advance, tag;
} Glyph;

typedef struct {
    u8 pad00[8];
    s32 packetBase;
    u8 pad0C[0xC];
    u32 queueBase;
    GsTextPacket *queueCursor;
    u32 queueBytes;
    s32 queued;
    Font *font;
    u16 tag;
} GlyphState;

typedef struct {
    u8 pad00[0x10];
    Vec position, scaledPosition;
    f32 scaleX, scaleY;
    u8 pad38[8];
    f32 scaledX, scaledY;
    u8 pad48[8];
    s32 doubleStrike, slant, scaled;
    u8 pad5C[4];
    f32 slantWidth;
    u8 pad64[0xC];
    f32 clipLeft, clipTop, clipRight, clipBottom;
} GlyphStyle;

typedef struct { f32 x, y; } GlyphPoint __attribute__((aligned(8)));

extern GlyphState *gGsText_00201E5C;
extern GlyphStyle *gGsTextStyle_00201E60;
extern const f32 gGsTextEmitGlyphSdata_00201B84;

void *memset(void *, s32, u32);
void Vu0_CopyQword_3_001DC328(void *, void *);
s32 GsText_EmitQuad_1_001E3790(GsTextPacket *);

s32 GsText_EmitGlyph_1_001E3178(void *data)
{
    Glyph *glyph = data;
    Vec savedPosition;
    Vec uv0;
    Vec uv1;
    Vec topLeft;
    Vec bottomRight;
    GsTextPacket packet;
    f32 offset;
    s32 bearing;

    memset(&topLeft, 0, sizeof(Vec));
    topLeft.w = 1.0f;
    memset(&bottomRight, 0, sizeof(Vec));
    bottomRight.w = 1.0f;
    offset = 0.0f;
    if (gGsText_00201E5C->font->format == 0x200 && glyph->tag != gGsText_00201E5C->tag) {
        gGsText_00201E5C->tag = glyph->tag;
    }

    if (gGsTextStyle_00201E60->doubleStrike != 0) {
        Vu0_CopyQword_3_001DC328(&savedPosition, &gGsTextStyle_00201E60->position);
        gGsTextStyle_00201E60->doubleStrike = 0;
        GsText_EmitGlyph_1_001E3178(glyph);
        gGsTextStyle_00201E60->doubleStrike = 1;
        Vu0_CopyQword_3_001DC328(&gGsTextStyle_00201E60->position, &savedPosition);
        if (gGsTextStyle_00201E60->scaled != 0) {
            gGsTextStyle_00201E60->scaledPosition.x +=
                gGsTextStyle_00201E60->scaleX * gGsTextStyle_00201E60->scaledX;
        } else {
            gGsTextStyle_00201E60->position.x += gGsTextStyle_00201E60->scaleX;
        }
    }

    uv0.x = glyph->u0;
    uv0.y = glyph->v0;
    uv1.x = glyph->u1;
    uv1.y = glyph->v1;

    /* GsText_Init starts with the unscaled path. The hint lets ee-gcc put
     * its coordinate-bias load in the branch-likely delay slot. */
    if (__builtin_expect(gGsTextStyle_00201E60->scaled, 0)) {
        bearing = glyph->bearing < 0 ? 0 : glyph->bearing;
        gGsTextStyle_00201E60->scaledPosition.x +=
            (f32)bearing * gGsTextStyle_00201E60->scaleX * gGsTextStyle_00201E60->scaledX;
        topLeft.x = gGsTextStyle_00201E60->scaledPosition.x - gGsTextEmitGlyphSdata_00201B84;
        bottomRight.x = (gGsTextStyle_00201E60->scaledPosition.x - gGsTextEmitGlyphSdata_00201B84)
                      + (f32)glyph->width * gGsTextStyle_00201E60->scaleX * gGsTextStyle_00201E60->scaledX;
        topLeft.y = gGsTextStyle_00201E60->scaledPosition.y - gGsTextEmitGlyphSdata_00201B84;
        bottomRight.y = (gGsTextStyle_00201E60->scaledPosition.y - gGsTextEmitGlyphSdata_00201B84)
                      + (f32)gGsText_00201E5C->font->height * gGsTextStyle_00201E60->scaleY
                      * gGsTextStyle_00201E60->scaledY;
        gGsTextStyle_00201E60->scaledPosition.x +=
            (f32)glyph->advance * gGsTextStyle_00201E60->scaleX * gGsTextStyle_00201E60->scaledX;
    } else {
        gGsTextStyle_00201E60->scaledPosition.x = gGsTextStyle_00201E60->position.x;
        gGsTextStyle_00201E60->scaledPosition.y =
            gGsTextStyle_00201E60->position.y - (f32)gGsText_00201E5C->font->height
            * gGsTextStyle_00201E60->scaleY * gGsTextStyle_00201E60->scaledY;
        bearing = glyph->bearing < 0 ? 0 : glyph->bearing;
        gGsTextStyle_00201E60->position.x += (f32)bearing * gGsTextStyle_00201E60->scaleX;
        topLeft.x = gGsTextStyle_00201E60->position.x - gGsTextEmitGlyphSdata_00201B84;
        bottomRight.x = (gGsTextStyle_00201E60->position.x - gGsTextEmitGlyphSdata_00201B84)
                      + (f32)glyph->width * gGsTextStyle_00201E60->scaleX;
        topLeft.y = gGsTextStyle_00201E60->position.y - gGsTextEmitGlyphSdata_00201B84;
        bottomRight.y = (gGsTextStyle_00201E60->position.y - gGsTextEmitGlyphSdata_00201B84)
                      + (f32)gGsText_00201E5C->font->height * gGsTextStyle_00201E60->scaleY;
        gGsTextStyle_00201E60->position.x += (f32)glyph->advance * gGsTextStyle_00201E60->scaleX;
    }

    {
        GlyphStyle *style = gGsTextStyle_00201E60;
        GlyphPoint corners[2] = {
            { topLeft.x + offset, topLeft.y },
            { bottomRight.x + offset, bottomRight.y }
        };

        if (style->clipRight < corners[0].x || corners[1].x < style->clipLeft ||
            style->clipBottom < corners[0].y || corners[1].y < style->clipTop) {
            packet.clip = 1;
        } else {
            packet.clip = 0;
        }
    }
    if (packet.clip == 1) {
        return 0;
    }

    offset = (f32)gGsTextStyle_00201E60->slant * gGsTextStyle_00201E60->slantWidth
           * gGsTextStyle_00201E60->scaleX;
    GsText_SetVertex_0_001E3758(&packet, 0, topLeft.x + offset, topLeft.y, uv0.x, uv0.y);
    GsText_SetVertex_0_001E3758(&packet, 1, bottomRight.x + offset, topLeft.y, uv1.x, uv0.y);
    GsText_SetVertex_0_001E3758(&packet, 2, topLeft.x, bottomRight.y, uv0.x, uv1.y);
    GsText_SetVertex_0_001E3758(&packet, 3, bottomRight.x, bottomRight.y, uv1.x, uv1.y);
    packet.tag = gGsText_00201E5C->tag;
    if (gGsText_00201E5C->packetBase != 0) {
        GsText_EmitQuad_1_001E3790(&packet);
    }
    if (gGsText_00201E5C->queueCursor != 0) {
        *gGsText_00201E5C->queueCursor++ = packet;
        gGsText_00201E5C->queued++;
        if ((u32)gGsText_00201E5C->queueCursor >=
            gGsText_00201E5C->queueBase + gGsText_00201E5C->queueBytes) {
            gGsText_00201E5C->queueCursor = 0;
        }
    }
    return 1;
}

#ifdef NONMATCHING
#pragma explicit_zero_data on
/* data group (src/game/data/sdata.c): D_00201B84__grp: gGsTextEmitGlyphSdata_00201B84@0x0 */
s32 D_00201B84__grp[0x1] __attribute__((aligned(4))) = { 0x3d7fffff };
/* data group (src/game/data/sdata.c): gGsTextStyle_00201E60__grp: gGsTextStyle_00201E60@0x0 */
int gGsTextStyle_00201E60__grp[0x2] __attribute__((section(".sdata"))) __attribute__((aligned(16))) = { 0, 0 };
#endif
