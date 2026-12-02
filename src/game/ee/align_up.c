#include "common.h"

s32 AlignUp(s32 value, u32 align) {
    return ((u32)((value + align) - 1) / align) * align;
}
