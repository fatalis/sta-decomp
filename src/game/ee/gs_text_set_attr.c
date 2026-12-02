#include "game/ee.h"

void GsText_SetAttr(GsTextAttr *attr) {
    gs_text_style->attr.color = attr->color;
    gs_text_style->attr.bold = attr->bold;
    gs_text_style->attr.italic = attr->italic;
    gs_text_style->attr.ruby = attr->ruby;
}
