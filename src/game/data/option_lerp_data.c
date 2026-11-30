#include "common.h"

/* data_001F2DA0: the game's data at 0x001F2DA0..., one object per label. */
/* used by: load_menu, option */
#pragma explicit_zero_data on

extern u8 gOptionData_001F2A90[];
extern u8 gOptionData_001F2AC0[];
extern u8 gStrMono_001FCE60[];
extern u8 gStrStereo_001FCE68[];
extern u8 gOptionRodata_001FCE70[];
extern u8 gStrSound_001FCE88[];
extern u8 gOptionRodata_001FCE90[];
extern u8 gOptionRodata_001FCEA0[];
extern u8 gOptionRodata_001FCEB0[];
extern u8 gStrScreenRatio_001FCEC0[];
extern u8 gOptionRodata_001FCED0[];
extern u8 gOptionRodata_001FCEE0[];
extern u8 gStr169_001FCEE8[];
extern u8 gOptionRodata_001FCEF0[];
extern u8 gOptionRodata_001FCF20[];
extern u8 gOptionRodata_001FCF30[];
extern u8 gOptionRodata_001FCF40[];
extern u8 gOptionRodata_001FCF50[];
extern u8 gOptionRodata_001FCF68[];
extern u8 gOptionRodata_001FCF80[];
extern u8 gOptionRodata_001FCF98[];
extern u8 gOptionRodata_001FCFA0[];
extern u8 gOptionRodata_001FCFB0[];
extern u8 gOptionRodata_001FCFC0[];
extern u8 gOptionRodata_001FCFC8[];
extern u8 gOptionRodata_001FCFD8[];
extern u8 gOptionRodata_001FCFE8[];
extern u8 gOptionRodata_001FCFF0[];
extern u8 gOptionRodata_001FCFF8[];
extern u8 gOptionRodata_001FD000[];
extern u8 gOptionRodata_001FD010[];
extern u8 gOptionRodata_001FD020[];
extern u8 gOptionRodata_001FD030[];
extern u8 gOptionRodata_001FD040[];
extern u8 gOptionRodata_001FD048[];
extern u8 gOptionRodata_001FD050[];
extern u8 gOptionRodata_001FD058[];
extern u8 gOptionRodata_001FD068[];
extern u8 gOptionRodata_001FD078[];
extern u8 gOptionRodata_001FD088[];
extern u8 gOptionRodata_001FD090[];
void OptionProc_DrawSound_0_00190A50(void);
void OptionProc_DrawScreen_0_00190DC0(void);
void OptionProc_DrawController_0_00191110(void);
void OptionProc_DrawMain_0_00191420(void);

f32 gLoadMenuData_001F2DA0[0x8] __attribute__((aligned(16))) = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };
