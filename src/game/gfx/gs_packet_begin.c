#include "common.h"
#include "game/gfx.h"

void GsPkt_BeginFrame(void) {
    GsPkt_ResetFrame();
    GsPkt_Flush();
}
