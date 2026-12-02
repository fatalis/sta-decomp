#include "game/ee.h"

#define BIT (0x8000ULL << 33)

s32 GsText_EmitQuad(GsTextPacket *packet) {
    s32 qwc;

    qwc = 0xC;
    if (!(gs_text->u.flags & BIT)) {
        qwc = 0xD;
    }
    *(s128 *)gs_text->cursor.w = 0;
    gs_text->cursor.w[0] = qwc | 0x20000000;
    gs_text->cursor.w[1] = (s32)(gs_text->cursor.w + qwc * 4 + 4);
    gs_text->cursor.w += 4;
    if (!(gs_text->u.flags & BIT)) {
        *(s128 *)gs_text->cursor.w = 0;
        gs_text->cursor.w[3] = 0x5100000C;
        gs_text->cursor.w += 4;
    }
    *(u64 *)gs_text->cursor.w = ((((u64)(((u8)(gs_text->u.flags >> 50)) & 1) << 9) | 0x54) << 47) |
                                0xB000400000008001ULL;
    ((u64 *)gs_text->cursor.w)[1] = 0x0525252521EEULL;
    gs_text->cursor.w += 4;
    *(u64 *)gs_text->cursor.w = gs_text->tex[packet->tag].tex0;
    ((u64 *)gs_text->cursor.w)[1] = 6;
    gs_text->cursor.w += 4;
    *(u64 *)gs_text->cursor.w = gs_text->tex[packet->tag].tex1;
    ((u64 *)gs_text->cursor.w)[1] = 0x14;
    gs_text->cursor.w += 4;
    gs_text->cursor.w[0] = packet->vertices[0].color.b[2];
    gs_text->cursor.w[1] = packet->vertices[0].color.b[1];
    gs_text->cursor.w[2] = packet->vertices[0].color.b[0];
    gs_text->cursor.w[3] = packet->vertices[0].color.b[3];
    gs_text->cursor.w += 4;
    GsText_EmitTag(packet->vertices);
    if (++gs_text->u.h.count >= gs_text->capacity) {
        if (gs_text->u.flags & BIT) {
            GsText_Kick();
            GsText_WaitDma();
            gs_text->cursor.w = (s32 *)gs_text->packet_base;
            gs_text->u.h.count = 0;
        }
        return -1;
    }
    return 0;
}
