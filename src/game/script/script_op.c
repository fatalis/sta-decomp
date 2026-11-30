#include "m2c.h"
#include "game/script.h"
/* a view of ScrVar, not merged */
typedef struct { s32 type; union { s32 i; f32 f; } v; } Val;
/* a view of ScriptCmd, not merged */
typedef struct { s32 op; Val args[16]; u8 m[16]; u8 pad[0x1C]; } Cmd;
/* a view of ScriptFrame, not merged */
typedef struct { s32 a; s32 b; u16 c; u16 d; } Ent;
/* a view of ScriptSlot, not merged */
typedef struct {
    s32 f0; s32 f4; s32 f8; u16 fC; u16 fE; s32 f10; s32 f14;
    Ent ent[16];
} Slot;
/* a view of ScriptMgr, not merged */
typedef struct { s32 h0; u32 count; s32 *base; } Mgr;
typedef void (*Fn)(ScriptCmd *);
extern Fn gScriptOpData_001F2400[];
extern Fn gScriptOpData_001F1CD0[];
extern Fn gScriptOpBss_0033F540[];
extern Fn gMatrixFromData_001F21B0[];
void Script_OpCompare_1_00165DF0(void *o, ScriptSlot *s);
s8 Script_Exec_2_00166170(Mgr *o, Slot *s);
void Script_FetchOperand_2_00165940(void *, void *, void *, void *);
void Script_OpArith_1_00165A30(ScriptMgr *, ScriptSlot *);
void memset(void *, s32, s32);

/* Script_OpCompare_1_00165DF0 */
void Script_OpCompare_1_00165DF0(void *o, ScriptSlot *s) {
    u8 res[32];
    ScrVar a;
    ScrVar b;
    u16 i;
    u32 w;
    s32 skip;
    s32 n;
    u8 mode;
    u8 op;
    u8 r;
    f32 fa;
    f32 fb;

    w = *s->pcp;
    s->pcp++;
    mode = w & 0xFF;
    skip = *s->pcp;
    s->pcp++;
    n = (u8)((w & 0xFF00) >> 8);
    for (i = 0; i < n; i++) {
        Script_FetchOperand_2_00165940(o, s, s->pcp, &a);
        s->pcp += 2;
        op = *(u8 *)s->pcp;
        s->pcp++;
        Script_FetchOperand_2_00165940(o, s, s->pcp, &b);
        s->pcp += 2;
        if (a.type == 6 || b.type == 6) {
            fa = a.v.f;
            fb = b.v.f;
            switch (op) {
            case 0: res[i] = fa == fb; break;
            case 1: res[i] = fa != fb; break;
            case 2: res[i] = fa > fb; break;
            case 3: res[i] = fa < fb; break;
            case 4: res[i] = fa >= fb; break;
            case 5: res[i] = fa <= fb; break;
            }
        } else {
            switch (op) {
            case 0: res[i] = a.v.i == b.v.i; break;
            case 1: res[i] = a.v.i != b.v.i; break;
            case 2: res[i] = a.v.i > b.v.i; break;
            case 3: res[i] = a.v.i < b.v.i; break;
            case 4: res[i] = a.v.i >= b.v.i; break;
            case 5: res[i] = a.v.i <= b.v.i; break;
            }
        }
    }
    if (n == 1) {
        r = res[0];
    } else {
        r = res[0];
        if (mode == 0) {
        for (i = 1; i < n; i++) {
            r = r || res[i];
        }
    } else {
        for (i = 1; i < n; i++) {
            r = r && res[i];
        }
    }
    }
    if (!r) {
        s->pcp += skip;
    }
}

/* Script_Exec_2_00166170 */
static inline s8 pop(Mgr *o, Slot *s) {
    if (s->f14 == 0) return -1;
    s->f14--;
    s->f8 = *o->base + s->ent[s->f14].b;
    s->f4 = s->ent[s->f14].a;
    s->fC = s->ent[s->f14].c;
    s->fE = s->ent[s->f14].d;
    return s->f14;
}
static inline void push(Mgr *o, Slot *s) {
    if (s->f14 != 16) {
        s->ent[s->f14].b = s->f8 - *o->base;
        s->ent[s->f14].a = s->f4;
        s->ent[s->f14].c = s->fC;
        s->ent[s->f14].d = s->fE;
        s->f14++;
        s->f8 = 0;
    }
}
static inline void jmp(Slot *s, u16 n) {
    s->f8 += 4;
    s->f8 += (s16)n * 4;
}
static inline void getArgs(Mgr *o, Slot *s, Cmd *c, u16 op, u16 n) {
    u16 i;
    c->op = op;
    s->f8 += 4;
    for (i = 0; i < n; i++) {
        Script_FetchOperand_2_00165940(o, s, (void *)s->f8, &c->args[i]);
        s->f8 += 8;
    }
    memset(c->m, 0, 0x10);
}

s8 Script_Exec_2_00166170(Mgr *o, Slot *s) {
    s8 ret;
    u16 run;
    u32 w;
    u32 op;
    u32 arg;
    s32 p;
    s32 i;

    run = 1;
    ret = 0;
    if (pop(o, s) == -1) {
        ret = 0;
        run = 0;
    }
    while (run) {
        p = s->f8;
        w = *(u32 *)p;
        op = (w & 0xFFFF0000) >> 16;
        arg = w & 0xFFFF;
        switch (op) {
        case 0x190:
            s->f8 += 4;
            break;
        case 0x191:
            if (pop(o, s) == -1) {
                ret = 0;
                run = 0;
            }
            break;
        case 0x194:
            s->f8 += 4;
            break;
        case 0x195:
            s->f8 += 4;
            ret = 1;
            s->f10 = 0;
            run = 0;
            push(o, s);
            break;
        case 0x192:
            Script_OpCompare_1_00165DF0(o, s);
            break;
        case 0x197:
            jmp(s, arg);
            break;
        case 0x196:
            Script_OpArith_1_00165A30(o, s);
            break;
        case 0x19D:
            p += 8;
            for (i = 0; i < (s32)arg; i++) {
                p += 4;
            }
            s->f8 = p;
            break;
        case 1: {
            Cmd c;
            getArgs(o, s, &c, op, arg);
            s->f10 = c.args[0].v.i;
            ret = 1;
            run = 0;
            push(o, s);
            break;
        }
        case 2: {
            Cmd c;
            getArgs(o, s, &c, op, arg);
            push(o, s);
            s->f4 = Script_FindLabel_1_00166970(o, *(u16 *)&c.args[0].v);
            if (s->f4 == -1) return 0;
            s->f8 = *o->base + s->f4;
            s->fC += s->fE;
            s->fE = 0;
            break;
        }
        case 7:
            ret = 0;
            run = 0;
            break;
        default: {
            Cmd c;
            getArgs(o, s, &c, op, arg);
            if (c.op != 0 && !(c.op & 0x8000)) {
                if (c.op >= 300) {
                    gScriptOpData_001F2400[c.op - 300](&c);
                } else if (c.op >= 200) {
                    gScriptOpData_001F1CD0[c.op - 200](&c);
                } else if (c.op >= 100) {
                    gScriptOpBss_0033F540[c.op - 100](&c);
                } else {
                    gMatrixFromData_001F21B0[c.op](&c);
                }
            }
            break;
        }
        }
    }
    return ret;
}

/* .bss */
Fn gScriptOpBss_0033F540[0x190 / sizeof(Fn)];

/* .data */
void MapCmd_AddItem_0_0017CE70(void);
void MapCmd_CopyVar_0_0017D1C0(void);
void MapCmd_FadeLight_0_0017C6F0(void);
void MapCmd_FadeTo_1_0017A650(void);
void MapCmd_GetCameraState_0_0017C4B0(void);
void MapCmd_GetDistToObject_0_0017D000(void);
void MapCmd_GetDoorState_0_0017B730(void);
void MapCmd_GetEffectState_0_0017D170(void);
void MapCmd_GetEnemyPosition_1_0017C620(void);
void MapCmd_GetEnemyRotation_1_0017C540(void);
void MapCmd_GetEquip_0_0017D130(void);
void MapCmd_GetFlagWord_0_0017A890(void);
void MapCmd_GetGlobal_0_0017D930(void);
void MapCmd_GetGlow_0_0017AF20(void);
void MapCmd_GetItemName_0_0017ECD0(void);
void MapCmd_GetLight_0_0017ABD0(void);
void MapCmd_GetNodePos_0_0017DA60(void);
void MapCmd_GetObjectAnim_0_0017DEC0(void);
void MapCmd_GetObjectFlag_0_0017DD90(void);
void MapCmd_GetObjectName_0_0017ED20(void);
void MapCmd_GetObjectState_0_0017B5A0(void);
void MapCmd_GetObjectVarB_0_0017DCD0(void);
void MapCmd_GetObjectVar_0_0017DC70(void);
void MapCmd_GetPlayerFlag_0_0017D0E0(void);
void MapCmd_GetPlayerPosB_0_0017D350(void);
void MapCmd_GetPlayerPos_1_0017CE80(void);
void MapCmd_GetPlayerRot_1_0017D240(void);
void MapCmd_GetPlayerStat2_0_0017CD10(void);
void MapCmd_GetPlayerStat_0_0017AA40(void);
void MapCmd_GetPlayerVarB_0_0017D300(void);
void MapCmd_GetPlayerVar_0_0017CC90(void);
void MapCmd_GetSfxParamA_0_0017E760(void);
void MapCmd_GetSfxParamB_0_0017EAF0(void);
void MapCmd_GetSfxState_0_0017E260(void);
void MapCmd_GetTimer_0_0017C270(void);
void MapCmd_GetValue_0_0017B7A0(void);
void MapCmd_GetWeather_0_0017CBA0(void);
void MapCmd_HideObject_0_0017B8A0(void);
void MapCmd_IsBusy_0_0017CA10(void);
void MapCmd_MoveObject_0_0017B0F0(void);
void MapCmd_NopA_2_0017ABB0(void);
void MapCmd_NopB_2_0017ABC0(void);
void MapCmd_NopC_2_0017EDB0(void);
void MapCmd_NotifyEnemies_0_0017A790(void);
void MapCmd_PlayBgm_0_0017E050(void);
void MapCmd_PlayObjectAnim_0_0017DE40(void);
void MapCmd_PlaySeAtXYZ_1_0017BC00(void);
void MapCmd_PlaySeAt_1_0017BA50(void);
void MapCmd_PlaySeOnObjectB_0_0017BC50(void);
void MapCmd_PlaySeOnObject_0_0017BAC0(void);
void MapCmd_QueryEnemies_0_0017E220(void);
void MapCmd_Random_2_0017CB50(void);
void MapCmd_RemoveItem_0_0017CE60(void);
void MapCmd_RequestEvent_0_0017C890(void);
void MapCmd_ResetObjects_0_0017C930(void);
void MapCmd_RotateNodeRel_0_0017D6E0(void);
void MapCmd_RotateNode_0_0017D5B0(void);
void MapCmd_RotateObject_0_0017B410(void);
void MapCmd_SetCameraPath_0_0017C490(void);
void MapCmd_SetCameraTarget_0_0017DB40(void);
void MapCmd_SetDoor_0_0017B780(void);
void MapCmd_SetEffectPos_0_0017CAC0(void);
void MapCmd_SetFlag2034_0_0017A640(void);
void MapCmd_SetFlagBits_0_0017A920(void);
void MapCmd_SetFloat_0_0017CA60(void);
void MapCmd_SetGlow_0_0017B060(void);
void MapCmd_SetItemFlag_0_0017CC80(void);
void MapCmd_SetLightPos_0_0017DC00(void);
void MapCmd_SetLight_0_0017ADE0(void);
void MapCmd_SetMapVar_0_0017A850(void);
void MapCmd_SetObjParam_0_0017C6D0(void);
void MapCmd_SetObjectAlpha_0_0017D3D0(void);
void MapCmd_SetObjectAnimB_0_0017DEA0(void);
void MapCmd_SetObjectAnimC_0_0017DEB0(void);
void MapCmd_SetObjectAnim_0_0017C150(void);
void MapCmd_SetObjectFlag_0_0017DD10(void);
void MapCmd_SetObjectNode_0_0017B9E0(void);
void MapCmd_SetObjectsAlpha_0_0017D480(void);
void MapCmd_SetPlayerFlags_0_0017CD50(void);
void MapCmd_SetPlayerPosVec_0_0017CFB0(void);
void MapCmd_SetPlayerPos_1_0017CF40(void);
void MapCmd_SetPlayerVar3_0_0017CD00(void);
void MapCmd_SetPlayerVar4_0_0017CCE0(void);
void MapCmd_SetSfxParamA_0_0017E5B0(void);
void MapCmd_SetSfxParamB_0_0017E940(void);
void MapCmd_SetSfxTransform_0_0017E390(void);
void MapCmd_SetSfx_0_0017E370(void);
void MapCmd_SetTexScroll_1_0017CAA0(void);
void MapCmd_ShowObject_0_0017B800(void);
void MapCmd_SpawnItem_0_0017DF20(void);
void MapCmd_SpawnSfxOnObjectB_0_0017BF50(void);
void MapCmd_SpawnSfxOnObject_0_0017BD70(void);
void MapCmd_StartStream_0_0017BA30(void);
void MapCmd_StopObject_0_0017B4D0(void);
void MapCmd_StopSe_1_0017BA40(void);
void MapCmd_TranslateNodeRel_0_0017D960(void);
void MapCmd_TranslateNode_0_0017D810(void);
void MapCmd_Vibrate_1_0017DB60(void);
void MapCmd_WaitEvent_0_0017C2A0(void);
void MapCmd_WarpPlayer_0_0017CE20(void);
Fn gScriptOpData_001F2400[0x64] = { (Fn)MapCmd_GetObjectName_0_0017ED20, (Fn)MapCmd_GetItemName_0_0017ECD0, (Fn)MapCmd_GetSfxParamB_0_0017EAF0, (Fn)MapCmd_SetSfxParamB_0_0017E940, (Fn)MapCmd_SetSfxParamA_0_0017E5B0, (Fn)MapCmd_SetSfxTransform_0_0017E390, (Fn)MapCmd_GetSfxState_0_0017E260, (Fn)MapCmd_SetSfx_0_0017E370, (Fn)MapCmd_GetSfxParamA_0_0017E760, (Fn)MapCmd_QueryEnemies_0_0017E220, (Fn)MapCmd_PlayBgm_0_0017E050, (Fn)MapCmd_GetObjectAnim_0_0017DEC0, (Fn)MapCmd_SetObjectAnimC_0_0017DEB0, (Fn)MapCmd_SetObjectAnimB_0_0017DEA0, (Fn)MapCmd_PlayObjectAnim_0_0017DE40, (Fn)MapCmd_GetObjectFlag_0_0017DD90, (Fn)MapCmd_SetObjectFlag_0_0017DD10, (Fn)MapCmd_GetObjectVarB_0_0017DCD0, (Fn)MapCmd_GetObjectVar_0_0017DC70, (Fn)MapCmd_SetLightPos_0_0017DC00, (Fn)MapCmd_Vibrate_1_0017DB60, (Fn)MapCmd_SetCameraTarget_0_0017DB40, (Fn)MapCmd_GetNodePos_0_0017DA60, (Fn)MapCmd_TranslateNodeRel_0_0017D960, (Fn)MapCmd_GetGlobal_0_0017D930, (Fn)MapCmd_TranslateNode_0_0017D810, (Fn)MapCmd_RotateNodeRel_0_0017D6E0, (Fn)MapCmd_RotateNode_0_0017D5B0, (Fn)MapCmd_SetObjectsAlpha_0_0017D480, (Fn)MapCmd_SetObjectAlpha_0_0017D3D0, (Fn)MapCmd_GetPlayerPosB_0_0017D350, (Fn)MapCmd_GetPlayerVarB_0_0017D300, (Fn)MapCmd_GetPlayerRot_1_0017D240, (Fn)MapCmd_CopyVar_0_0017D1C0, (Fn)MapCmd_GetEffectState_0_0017D170, (Fn)MapCmd_GetEquip_0_0017D130, (Fn)MapCmd_GetPlayerFlag_0_0017D0E0, (Fn)MapCmd_GetDistToObject_0_0017D000, (Fn)MapCmd_SetPlayerPosVec_0_0017CFB0, (Fn)MapCmd_SetPlayerPos_1_0017CF40, (Fn)MapCmd_NopC_2_0017EDB0, (Fn)MapCmd_GetPlayerPos_1_0017CE80, (Fn)MapCmd_AddItem_0_0017CE70, (Fn)MapCmd_RemoveItem_0_0017CE60, (Fn)MapCmd_WarpPlayer_0_0017CE20, (Fn)MapCmd_SetPlayerFlags_0_0017CD50, (Fn)MapCmd_GetPlayerStat2_0_0017CD10, (Fn)MapCmd_SetPlayerVar3_0_0017CD00, (Fn)MapCmd_SetPlayerVar4_0_0017CCE0, (Fn)MapCmd_GetPlayerVar_0_0017CC90, (Fn)MapCmd_SetItemFlag_0_0017CC80, (Fn)MapCmd_GetWeather_0_0017CBA0, (Fn)MapCmd_Random_2_0017CB50, (Fn)MapCmd_SetEffectPos_0_0017CAC0, (Fn)MapCmd_SetTexScroll_1_0017CAA0, (Fn)MapCmd_SetFloat_0_0017CA60, (Fn)MapCmd_IsBusy_0_0017CA10, (Fn)MapCmd_ResetObjects_0_0017C930, (Fn)MapCmd_RequestEvent_0_0017C890, (Fn)MapCmd_FadeLight_0_0017C6F0, (Fn)MapCmd_SetObjParam_0_0017C6D0, (Fn)MapCmd_GetEnemyPosition_1_0017C620, (Fn)MapCmd_GetEnemyRotation_1_0017C540, (Fn)MapCmd_GetCameraState_0_0017C4B0, (Fn)MapCmd_SetCameraPath_0_0017C490, (Fn)MapCmd_WaitEvent_0_0017C2A0, (Fn)MapCmd_GetTimer_0_0017C270, (Fn)MapCmd_SetObjectAnim_0_0017C150, (Fn)MapCmd_SpawnSfxOnObjectB_0_0017BF50, (Fn)MapCmd_SpawnSfxOnObject_0_0017BD70, (Fn)MapCmd_PlaySeOnObjectB_0_0017BC50, (Fn)MapCmd_PlaySeAtXYZ_1_0017BC00, (Fn)MapCmd_PlaySeOnObject_0_0017BAC0, (Fn)MapCmd_PlaySeAt_1_0017BA50, (Fn)MapCmd_StopSe_1_0017BA40, (Fn)MapCmd_StartStream_0_0017BA30, (Fn)MapCmd_SetObjectNode_0_0017B9E0, (Fn)MapCmd_HideObject_0_0017B8A0, (Fn)MapCmd_ShowObject_0_0017B800, (Fn)MapCmd_GetValue_0_0017B7A0, (Fn)MapCmd_SetDoor_0_0017B780, (Fn)MapCmd_GetDoorState_0_0017B730, (Fn)MapCmd_RotateObject_0_0017B410, (Fn)MapCmd_MoveObject_0_0017B0F0, (Fn)MapCmd_SetGlow_0_0017B060, (Fn)MapCmd_GetGlow_0_0017AF20, (Fn)MapCmd_SetLight_0_0017ADE0, (Fn)MapCmd_GetLight_0_0017ABD0, (Fn)MapCmd_NopB_2_0017ABC0, (Fn)MapCmd_NopA_2_0017ABB0, (Fn)MapCmd_GetObjectState_0_0017B5A0, (Fn)MapCmd_StopObject_0_0017B4D0, (Fn)MapCmd_GetPlayerStat_0_0017AA40, (Fn)MapCmd_SpawnItem_0_0017DF20, (Fn)MapCmd_SetFlagBits_0_0017A920, (Fn)MapCmd_GetFlagWord_0_0017A890, (Fn)MapCmd_SetMapVar_0_0017A850, (Fn)MapCmd_NotifyEnemies_0_0017A790, (Fn)MapCmd_FadeTo_1_0017A650, (Fn)MapCmd_SetFlag2034_0_0017A640 };
