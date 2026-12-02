#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/save.h"

/* The icon files the card browser shows for the save: normal, being copied, being deleted. */
typedef struct {
    const char *view;
    const char *copy;
    const char *del;
} IconFiles;

/* .bss, from the top down (CodeWarrior writes it in reverse) */
s8 save_icon_data[0x470];
s32 save_icon_bg_color[0x10] = { 0, 0, 0, 0, 8, 0x40, 0x20, 0 };
f32 save_icon_light_dir[0xC] = { 0.5f, 0.0f, 0.2f };
f32 save_icon_light_color[0xC] = { 0.2509804f, 0.5019608f, 0.39215687f };
f32 save_icon_ambient[4] = { 0.0627451f, 0.0627451f, 0.0627451f, 0.0f };
IconFiles save_icon_files = { "sta_abyss.ico", "sta_abyss.ico", "sta_abyss.ico" };

void Game_InitSaveIcon(void) {
    IconFiles v;
    sceMcIconSys icon;
    s32 a;
    FileHandle *h;
    s32 b;

    h = Arc_FindByHash(0x943CDF5F);
    a = File_GetBufSize(h);
    b = File_GetSize(h);
    File_Close(h);
    Arc_LoadFileTo(0x943CDF5F, save_icon_data, a);
    v = save_icon_files;
    sceVu0Normalize(save_icon_light_dir, save_icon_light_dir);
    memset(&icon, 0, sizeof(icon));
    strcpy(icon.Head, "PS2D");
    strcpy(icon.TitleName,
            "\203V\203\203\203h\203E\203^\203\217\201[\203A\203r\203X"); /* シャドウタワーアビス */
    icon.OffsLF = 0xE;
    icon.TransRate = 0x60;
    memcpy(icon.BgColor, save_icon_bg_color, sizeof(icon.BgColor));
    memcpy(icon.LightDir, save_icon_light_dir, sizeof(icon.LightDir));
    memcpy(icon.LightColor, save_icon_light_color, sizeof(icon.LightColor));
    memcpy(icon.Ambient, save_icon_ambient, sizeof(icon.Ambient));
    strcpy(icon.FnameView, v.view);
    strcpy(icon.FnameCopy, v.copy);
    strcpy(icon.FnameDel, v.del);
    SaveSys_Init(0, 0, (s32 *)&icon, save_icon_data, b);
}

/* .rodata */
