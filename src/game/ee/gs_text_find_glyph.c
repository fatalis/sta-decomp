#include "game/ee.h"
#include "sdk/stdlib.h"

GsGlyph *GsText_FindGlyph(u16 code) {
    s32 lo, hi, mid;
    GsFontRange *range;

    lo = 0;
    if (gs_text->font == 0) {
        exit(1);
    }
    hi = gs_text->font->range_count - 1;
    while (1) {
        mid = (lo + hi) / 2;
        range = (GsFontRange *)((u8 *)gs_text->font + gs_text->font->ranges) + mid;
        if (code < range->lo) {
            if (lo >= hi) {
                break;
            }
            hi = mid - 1;
            continue;
        }
        if (code > range->hi) {
            if (lo >= hi) {
                break;
            }
            lo = mid + 1;
            continue;
        }
        return (GsGlyph *)((u8 *)gs_text->font + gs_text->font->glyphs) +
               (range->base + code - range->lo);
    }
    return 0;
}
