#include "game/math.h"
#include "common.h"
#include "actor.h"
#include "game/core.h"
#include "sdk/stdlib.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/gfx.h"
#include "game/input.h"
#include "game/item.h"
#include "game/map.h"
#include "game/model.h"
#include "game/player.h"
#include "game/save.h"
#include "game/sound.h"
#include "game/ui.h"
#include "game/map_object_records.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/eeregs.h"
#include "sdk/math.h"
#include "sdk/libgraph.h"
#include "sdk/libmc.h"
#include "game/map_object.h"
#include "sdk/stdlib.h"
#include "sdk/libdev.h"
#include "sdk/libsdr.h"
#include "sdk/libdma.h"
#include "sdk/libcdvd.h"

static void Frame_FlushN(s32 count);
static void Frame_RenderLoading(void);

/* CodeWarrior writes uninitialised objects in reverse order: these are defined from the
   highest address down. */
MemRegions mem_regions;
MemPool menu_pool;
MemPool game_pool;
MdlPool game_mdl_pool;
DispRegs disp_regs;
GameSettings game_settings;
Mtx proj_view_screen;
Mtx proj_view_clip;
Mtx proj_clip_screen;
Mtx game_main_bss_00222910;
Mtx game_main_bss_002228D0;
Mtx game_main_bss_00222890;
Mtx view_matrix;
Mtx camera_screen_matrix;
Mtx camera_clip_matrix;
MdlMaterial mdl_override_material;
Mtx display_projection;
FrameTimes frame_times;
MemPool resident_pool;
unsigned char game_main_bss_00209B70[0x18b90];
u8 skip_world_draw;
f32 fixed_camera_yaw;
s32 player_sbss_00201EB0;
s32 sfx_system_ready;
s32 game_shutdown_mode;
s32 game_from_save;
s32 game_busy;
s32 game_skip_menu;
s32 game_loop_done;
u32 frame_counter;
f32 letterbox_height;
MapObjArea **map_areas[2];

static void Mem_Init(void) {
    mem_heap_size = mem_free_size - 0x40000;
    if (mem_heap_size > 0x06000000) {
        mem_heap_size = 0x06000000;
    }
    mem_heap = memalign(0x80, mem_heap_size);
    Dma_SprInit();
    Dma_SprClear(mem_heap, (u32)mem_heap_size);
    mem_regions.size[2] = 0x400000;
    mem_regions.size[6] = 0x180000;
    mem_regions.size[1] = 0x140000;
    mem_regions.size[4] = 0x40000;
    mem_regions.size[5] = 0x2C0000;
    mem_regions.size[3] = 0xF00000;
    mem_regions.size[0] = 0x100000;
    Mem_LayoutRegions(mem_regions.size);
    Pool_Init(&resident_pool, mem_regions.base[0], mem_regions.size[0], 0x80);
    Item_LoadTableB(&resident_pool);
    Item_LoadTables(&resident_pool);
    Databook_LoadRes(&resident_pool);
    EnemyType_LoadTable(&resident_pool);
}

static void Snd_InitWrap(void) {
    Snd_Init();
}

static void Gfx_InitDisplay(void) {
    sceGsResetGraph(0, 1, 2, 0);
    sceGsSetDefDBuff(&gs_dbuff, 0, 640, 448, 3, 0x3A, 1);
    gs_dbuff.disp[0].dispfb.FBP = 0;
    gs_dbuff.disp[1].dispfb.FBP = 0x8C;
    gs_dbuff.draw0.frame1.FBP = 0x8C;
    gs_dbuff.draw0.frame1.FBW = 10;
    gs_dbuff.draw1.frame1.FBP = 0;
    gs_dbuff.draw1.frame1.FBW = 10;
    gs_dbuff.draw0.zbuf1.ZBP = 0x118;
    gs_dbuff.draw1.zbuf1.ZBP = 0x118;
    sceVu0CopyMatrix(&view_matrix, &mtx_identity);
    Display_BuildProjection(&display_projection, 640.0f, 1.0f, 65536.0f);
    gs_dbuff.clear1.rgbaq = gs_dbuff.clear0.rgbaq =
            (u64)1 | ((u64)0xFF << 8) | ((u64)0xFF << 16) | ((u64)0 << 24) | ((u64)1 << 32);
    gs_dbuff_index = 0;
    sceGsSetDefDBuff(&gs_dbuff_ctxt2, 0, 640, 448, 3, 0x3A, 1);
    gs_dbuff_ctxt2.disp[0].dispfb.FBP = 0;
    gs_dbuff_ctxt2.disp[1].dispfb.FBP = 0x8C;
    gs_dbuff_ctxt2.draw0.frame1.FBP = 0x8C;
    gs_dbuff_ctxt2.draw0.frame1.FBW = 10;
    gs_dbuff_ctxt2.draw1.frame1.FBP = 0;
    gs_dbuff_ctxt2.draw1.frame1.FBW = 10;
    gs_dbuff_ctxt2.draw0.zbuf1.ZBP = 0x118;
    gs_dbuff_ctxt2.draw1.zbuf1.ZBP = 0x118;
    gs_dbuff_ctxt2.draw1.frame1addr = gs_dbuff_ctxt2.draw0.frame1addr = 0x4D;
    gs_dbuff_ctxt2.draw1.zbuf1addr = gs_dbuff_ctxt2.draw0.zbuf1addr = 0x4F;
    gs_dbuff_ctxt2.draw1.xyoffset1addr = gs_dbuff_ctxt2.draw0.xyoffset1addr = 0x19;
    gs_dbuff_ctxt2.draw1.scissor1addr = gs_dbuff_ctxt2.draw0.scissor1addr = 0x41;
    gs_dbuff_ctxt2.clear0.testbaddr = gs_dbuff_ctxt2.clear0.testaaddr =
            gs_dbuff_ctxt2.draw0.test1addr = 0x48;
    gs_dbuff_ctxt2.clear1.testbaddr = gs_dbuff_ctxt2.clear1.testaaddr =
            gs_dbuff_ctxt2.draw1.test1addr = 0x48;
    gs_dbuff.draw0.xyoffset1.OFX = gs_dbuff.draw1.xyoffset1.OFX =
            gs_dbuff_ctxt2.draw0.xyoffset1.OFX = gs_dbuff_ctxt2.draw1.xyoffset1.OFX = 0x6C00;
    gs_dbuff.draw0.xyoffset1.OFY = gs_dbuff.draw1.xyoffset1.OFY =
            gs_dbuff_ctxt2.draw0.xyoffset1.OFY = gs_dbuff_ctxt2.draw1.xyoffset1.OFY = 0x7200;
    *(u32 *)&gs_dbuff_ctxt2.clear0.prim |= 0x200;
    *(u32 *)&gs_dbuff_ctxt2.clear1.prim |= 0x200;
    disp_regs.dispfb[0] = *(u64 *)&gs_dbuff.disp[0].dispfb;
    disp_regs.dispfb[1] = *(u64 *)&gs_dbuff.disp[1].dispfb;
    disp_regs.display[0] = gs_dbuff.disp[0].display;
    disp_regs.display[1] = gs_dbuff.disp[1].display;
    Vram_Clear(0, 0x4000);
}

static void Sys_InitHardware(s8 *path, s32 mode, s32 entry_count) {
    s32 ctrl;

    sceDevVif0Reset();
    sceDevVu0Pause();
    sceGsResetPath();
    sceDmaReset(1);
    ctrl = *D_CTRL | 0x303;
    *D_CTRL = ctrl;
    *D_CTRL = ctrl;
    Iop_Reboot();
    Arc_Mount(path, mode, entry_count);
    Iop_LoadModulesFromArc(-0x14CD88B5);
    sceMcInit();
    sceSdRemoteInit();
}

static void Mtx_BuildProjection(Mtx *view_screen, Mtx *view_clip, Mtx *clip_screen, f32 focal,
        f32 scale_x, f32 scale_y, f32 center_x, f32 center_y, f32 clip_w, f32 clip_h, f32 z_min,
        f32 z_max, f32 z_near, f32 z_far) {
    Mtx scale;
    f32 near_w = z_near * clip_w / focal;
    f32 near_h = z_near * clip_h / focal;
    f32 near_far;

    sceVu0UnitMatrix(view_screen);
    view_screen->m[0].x = focal;
    view_screen->m[1].y = focal;
    view_screen->m[2].z = 0.0f;
    view_screen->m[3].w = 0.0f;
    view_screen->m[3].z = 1.0f;
    view_screen->m[2].w = 1.0f;
    sceVu0UnitMatrix(&scale);
    near_far = z_far * z_near;
    scale.m[2].z = near_far * (-z_min + z_max) / (-z_near + z_far);
    scale.m[3].z = (-z_max * z_near + z_min * z_far) / (-z_near + z_far);
    scale.m[0].x = scale_x;
    scale.m[1].y = scale_y;
    scale.m[3].x = center_x;
    scale.m[3].y = center_y;
    sceVu0MulMatrix(view_screen, &scale, view_screen);
    sceVu0UnitMatrix(view_clip);
    view_clip->m[0].x = 2.0f * z_near / (near_w + near_w);
    view_clip->m[1].y = 2.0f * z_near / (near_h + near_h);
    view_clip->m[2].z = (z_far + z_near) / (z_far - z_near);
    view_clip->m[3].z = -2.0f * near_far / (z_far - z_near);
    view_clip->m[2].w = 1.0f;
    view_clip->m[3].w = 0.0f;
    sceVu0UnitMatrix(clip_screen);
    clip_screen->m[0].x = near_w * (focal * scale_x) / z_near;
    clip_screen->m[1].y = near_h * (focal * scale_y) / z_near;
    clip_screen->m[2].z = (-z_max + z_min) / 2.0f;
    clip_screen->m[3].z = (z_max + z_min) / 2.0f;
    clip_screen->m[3].x = center_x;
    clip_screen->m[3].y = center_y;
    clip_screen->m[3].w = 1.0f;
}

static void Camera_UpdateView(void) {
    Rec10C fwd;
    Rec10C up;
    Mtx rot;
    f32 fov;
    f32 aspect;
    s32 clip_h;
    f32 scale_y;

    fov = game_settings.fov;
    switch (game_settings.camera_mode) {
    case 0:
        fwd = fixed_camera_fwd;
        up = fixed_camera_up;
        sceVu0RotMatrixX(&rot, &mtx_identity, WRAP(fixed_camera_pitch));
        sceVu0RotMatrixY(&rot, &rot, WRAP(fixed_camera_yaw));
        sceVu0CameraMatrix(&view_matrix, &fixed_camera_eye, &fwd.v, &up.v);
        sceVu0MulMatrix(&view_matrix, &view_matrix, &rot);
        break;
    case 1:
        if (Player_Exists()) {
            Camera_Update(&view_matrix);
        }
        break;
    }
    aspect = (game_settings.screen_ratio == 1) ? 0.622222245f : 1.0f;
    fov = PI * fov / 360.0f;
    proj_focal = aspect * (128.0f * (1.0f / tanf(fov)));
    if (game_settings.screen_ratio == 1) {
        Mtx_BuildProjection(&game_main_bss_00222910, &game_main_bss_002228D0,
                &game_main_bss_00222890, proj_focal, 1.42857146f, 2.22996521f, 2048.0f, 2048.0f,
                650.0f, 564.0f, (f32)proj_z_min, (f32)proj_z_max, proj_near, proj_far);
    } else {
        if (game_settings.screen_ratio == 2) {
            scale_y = 1.56097567f;
            clip_h = 616;
        } else {
            scale_y = 1.42857146f;
            clip_h = 616;
        }
        Mtx_BuildProjection(&game_main_bss_00222910, &game_main_bss_002228D0,
                &game_main_bss_00222890, proj_focal, 1.0f, scale_y, 2048.0f, 2048.0f, 929.0f,
                (f32)clip_h, (f32)proj_z_min, (f32)proj_z_max, proj_near, proj_far);
    }
    letterbox_height = 0.0f;
    aspect = (game_settings.screen_ratio == 1) ? 1.24444449f : 1.0f;
    proj_focal = aspect * (320.0f * (1.0f / tanf(fov)));
    game_settings.unk_34 = 0.933300018f;
    if (game_settings.screen_ratio == 1) {
        Mtx_BuildProjection(&proj_view_screen, &proj_view_clip, &proj_clip_screen, proj_focal,
                0.803571403f, 1.0f, 2048.0f, 2048.0f, 1355.0f, 993.0f, (f32)proj_z_min,
                (f32)proj_z_max, proj_near, proj_far);
        game_settings.unk_34 = 1.01980102f;
    } else {
        Mtx_BuildProjection(&proj_view_screen, &proj_view_clip, &proj_clip_screen, proj_focal, 1.0f,
                1.0f, 2048.0f, 2048.0f, 1089.0f, 993.0f, (f32)proj_z_min, (f32)proj_z_max,
                proj_near, proj_far);
    }
    fov = letterbox_height;
    gs_dbuff.draw1.scissor1 = gs_dbuff.draw0.scissor1 =
            0x27F0000 | ((u64)(fov) << 32) | ((u64)(448.0f - fov - 1.0f) << 48);
    sceVu0CopyMatrix(&game_main_bss_002F18C0, &proj_clip_screen);
    sceVu0CopyMatrix(&game_main_bss_002F1900, &proj_view_screen);
    sceVu0CopyMatrix(&game_main_bss_002F1700, &proj_view_clip);
    sceVu0CopyMatrix(&sound_emitter_bss_002F16C0, &view_matrix);
    sceVu0MulMatrix(&game_main_bss_002F1840, &game_main_bss_002F1900, &sound_emitter_bss_002F16C0);
    sceVu0MulMatrix(&game_main_bss_002F1880, &game_main_bss_002F1700, &sound_emitter_bss_002F16C0);
    sceVu0CopyMatrix(&game_main_bss_002F1780, &game_main_bss_00222890);
    sceVu0CopyMatrix(&game_main_bss_002F1740, &game_main_bss_00222910);
    sceVu0CopyMatrix(&game_main_bss_002F1680, &sound_emitter_bss_002F16C0);
    game_main_bss_002F1680.m[1].x *= -1.0f;
    game_main_bss_002F1680.m[1].y *= -1.0f;
    game_main_bss_002F1680.m[1].z *= -1.0f;
    sceVu0MulMatrix(&game_main_bss_002F1800, &game_main_bss_00222910, &game_main_bss_002F1680);
    sceVu0MulMatrix(&game_main_bss_002F17C0, &game_main_bss_002228D0, &game_main_bss_002F1680);
    game_main_data_001F1BC0[3] = 0.0f;
    game_main_data_001F1BC0[0] = 15000.0f;
    game_main_data_001F1BC0[1] = 32000.0f;
    game_main_data_001F1BC0[2] = 0.499999493f;
}

static void Mdl_InitMaterial(MdlMaterial *mat) {
    s32 zero;

    memset(mat, 0, 0x40);
    mat->unk_0[0] = 0x1000;
    mat->unk_0[1] = 0x1000;
    mat->unk_0[2] = 0x1000;
    mat->unk_0[3] = 0x1000;
    mat->unk_0[4] = 0x1000;
    mat->unk_0[5] = 0x1000;
    mat->unk_0[6] = 0x1000;
    mat->unk_0[7] = 0x1000;
    mat->unk_0[8] = 0x1000;
    mat->unk_0[9] = 0x1000;
    mat->unk_0[10] = 0x1000;
    mat->unk_0[11] = 0x1000;
    mat->sprite_x = 0x1000;
    mat->sprite_y = 0x1000;
    mat->sprite_z = 0x1000;
    mat->unk_1E = 0x1000;
    mat->unk_20 = 1.0f;
    mat->flags = 0;
    zero = 0;
    mat->unk_24_0 = 1;
    mat->unk_24_1 = 1;
    mat->blend = zero;
    mat->pabe = zero;
    mat->alpha_a = zero;
    mat->alpha_b = 1;
    mat->alpha_c = 2;
    mat->alpha_d = 1;
    mat->alpha_fix = 0x80;
    mat->texture_hash = -1;
    mat->sprite_name = -1;
}

static void Frame_RenderGame(void) {
    SpriteRect rect;
    s32 zero;
    f32 half_h;
    s32 start;

    start = Timer_GetTicks();
    Gfx_KickFrame();
    Gfx_EndScene();
    Tex_BeginFrame();
    TexAnim_DrawAll();
    LightTex_BeginFrame();
    GsPkt_SetLayerRange(0, 0);
    GsPkt_SetBaseTex(&game_main_bss_002F1800);
    GsPkt_BeginAD();
    GsPkt_SetReg(0x49, 0);
    GsPkt_SetReg(0x4C, 0x5015E);
    GsPkt_SetReg(0x40, 0x13F0000 | (s64)0xDF0000 << 32);
    GsPkt_SetReg(0x3B, 0x80 | (s64)0x80 << 32);
    GsPkt_SetReg(0x18, 0x7600 | (s64)0x7900 << 32);
    GsPkt_SetReg(0x4E, 0x3A000118);
    GsPkt_SetReg(0x47, 0x51000);
    GsPkt_EndAD();
    Fog_ApplyDefault();
    GsPkt_CloseChain();
    GsPkt_EndLayer();
    GsPkt_SetLayerRange(3, 0);
    GsPkt_SetBaseTex(game_main_bss_002F1840);
    GsPkt_BeginFrame();
    memset(&rect, 0, 0x50);
    zero = 0;
    rect.gouraud = zero;
    rect.textured = zero;
    rect.blend = zero;
    GsPkt_BeginAD();
    GsPkt_SetReg(0x47, 0x30000);
    GsPkt_Flush();
    rect.x0 = 0x6C00;
    rect.z0 = 0;
    rect.z1 = 0;
    half_h = 224.0f - letterbox_height;
    rect.y0 = (s32)(2048.0f - half_h) << 4;
    rect.x1 = 0x9400;
    rect.color = gs_packet_sdata_00201C5C;
    rect.y1 = (s32)(2048.0f + half_h) << 4;
    Draw_Sprite(&rect);
    GsPkt_EndLayer();
    if (!skip_world_draw) {
        GsPkt_SetLayerTop(0);
        GsPkt_BeginAD();
        GsPkt_SetReg(0x47, 0x50000);
        GsPkt_SetReg(0x4E, 0x3A000118);
        GsPkt_SetReg(8, 0);
        GsPkt_SetReg(0x49, 0);
        GsPkt_Flush();
        game_settings.unk_18 = 0;
        game_settings.unk_14 = 0;
        game_settings.unk_C = 0;
        game_settings.unk_10 = 0;
        if (game_settings.draw_map) {
            if (map_areas[0]) {
                Map_Draw(*map_areas[0]);
            }
            if (map_areas[1]) {
                Map_Draw(*map_areas[1]);
            }
        }
        Enemies_DrawAll();
        Player_DrawWeapon(player_sbss_002022E4);
        ItemObj_Draw();
        Gfx_SetFogScale(20000.0f);
        GsPkt_SetLayerTop(4);
        GsPkt_BeginAD();
        GsPkt_SetReg(0x47, 0x71011);
        GsPkt_SetReg(0x4E, 0x3A000118);
        GsPkt_SetReg(8, 0);
        GsPkt_Flush();
        Sfx_DrawAll();
        GsPkt_EndLayer();
        GsPkt_EndLayer();
    }
    ScreenFx_DrawAll();
    if (!Hud_IsHidden() != 0) {
        skip_world_draw = 1;
    } else {
        skip_world_draw = 0;
    }
    GsPkt_SetLayer(5, 0);
    Hud_DrawOverlay();
    GsPkt_BeginAD();
    GsPkt_SetReg(0x40, 0x27F0000 | (s64)0x1BF0000 << 32);
    GsPkt_SetReg(0x41, 0x27F0000 | (s64)0x1BF0000 << 32);
    GsPkt_Flush();
    GsPkt_EndLayer();
    GsPkt_SetLayer(5, -2);
    GsPkt_BeginAD();
    GsPkt_SetReg(0x40, 0x27F0000 | (s64)0x1BF0000 << 32);
    GsPkt_SetReg(0x41, 0x27F0000 | (s64)0x1BF0000 << 32);
    GsPkt_SetReg(0x49, 0);
    GsPkt_Flush();
    if (!game_settings.unk_42_3) {
        Menu_DrawWrap();
    }
    Menu_DrawBackground(0);
    GsPkt_EndLayer();
    Mdl_Nop();
    GsPkt_ResetLayer();
    Tex_UploadQueuedWrap();
    LightTex_ReleaseVram();
    TexAnim_FreeAll();
    frame_times.render = Timer_GetTicks() - start;
}

static inline s32 Game_IsAreaActiveInline(MapObjArea **area_ref) {
    if (area_ref != NULL) {
        return ((*area_ref)->flags.b & 1) != 0;
    } else {
        return 0;
    }
}

static void Frame_UpdateGame(f32 dt) {
    Mtx camera;
    Rec10C fwd;
    Rec10C up;
    Mtx rot;
    s32 start;

    if (map_areas[0]) {
        Map_ResetArea(*map_areas[0]);
    }
    if (map_areas[1]) {
        Map_ResetArea(*map_areas[1]);
    }
    ItemObj_BindCaps();
    Enemies_ResetFlags();
    Snd_Update();
    Snd_UpdateBankLoad();
    Map_RecenterWorld();
    if (!(Hud_IsHidden() != 0) == 0) {
        start = Timer_GetTicks();
        if (Game_IsAreaActiveInline(map_areas[0])) {
            Map_UpdateArea(*map_areas[0], dt);
        }
        if (Game_IsAreaActiveInline(map_areas[1])) {
            Map_UpdateArea(*map_areas[1], dt);
        }
        frame_times.map = Timer_GetTicks() - start;
        Glow_Reset();
        if (player_sbss_002022E4) {
            Light_SetAmbient(&player_sbss_002022E4->fog_range, &player_sbss_002022E4->fog_color,
                    player_sbss_002022E4->fog_intensity);
        }
        Light_UpdateModel(&sound_emitter_bss_002F16C0, 1 << Player_GetCameraMode());
        Map_SetupAmbient();
        PointLight_Update(&sound_emitter_bss_002F16C0);
        start = Timer_GetTicks();
        Actors_UpdateAll(dt);
        frame_times.actors = Timer_GetTicks() - start;
        Hud_ResetMarkers();
        switch (game_settings.camera_mode) {
        case 0:
            fwd = fixed_camera_fwd2;
            up = fixed_camera_up2;
            sceVu0RotMatrixX(&rot, &mtx_identity, WRAP(fixed_camera_pitch));
            sceVu0RotMatrixY(&rot, &rot, WRAP(fixed_camera_yaw));
            sceVu0CameraMatrix(&camera, &fixed_camera_eye, &fwd.v, &up.v);
            sceVu0MulMatrix(&camera, &camera, &rot);
            break;
        case 1:
            if (Player_Exists()) {
                Camera_Update(&camera);
            }
            break;
        }
        sceVu0MulMatrix(&camera_screen_matrix, &game_main_bss_002F1900, &camera);
        sceVu0MulMatrix(&camera_clip_matrix, &game_main_bss_002F1700, &camera);
        start = Timer_GetTicks();
        ItemObj_UpdateAll(dt);
        frame_times.items = Timer_GetTicks() - start;
        Fog_UpdatePlanes();
        start = Timer_GetTicks();
        Sfx_UpdateAll(dt);
        frame_times.sfx = Timer_GetTicks() - start;
        ScreenFx_Update(dt);
        TexAnim_Tick(dt);
        ScreenFx_SetEnabled(0);
        Vibe_Enable(0);
        Vibe_Update(Option_GetVibration(), dt);
        game_settings.screen_ratio = Option_GetScreenRatio();
    } else {
        start = Timer_GetTicks();
        if (Game_IsAreaActiveInline(map_areas[0])) {
            Map_UpdateBones(*map_areas[0]);
        }
        if (Game_IsAreaActiveInline(map_areas[1])) {
            Map_UpdateBones(*map_areas[1]);
        }
        frame_times.map = Timer_GetTicks() - start;
        Actor_UpdateAllVisibility();
        start = Timer_GetTicks();
        ItemObj_ResetAll();
        frame_times.items = Timer_GetTicks() - start;
        start = Timer_GetTicks();
        Fx_CopyLastFramePrims();
        frame_times.sfx = Timer_GetTicks() - start;
        ScreenFx_SetEnabled(1);
        Vibe_Enable(1);
    }
    if (!game_settings.unk_42_3) {
        Menu_ResetTimers();
    }
}

static void Game_Shutdown(void) {
    Vibe_StopAll();
    Frame_FlushN(4);
    Res_Free(0);
    Gfx_FlipBuffers();
    Pool_Compact(&game_pool);
    Pool_Compact(&menu_pool);
    Sfx_CompactPool();
    Gfx_WaitDraw();
    Map_FreeAll();
    ItemObj_FreeAll();
    Player_Destroy();
    Sfx_ClearAll();
    Menu_FreeRes();
    Pool_PlanCompact(&game_pool, -1);
    Pool_PlanCompact(&menu_pool, -1);
    Sfx_PlanCompactPool();
    Pool_Compact(&game_pool);
    Pool_Compact(&menu_pool);
    Sfx_CompactPool();
    Snd_Shutdown();
    switch (game_shutdown_mode) {
    case 0:
        Save_InitOptions();
        break;
    case 2:
        Save_InitNewGamePlus();
        break;
    }
}

static void Frame_FlushN(s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        Gfx_FlipBuffers();
        Pool_Compact(&game_pool);
        Pool_Compact(&menu_pool);
        Sfx_CompactPool();
        Gfx_WaitDraw();
        Pool_PlanCompact(&game_pool, -1);
        Pool_PlanCompact(&menu_pool, -1);
        Sfx_PlanCompactPool();
        Gfx_KickFrame();
        GsPkt_DrawFadeRect(0x80000000);
        GsPkt_ResetLayer();
    }
}

static void Loading_Loop(s32 area_id) {
    MapStreamResult info;
    Mtx camera;
    Rec10C fwd;
    Rec10C up;
    Mtx rot;
    s32 step;
    s32 slot;
    s32 **unused;

    Menu_LoadTitleRes();
    Menu_Open(0x27);
    step = 1;
    do {
        Gfx_FlipBuffers();
        Pool_Compact(&game_pool);
        Pool_Compact(&menu_pool);
        Timer_Update();
        Vram_Reset();
        Input_Poll();
        Snd_Update();
        Camera_UpdateView();
        Gfx_WaitDraw();
        switch (step) {
        case 0:
            break;
        case 1:
            EnemyData_Alloc(0);
            step++;
            break;
        case 2:
            if (player_sbss_002022E4 != NULL && player_sbss_002022E4->unk_5A0_0 &&
                    !(player_sbss_002022E4->unk_5A0_0 && player_sbss_002022E4->unk_5A0_2)) {
                Player_Respawn();
                if (game_from_save == 1) {
                    Save_ApplyLoaded();
                }
                step++;
            }
            break;
        case 3:
            map_slot = 0;
            Map_RequestArea(area_id, &vec_zero, 0);
            step++;
            break;
        case 4:
            Map_StreamGetResult(&info);
            if (info.area_id == area_id && info.state == 3) {
                Map_StreamStart();
                slot = map_slot;
                map_areas[slot] = info.area;
                Map_SetupLights(*map_areas[slot], slot);
                Map_SetupPointLights(*map_areas[map_slot], map_slot);
                if (game_from_save == 1) {
                    if ((u8)Save_GetNewGamePlus() == 1) {
                        Player_LoadStartPos(*map_areas[map_slot]);
                        Player_SetNewGamePlus(2);
                    }
                } else {
                    Player_LoadStartPos(*map_areas[map_slot]);
                }
                step++;
            }
            break;
        case 5:
            MapSe_Flush();
            MapSe_Request(area_id, 0);
            step++;
            break;
        case 6:
            if (MapSe_IsReady()) {
                step++;
            }
            break;
        case 7:
            if (Snd_UpdateBankLoad()) {
                map_slot = !(map_slot != 0);
                Snd_LoadBankWrap(*map_areas[!(map_slot != 0)]);
                SndEmit_SpawnFromMap(*info.area);
                SndEmit_SetEnabled(1);
                if (game_from_save == 1) {
                    Snd_SetBgmBankRequested();
                }
                step = 0;
            }
            break;
        }
        switch (game_settings.camera_mode) {
        case 0:
            fwd = fixed_camera_fwd2;
            up = fixed_camera_up2;
            sceVu0RotMatrixX(&rot, &mtx_identity, WRAP(fixed_camera_pitch));
            sceVu0RotMatrixY(&rot, &rot, WRAP(fixed_camera_yaw));
            sceVu0CameraMatrix(&camera, &fixed_camera_eye, &fwd.v, &up.v);
            sceVu0MulMatrix(&camera, &camera, &rot);
            break;
        case 1:
            if (Player_Exists()) {
                Camera_Update(&camera);
            }
            break;
        }
        sceVu0MulMatrix(&camera_screen_matrix, &game_main_bss_002F1900, &camera);
        sceVu0MulMatrix(&camera_clip_matrix, &game_main_bss_002F1700, &camera);
        Menu_ResetTimers();
        Pool_PlanCompact(&game_pool, -1);
        Pool_PlanCompact(&menu_pool, -1);
        Frame_RenderLoading();
        frame_counter++;
    } while (step != 0);
    Menu_Open(0x12);
    Hud_ClearTimers();
}

static void Game_StartSession(s32 area_id) {
    s32 volume;

    TexAnim_Init();
    LightTex_InitAll();
    Glow_Init();
    Light_Init();
    PointLight_Init();
    ScreenFx_Init();
    ScreenFx_SetFadeTarget(&vec_zero, 3.0f);
    game_settings.echo[0] = ScreenFx_GetParamsD(1);
    game_settings.echo[1] = ScreenFx_GetParamsC(0);
    game_settings.blur[0] = ScreenFx_GetParamsB(1);
    game_settings.blur[1] = ScreenFx_GetParamsA(0);
    ScreenFx_SetEnabledB(1);
    Mdl_InitMaterial(&mdl_override_material);
    Font_UploadTexture();
    Vibe_StopAll();
    gs_packet_sdata_00201C5C = 0x80000000;
    Pool_Init(&game_pool, mem_regions.base[3], mem_regions.size[3], 0x400);
    Mdl_InitPool(&game_mdl_pool, &game_pool);
    if (sfx_system_ready == 0) {
        Sfx_InitSystem(mem_regions.base[4], mem_regions.size[4], 0x52BC6CE4);
        sfx_system_ready = 1;
    }
    Sfx_ClearAll();
    Pool_PlanCompact(&game_pool, -1);
    Pool_PlanCompact(&menu_pool, -1);
    Sfx_PlanCompactPool();
    Map_SetPools(&game_pool, (MdlPool *)game_mdl_pool_ptr);
    ActorList_Init(&game_pool, (MdlPool *)game_mdl_pool_ptr);
    ItemObj_SetPools(&game_pool, (MdlPool *)game_mdl_pool_ptr);
    if (game_from_save == 0) {
        Save_StartNewGame(game_main_sdata_00201C34);
    } else {
        area_id = Save_GetLocation();
    }
    Loading_Loop(area_id);
    volume = Option_GetBgmVolume() * 2;
    if (volume > 0x7F) {
        volume = 0x7F;
    }
    Snd_SetAllPortVolume(volume);
    volume = Option_GetSeVolume() * 2;
    if (volume > 0x7F) {
        volume = 0x7F;
    }
    Snd_SetBgmVolume(volume);
    Snd_SetOutputMode(Option_GetOutputMode());
}

static s32 Game_MainLoop(s32 area_id) {
    s32 start;

    start = 0;
    Game_StartSession(area_id);
    while (!game_loop_done != 0) {
        game_settings.packet_used_qw = GsPkt_GetUsedQw();
        SaveSys_Update();
        frame_times.work = Timer_GetTicks() - start;
        game_settings.loading = 0;
        Gfx_FlipBuffers();
        Pool_Compact(&game_pool);
        Pool_Compact(&menu_pool);
        Sfx_CompactPool();
        frame_times.frame = Timer_GetTicks() - start;
        Timer_Update();
        start = Timer_GetTicks();
        Vram_Reset();
        Input_Poll();
        Camera_UpdateView();
        Gfx_WaitDraw();
        Frame_UpdateGame(0.033333335f);
        Player_UpdateFrame();
        if (Game_IsAreaActiveInline(map_areas[0])) {
            Map_UpdateFog(*map_areas[0]);
        }
        if (Game_IsAreaActiveInline(map_areas[1])) {
            Map_UpdateFog(*map_areas[1]);
        }
        Pool_PlanCompact(&game_pool, -1);
        Pool_PlanCompact(&menu_pool, -1);
        Sfx_PlanCompactPool();
        Frame_RenderGame();
        if (frame_counter % 15 == 0 && sceCdSync(1) == 0) {
            PlayTime_Tick();
        }
        frame_counter++;
    }
    Game_Shutdown();
    return 0;
}

static void Frame_Flush(void) {
    s32 i;

    Gfx_FlipBuffers();
    Pool_Compact(&game_pool);
    Pool_Compact(&menu_pool);
    Gfx_WaitDraw();
    i = 0;
    do {
        Gfx_KickFrame();
        GsPkt_DrawFadeRect(0x80000000);
        GsPkt_ResetLayer();
        Gfx_FlipBuffers();
        Gfx_WaitDraw();
        i += 1;
    } while (i < 4);
    Menu_FreeSystemRes();
    Pool_PlanCompact(&menu_pool, -1U);
    Pool_Compact(&menu_pool);
}

static void Frame_RenderLoading(void) {
    SpriteRect rect;
    s32 zero;
    f32 half_h;

    Gfx_KickFrame();
    Tex_BeginFrame();
    GsPkt_SetLayerRange(0, 0);
    GsPkt_SetBaseTex(&game_main_bss_002F1800);
    GsPkt_BeginAD();
    GsPkt_SetReg(0x49, 0);
    GsPkt_SetReg(0x4C, 0x5015E);
    GsPkt_SetReg(0x40, 0x13F0000 | (s64)0xDF0000 << 32);
    GsPkt_SetReg(0x3B, 0x80 | (s64)0x80 << 32);
    GsPkt_SetReg(0x18, 0x7600 | (s64)0x7900 << 32);
    GsPkt_SetReg(0x4E, 0x3A000118);
    GsPkt_SetReg(0x47, 0x51000);
    GsPkt_EndAD();
    Fog_ApplyDefault();
    GsPkt_CloseChain();
    GsPkt_EndLayer();
    GsPkt_SetLayerRange(3, 0);
    GsPkt_SetBaseTex(game_main_bss_002F1840);
    GsPkt_BeginFrame();
    memset(&rect, 0, 0x50);
    zero = 0;
    rect.gouraud = zero;
    rect.textured = zero;
    rect.blend = zero;
    GsPkt_BeginAD();
    GsPkt_SetReg(0x47, 0x30000);
    GsPkt_Flush();
    rect.x0 = 0x6C00;
    rect.z0 = 0;
    rect.z1 = 0;
    half_h = 224.0f - letterbox_height;
    rect.y0 = (s32)(2048.0f - half_h) << 4;
    rect.x1 = 0x9400;
    rect.color = 0x80000000;
    rect.y1 = (s32)(2048.0f + half_h) << 4;
    Draw_Sprite(&rect);
    GsPkt_EndLayer();
    GsPkt_SetLayer(5, -2);
    GsPkt_BeginAD();
    GsPkt_SetReg(0x40, 0x27F0000 | (s64)0x1BF0000 << 32);
    GsPkt_SetReg(0x41, 0x27F0000 | (s64)0x1BF0000 << 32);
    GsPkt_SetReg(0x49, 0);
    GsPkt_Flush();
    Menu_DrawWrap();
    Menu_DrawBackground(0);
    GsPkt_EndLayer();
    GsPkt_SetLayer(5, 0);
    GsPkt_BeginAD();
    GsPkt_SetReg(0x40, 0x27F0000 | (s64)0x1BF0000 << 32);
    GsPkt_SetReg(0x41, 0x27F0000 | (s64)0x1BF0000 << 32);
    GsPkt_SetReg(0x42, 0x88);
    GsPkt_Flush();
    Font_DrawDebugText();
    GsPkt_EndLayer();
    GsPkt_ResetLayer();
    Tex_UploadQueuedWrap();
}

static s32 Game_MenuLoop(s32 menu) {
    Mtx camera;
    Rec10C fwd;
    Rec10C up;
    Mtx rot;
    s32 volume;

    Font_UploadTexture();
    Pool_Init(&game_pool, mem_regions.base[3], mem_regions.size[3], 0x200);
    Pool_PlanCompact(&game_pool, -1);
    Pool_PlanCompact(&menu_pool, -1);
    Menu_LoadSystemRes();
    Menu_Open(menu);
    volume = Option_GetBgmVolume() * 2;
    volume = (volume > 0x7F) ? 0x7F : volume;
    Snd_SetAllPortVolume(volume);
    volume = Option_GetSeVolume() * 2;
    volume = (volume > 0x7F) ? 0x7F : volume;
    Snd_SetBgmVolume(volume);
    Snd_SetOutputMode(Option_GetOutputMode());
    while (!game_loop_done != 0) {
        SaveSys_Update();
        game_settings.loading = 0;
        Gfx_FlipBuffers();
        Pool_Compact(&game_pool);
        Pool_Compact(&menu_pool);
        Timer_Update();
        Vram_Reset();
        Input_Poll();
        Snd_Update();
        Camera_UpdateView();
        Gfx_WaitDraw();
        switch (game_settings.camera_mode) {
        case 0:
            fwd = fixed_camera_fwd2;
            up = fixed_camera_up2;
            sceVu0RotMatrixX(&rot, &mtx_identity, WRAP(fixed_camera_pitch));
            sceVu0RotMatrixY(&rot, &rot, WRAP(fixed_camera_yaw));
            sceVu0CameraMatrix(&camera, &fixed_camera_eye, &fwd.v, &up.v);
            sceVu0MulMatrix(&camera, &camera, &rot);
            break;
        case 1:
            if (Player_Exists()) {
                Camera_Update(&camera);
            }
            break;
        }
        sceVu0MulMatrix(&camera_screen_matrix, &game_main_bss_002F1900, &camera);
        sceVu0MulMatrix(&camera_clip_matrix, &game_main_bss_002F1700, &camera);
        Menu_ResetTimers();
        Pool_PlanCompact(&game_pool, -1);
        Pool_PlanCompact(&menu_pool, -1);
        game_settings.screen_ratio = Option_GetScreenRatio();
        Frame_RenderLoading();
        frame_counter++;
    }
    Frame_Flush();
    return 0;
}

static void Game_Boot(void) {
    Sys_InitHardware("\\TARGET\\STAZ.STZ", 0x100, 0);
    Gfx_InitDisplay();
    Snd_InitWrap();
    Input_Init();
    Vibe_Clear();
    Timer_Init();
    Dma_ClearBuffer();
    Mem_Init();
    Game_InitSaveIcon();
    memset(&game_settings, 0, 0x48);
    game_settings.screen_ratio = 0;
    game_settings.fov = 75.0f;
    game_settings.camera_mode = 1;
    game_settings.draw_map = 1;
    game_settings.unk_4 = -1;
    game_settings.fog_blend = 0.3f;
    game_settings.only_triangle = -1;
    game_settings.only_strip = -1;
    game_settings.tex_lod_k = -1;
    game_settings.unk_40_6 = 0;
    game_settings.debug_lines = 0;
    game_settings.unk_41_2 = 0;
    game_settings.unk_42_3 = 0;
    game_settings.unk_40_3 = 0;
    game_settings.unk_42_1 = 0;
    game_settings.unk_43_2 = 1;
    game_settings.unk_43_3 = 1;
    game_settings.unk_43_4 = 1;
    game_settings.unk_44_0 = 0;
    game_settings.unk_44_1 = 0;
    game_settings.unk_44_2 = 0;
    game_settings.unk_44_6 = 1;
    Gfx_UploadVu1Program((s32)mem_regions.base[2], mem_regions.size[2]);
    Res_Init();
    Map_StreamInit();
    EnemyMgr_Init();
    ItemObj_Init();
    ImageLoader_Init();
    MapSe_Init();
    Vram_Init(0x3040, 0xFC0);
    Font_Load(&resident_pool);
}

void main(void) {
    frame_counter = 0;
    Game_Boot();
    Save_InitOptions();
    Pool_Init(&menu_pool, mem_regions.base[6], mem_regions.size[6], 0x100);
    Pool_PlanCompact(&menu_pool, -1U);
    Menu_LoadGameRes(&menu_pool);
    Pool_Compact(&menu_pool);
    Pool_Init(&game_pool, mem_regions.base[3], mem_regions.size[3], 0x200);
    Pool_PlanCompact(&game_pool, -1U);
    Snd_LoadSystemBank(&game_pool);
    Pool_Compact(&game_pool);
loop_1:
    if (game_skip_menu == 0) {
        Game_MenuLoop(game_menu);
    }
    game_loop_done = 0;
    game_skip_menu = 0;
    Game_MainLoop(start_area_id);
    game_loop_done = 0;
    goto loop_1;
}

Vec fixed_camera_eye = { 0.0f, -100.0f, -1350.0f, 1.0f };
f32 game_main_data_001F1BC0[4] = { 15000.0f, 32000.0f, 0.4999995f, 0.0f };
Rec10C fixed_camera_fwd = { .v = { 0.0f, 0.0f, 1.0f, 1.0f } };
Rec10C fixed_camera_up = { .v = { 0.0f, 1.0f, 0.0f, 1.0f } };
Rec10C fixed_camera_fwd2 = { .v = { 0.0f, 0.0f, 1.0f, 1.0f } };
Rec10C fixed_camera_up2 = { .v = { 0.0f, 1.0f, 0.0f, 1.0f } };

s32 Game_GetBusy(void) {
    return game_busy;
}

s32 Game_SetBusy(s32 busy) {
    s32 prev;

    prev = game_busy;
    game_busy = busy;
    return prev;
}

void Game_RequestTitle(void) {
    game_from_save = 0;
    game_menu = 0x29;
    game_skip_menu = 0;
    game_shutdown_mode = 2;
    game_loop_done = 1;
    Vibe_StopAll();
}

void Game_RequestExit(int out) {
    if (out) {
        game_menu = 3;
    } else {
        game_menu = 6;
    }
    game_from_save = 0;
    game_shutdown_mode = 0;
    game_loop_done = 1;
    game_skip_menu = 0;
}

void Game_RequestLoadedGame(void) {
    game_menu = 0x12;
    game_from_save = 1;
    game_shutdown_mode = 1;
    game_loop_done = 1;
    game_skip_menu = 1;
}

void Game_RequestNewGame(void) {
    game_menu = 0x12;
    game_from_save = 0;
    game_shutdown_mode = 0;
    game_loop_done = 1;
    game_skip_menu = 0;
}

s32 Game_IsHudShown(void) {
    return !Hud_IsHidden();
}

s32 Game_TryRequestEvent(s32 mode) {
    if (game_settings.unk_43_4 && (Player_GetHp() <= 0) && (mode != 0x28)) {
        return 0;
    }
    if (game_busy != 0) {
        return 0;
    }
    Menu_SetSubMode(mode & 0xFF);
    return 1;
}

s32 mem_heap_size = 0x1900000;
s32 game_mdl_pool_ptr __attribute__((aligned(16))) = (s32)&game_mdl_pool;
f32 proj_focal = 450.0f;
f32 proj_near = 1.0f;
f32 proj_far = 655500.0f;
u32 proj_z_min = 1;
u32 proj_z_max = 0xffff0;
s32 game_menu = 1;
f32 fixed_camera_pitch = 1.5707964f;
s32 start_area_id = 0xa;
s32 game_main_sdata_00201C34 = 0x270f;
