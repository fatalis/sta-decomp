#include "common.h"
#include "game/script.h"
#include "game/data.h"

/* data_001F2340: the game's data at 0x001F2340..., one object per label. */
/* used by: door, input_init, input_update, map_collision, map_command,
   matrix_compose, mdl_create_instance, menu, message, pad, player,
   player_se, script_op, text_00171BB0.s */

extern u8 gDoorSbss_00202030[0x4];
extern u8 gMenuBss_00317230[];
void MapCmd_GetGlow_0_0017AF20(void);
void MapCmd_SetLight_0_0017ADE0(void);
void MapCmd_SetObjectAnim_0_0017C150(void);

s32 gMdlCreateInstanceData_001F2340[0x30] = { 0x3f800000, 0, 0, 0, 0, 0x3f800000, 0, 0, 0, 0, 0x3f800000, 0, 0, 0, 0, 0x3f800000, (s32)gMdlCreateInstanceBss_00486940, (s32)gMdlCreateInstanceBss_00486900, (s32)(gMenuBss_00317230 + 0xC), (s32)(gMenuBss_00317230 + 8), (s32)gMenuBss_00317230, (s32)gDoorSbss_00202030, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
