#include "sdk/string.h"
#include "sdk/stdio.h"
#include "game/core.h"
const char D_001FD970[0x11] = "chr/c%4.04dm.stm\000";
void * Arc_FindByHash_2_0015ABD0(s32);
void File_Close_2_0015AB80(void *);

void EnemyData_GetFile_2_001A7D00(s32 n, char *name, s32 *size)
{
    char buf[0x100];
    s32 h;
    sprintf(buf, D_001FD970, n);
    if (name)
        strcpy(name, buf);
    if (size) {
        h = (s32)Arc_FindByHash_2_0015ABD0((s32)File_HashName_3_00159D10((s8 *)(buf)));
        *size = File_GetSectorOrSize_0_0015A300((void *)(h));
        File_Close_2_0015AB80((void *)(h));
    }
}
