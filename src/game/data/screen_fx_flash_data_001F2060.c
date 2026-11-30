#include "common.h"

/* data_001F2100: the game's data at 0x001F2100..., one object per label. */
/* used by: actor, actor_attachments, actor_bone, attack_trace, draw,
   enemy_list, enemy_model, enemy_reset, fog, fx_proc, fx_proc_chase_enemy,
   fx_proc_random, fx_spawn, fx_update_emitter, game_main, glow_fx,
   gs_packet, item_object_spawn, light, map_area, map_area_load, map_command,
   map_object_check, matrix_from, matrix_lerp, mdl_emit_strip_d, model_emit,
   player, point_light, projectile_target, script_op, sfx, sfx_all,
   sfx_create, sfx_draw, sfx_draw_billboard, sound_emitter */
void ScrCmd_GetArg0_2_00164CC0(void);
void ScrCmd_GetVar_1_00164CE0(void);
void ScrCmd_NopB_2_00164EC0(void);
void ScrCmd_NopC_2_00164ED0(void);
void ScrCmd_NopD_2_00164EF0(void);
void ScrCmd_NopE_2_00164F00(void);
void ScrCmd_Nop_2_00164CD0(void);
void ScrCmd_ResetAllSlots_0_00164E80(void);
void ScrCmd_SendEvent_1_00164EE0(void);
void ScrCmd_SetVar_1_00164DC0(void);

Vec gMatrixFromData_001F2100 = { 1.0f, 0.0f, 0.0f, 128.0f };
Vec gMatrixFromData_001F2110 = { 1.0f, 0.0f, 1.0f, 0.0f };
Vec gMatrixFromData_001F2120 = { 1.0f, 1.0f, 1.0f, 1.0f };
f32 gMatrixFromData_001F2130[0x4] = { 1.0f, 0.0f, 0.0f, 0.0f };
f32 gMatrixFromData_001F2140[0x4] = { 0.0f, 1.0f, 0.0f, 0.0f };
Vec gMatrixFromData_001F2150 = { 0.0f, 0.0f, 1.0f, 0.0f };
f32 gMatrixFromData_001F2160[0x4] = { 0.0f, 0.0f, 0.0f, 1.0f };
f32 gMatrixFromData_001F2170[0x10] = { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f };
s32 gMatrixFromData_001F21B0[0x54] = { (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopD_2_00164EF0, (s32)ScrCmd_NopD_2_00164EF0, (s32)ScrCmd_NopC_2_00164ED0, (s32)ScrCmd_NopB_2_00164EC0, (s32)ScrCmd_ResetAllSlots_0_00164E80, (s32)ScrCmd_SendEvent_1_00164EE0, (s32)ScrCmd_NopD_2_00164EF0, (s32)ScrCmd_SetVar_1_00164DC0, (s32)ScrCmd_GetVar_1_00164CE0, (s32)ScrCmd_Nop_2_00164CD0, (s32)ScrCmd_GetArg0_2_00164CC0, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00, (s32)ScrCmd_NopE_2_00164F00 };
