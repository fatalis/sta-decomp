#include "common.h"

s32 AlignUpB(s32 value, s32 align) {
    return ((s32)((value + align) - 1) / align) * align;
}
