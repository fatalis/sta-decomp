#include "game/mdl.h"
#include "sdk/string.h"

void Movie_SetParams(s8 r, s8 g, s8 b, s32 frames) {
    movie_fade.frames = frames;
    movie_fade.r = r;
    movie_fade.g = g;
    movie_fade.b = b;
    movie_fade.alpha = 0;
    movie_fade.start_frame = 0;
    memset(movie_fade.colour_regs, 0, sizeof(movie_fade.colour_regs));
}
