#include "common.h"
#include "game/data.h"

/* data_001F2DA0: the game's data at 0x001F2DA0..., one object per label. */
/* used by: load_menu, option */

void OptionProc_DrawSound_0_00190A50(void);
void OptionProc_DrawScreen_0_00190DC0(void);
void OptionProc_DrawController_0_00191110(void);
void OptionProc_DrawMain_0_00191420(void);

f32 gLoadMenuData_001F2DA0[0x8] = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };
