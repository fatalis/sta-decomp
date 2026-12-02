#include "game/libvu0.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/save.h"
#include "game/file_hash.h"

/* The icon files the card browser shows for the save: normal, being copied, being deleted. */
typedef struct {
    const char *view;
    const char *copy;
    const char *del;
} IconFiles;

/* Declared top down: CodeWarrior emits .bss in reverse. */
s8 save_icon_data[0x19000]; /* sta_abyss.ico (0x11550 bytes) is loaded here */
s32 save_icon_bg_color[0x10] = { 0, 0, 0, 0, 8, 0x40, 0x20, 0 };
Vec save_icon_light_dir[3] = { { 0.5f, 0.0f, 0.2f } };
f32 save_icon_light_color[0xC] = { 0.2509804f, 0.5019608f, 0.39215687f };
f32 save_icon_ambient[4] = { 0.0627451f, 0.0627451f, 0.0627451f, 0.0f };
IconFiles save_icon_files = { "sta_abyss.ico", "sta_abyss.ico", "sta_abyss.ico" };

void Game_InitSaveIcon(void) {
    IconFiles files;
    sceMcIconSys icon;
    s32 buf_size;
    FileHandle *file;
    s32 size;

    file = Arc_FindByHash(FILE_SAVE_ICON);
    buf_size = File_GetBufSize(file);
    size = File_GetSize(file);
    File_Close(file);
    Arc_LoadFileTo(FILE_SAVE_ICON, save_icon_data, buf_size);
    files = save_icon_files;
    sceVu0Normalize(&save_icon_light_dir[0], &save_icon_light_dir[0]);
    memset(&icon, 0, sizeof(icon));
    strcpy((char *)icon.Head, "PS2D");
    strcpy((char *)icon.TitleName,
            "\203V\203\203\203h\203E\203^\203\217\201[\203A\203r\203X"); /* シャドウタワーアビス */
    icon.OffsLF = 0xE;
    icon.TransRate = 0x60;
    memcpy(icon.BgColor, save_icon_bg_color, sizeof(icon.BgColor));
    memcpy(icon.LightDir, save_icon_light_dir, sizeof(icon.LightDir));
    memcpy(icon.LightColor, save_icon_light_color, sizeof(icon.LightColor));
    memcpy(icon.Ambient, save_icon_ambient, sizeof(icon.Ambient));
    strcpy((char *)icon.FnameView, files.view);
    strcpy((char *)icon.FnameCopy, files.copy);
    strcpy((char *)icon.FnameDel, files.del);
    SaveSys_Init(0, 0, &icon, save_icon_data, size);
}
