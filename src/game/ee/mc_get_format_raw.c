#include "game/ee.h"

int Mc_GetFormatRaw(int a, int b)
{
    return gMcState_004B63B8.type[a * 4 + b];
}
