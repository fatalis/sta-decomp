#include "game/math.h"

Vec vec_ones = { 1.0f, 1.0f, 1.0f, 1.0f };
Vec axis_x = { 1.0f, 0.0f, 0.0f, 0.0f };
Vec axis_y = { 0.0f, 1.0f, 0.0f, 0.0f };
Vec axis_z = { 0.0f, 0.0f, 1.0f, 0.0f };
Vec vec_origin = { 0.0f, 0.0f, 0.0f, 1.0f };

Mtx mtx_identity = { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f };
