#include "game/data.h"
#include "sdk/string.h"

void Movie_SetParams(s8 arg0, s8 arg1, s8 arg2, s32 arg3) {
    movie_fade.frames = arg3;
    movie_fade.r = arg0;
    movie_fade.g = arg1;
    movie_fade.b = arg2;
    movie_fade.alpha = 0;
    movie_fade.start_frame = 0;
    memset(movie_fade.colour_regs, 0, 0x28);
}
