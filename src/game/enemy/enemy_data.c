#include "sdk/string.h"
#include "sdk/stdio.h"
#include "game/core.h"

const char enemy_stm_path_fmt[0x11] = "chr/c%4.04dm.stm\000";

void EnemyData_GetFile(s32 n, char *name, s32 *size) {
    char buf[0x100];
    FileHandle *h;

    sprintf(buf, enemy_stm_path_fmt, n);
    if (name) {
        strcpy(name, buf);
    }
    if (size) {
        h = Arc_FindByHash((s32)File_HashName((s8 *)(buf)));
        *size = File_GetBufSize(h);
        File_Close(h);
    }
}
