#include "sdk/string.h"
#include "sdk/stdio.h"
#include "game/core.h"

const char enemy_stm_path_fmt[0x11] = "chr/c%4.04dm.stm\000";

void EnemyData_GetFile(s32 id, char *out_path, s32 *out_size) {
    char buf[0x100];
    FileHandle *file;

    sprintf(buf, enemy_stm_path_fmt, id);
    if (out_path) {
        strcpy(out_path, buf);
    }
    if (out_size) {
        file = Arc_FindByHash(File_HashName(buf));
        *out_size = File_GetBufSize(file);
        File_Close(file);
    }
}
