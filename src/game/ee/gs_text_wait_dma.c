#include "game/ee.h"
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"

void GsText_WaitDma(void) {
    FlushCache(0);
    do {
        while (*D2_CHCR & 0x100)
            ;
    } while (*GIF_STAT & 0xC00);
    *D2_QWC = 0;
    *D2_MADR = 0;
    *D2_TADR = gs_text_00201E5C->packet_base;
    FlushCache(0);
    *D2_CHCR = 0x145;
    do {
        while (*D2_CHCR & 0x100)
            ;
    } while (*GIF_STAT & 0xC00);
}
