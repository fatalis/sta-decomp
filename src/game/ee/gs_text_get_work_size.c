#include "common.h"

s32 GsText_GetWorkSize(s32 wide_len) {
    return ((wide_len & 0xFFFF) * 2) + 0x1C8;
}
