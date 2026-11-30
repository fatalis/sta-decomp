#include "common.h"

/* bss_002F1700: the game's .bss from 0x002F1700, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: draw, game_main, gfx_upload, gs_packet, gs_packet_end,
   hud_warning, lightning, mdl_clip_frustum, model_layer, player, screen_fx,
   sound_emitter, text_0016C350.s */

u8 gGameMainBss_002F1940[0x10];
Mtx gGameMainBss_002F1900;
Mtx gGameMainBss_002F18C0;
Mtx gGameMainBss_002F1880;
Mtx gGameMainBss_002F1840;
Mtx gGameMainBss_002F1800;
Mtx gGameMainBss_002F17C0;
Mtx gGameMainBss_002F1780;
Mtx gGameMainBss_002F1740;
Mtx gGameMainBss_002F1700;
