#include "game/gfx.h"
#include "game/sound.h"
#include "game/ee.h"
#include "sdk/eekernel.h"
#include "game/ui.h"
#include "game/file_hash.h"

static void Ending_PlayStaffRoll(void);

CreditsFile **staff_roll_file;
s32 *staff_roll_work;
CreditsFile *staff_roll_data;
s32 staff_roll_buf;

void Ending_PlayMovie(MenuEvent *ev) {
    if (ev->event == MENU_EV_READY) {
        GsPkt_EndLayer();
        Movie_Play("cdrom0:\\TARGET\\ENDING.PSS;1");
        GsPkt_SetLayer(5, 0);
        GsPkt_EndLayer();
        Ending_PlayStaffRoll();
        GsPkt_SetLayer(5, 0);
        ev->flags.f.skip_overlays = 1;
    }
}

void Ending_OpenSaveMenu(MenuEvent *ev) {
    if (ev->event == MENU_EV_IDLE) {
        ev->menu = MENU_SAVE_CARD;
        MenuStack_Push(MENU_PRESS_START);
        SaveMenu_SetClearData(1);
        ev->buttons = 0;
        ev->event = MENU_EV_LEAVE;
    }
}

static void Ending_PlayStaffRoll(void) {
    sceGsDBuff db;
    u32 size;
    s32 field;
    s32 i;

    GsPkt_EndLayer();
    GsPkt_ResetLayer();
    Gfx_FlipBuffers();
    Gfx_SendPacket();
    Gfx_BeginFramePacket();
    GsPkt_DrawClearRect();
    GsPkt_ResetLayer();
    Gfx_FlipBuffers();
    Gfx_SendPacket();
    sceGsSyncV(0);
    sceGsResetGraph(0, 1, 2, 1);
    size = 0;
    Arc_LoadFile(FILE_STAFF_ROLL, &game_pool, &staff_roll_file, &size);
    staff_roll_data = *staff_roll_file;
    staff_roll_work = Pool_Alloc(&game_pool, Credits_GetWorkSize(staff_roll_data));
    staff_roll_buf = *staff_roll_work;
    Credits_Load(staff_roll_data, staff_roll_buf);
    Credits_SetSpeed(2);
    sceGsSetDefDBuff(&db, 0, 0x280, 0xE0, 3, 0x3A, 1);
    db.clear1.rgbaq = db.clear0.rgbaq = ((u64)0x80 << 24) | ((u64)0x3F800000 << 32);
    FlushCache(0);
    Strm_PlayFile("\\TARGET\\STA_SR.ADX", 0, 0);
    field = sceGsSyncV(0);
loop:
    FlushCache(0);
    sceGsSwapDBuff(&db, field);
    sceGsSyncPath(0, 0);
    if (Credits_Step() == 0) {
        goto flip;
    }

    i = 0;
    Strm_SetFadeStep(-0x100);
    for (; i < 0x80; i++) {
        sceGsSetHalfOffset(field ? &db.draw0 : &db.draw1, 0x800, 0x800, field);
        field = !(field != 0);
        Strm_Update();
        sceGsSyncV(0);
        FlushCache(0);
        sceGsSwapDBuff(&db, field);
        sceGsSyncPath(0, 0);
    }

    goto done;
flip:
    sceGsSetHalfOffset(field ? &db.draw0 : &db.draw1, 0x800, 0x800, field);
    field = !(field != 0);
    Strm_Update();
    sceGsSyncV(0);
    goto loop;
done:
    Strm_Stop();
    Pool_Free(&game_pool, staff_roll_work);
    Pool_Free(&game_pool, staff_roll_file);
    Gfx_Nop();
    Gfx_BeginFramePacket();
    GsPkt_SetLayer(5, -2);
    GsPkt_BeginAD();
    GsPkt_SetReg(0x40, 0x27F0000 | ((u64)0x1BF0000 << 32));
    GsPkt_SetReg(0x41, 0x27F0000 | ((u64)0x1BF0000 << 32));
    GsPkt_SetReg(0x49, 0);
    GsPkt_Flush();
}
