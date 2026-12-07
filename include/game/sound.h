#ifndef GAME_SOUND_H
#define GAME_SOUND_H

#include "common.h"
#include "game/core.h"
#include "game/sound_types.h"
#include "sdk/sifrpc.h"

#define SND_SE_MAX 0x2800 /* one past the last sound-effect id */

/* Sound effect ids, the index into snd_se_defs (0 to 0x27FF). A bank registers its ids when it
   loads; the banks are on the disc (STAZ.STZ), each naming its source S:\STA\work\se\<name>.stb:
   - se_menu (0x64-0x6B) and se_static (157 ids, 0x64-0x95B, the menu ones again) stay loaded;
   - se/mNNNs.mse (seNNN.stb), one per ten areas, the map's sounds, footsteps and landings
     included;
   - the STSE chunk of a weapon's model: swings and hits (all 167 melee weapons), 0x91A (those,
     bows and guns), 0x940 (the 15 bows), 0x91B and 0x94A (the 29 guns).
   Names come from the code that plays them; an id is silent while no loaded bank has it.
   Menu buttons: 0x2000 is circle (confirm), 0x4000 cross (back). */
/* The loudest sound effect volume: se.c clamps to it, Snd_SetSeVolume masks with it. */
#define SE_VOLUME_MAX 0x7F

/* SndDrv RPC: the IOP module that serves each target, and the commands the EE sends it (SndDrv_Call,
   Call1, CallArgs, CallWithData, CallRpc). The IOP side is not in this repository; commands are
   named after the EE functions that send them. */
#define SND_TARGET_DRV 0
#define SND_TARGET_BGM 3
#define SND_TARGET_SE 4
#define SND_TARGET_STRM 5

#define SND_CMD_BIND 0x10000
#define SND_CMD_START_THREAD 0x20000
#define SND_CMD_ALLOC_BUFFER 0x30000
#define SND_CMD_SET_PAN 0x40000
#define SND_CMD_SET_PARAM 0x60000
#define SND_CMD_SAVE_STATE 0x70000
#define SND_CMD_RESTORE_STATE 0x80000

#define BGM_CMD_INIT 0x10000
#define BGM_CMD_RESUME 0x02010000
#define BGM_CMD_DMA_DONE 0x02050000 /* Bgm_Tick, once its DMA has finished */
#define BGM_CMD_STOP 0x02060000
#define BGM_CMD_GET_STATUS 0x02070000
#define BGM_CMD_SET_VOLUME 0x02080000
#define BGM_CMD_APPLY_VOLUME 0x020A0000
#define BGM_CMD_SET_TRACK 0x020B0000
#define BGM_CMD_SET_REVERB 0x020D0000
#define BGM_CMD_STOP_AFTER_FADE 0x020E0000

#define SE_CMD_INIT 0x100
#define SE_CMD_SET_VOLUME 0x400
#define SE_CMD_OUTPUT_ON 0x500
#define SE_CMD_OUTPUT_OFF 0x600
#define SE_CMD_DMA_WAIT 0x800
#define SE_CMD_TRANSFER 0x900
#define SE_CMD_ALLOC_HEAP 0xA00 /* returns the IOP buffer of the SPU heap */
#define SE_CMD_DMA_STEP 0xB00
#define SE_CMD_RESET 0xC00 /* Se_Stop, between output off and on [guess] */
#define SE_CMD_QUEUE 0x1100
#define SE_CMD_SET_CHANNEL 0x10100
#define SE_CMD_STOP_GROUP 0x10300
#define SE_CMD_SEND 0x10700
#define SE_CMD_UNLOAD 0x10A00
#define SE_CMD_BIND_BANK 0x20000
#define SE_CMD_UPDATE_STATUS 0x20700
#define SE_CMD_PORT_VOLUME 0x20A00
#define SE_CMD_EFFECT 0x400800
#define SE_CMD_VOICES 0x411C00
#define SE_CMD_READ_STATUS 0x810200

#define STRM_CMD_INIT 0x30000
#define STRM_CMD_CLOSE 0x40000
#define STRM_CMD_EFFECT_VOLUME 0x50000 /* SndDrv_FlushEffects */
#define STRM_CMD_OPEN_FILE 0x03010000
#define STRM_CMD_OPEN 0x03020000
#define STRM_CMD_GET_STATUS 0x03030000
#define STRM_CMD_CLOSE_FILE 0x03040000
#define STRM_CMD_SET_MODE 0x03060000
#define STRM_CMD_STOP 0x03070000
#define STRM_CMD_SET_VOLUME 0x03090000
#define STRM_CMD_OPEN_NAME 0x030C0000 /* | channel, the file name as data */

typedef struct MapObjArea MapObjArea;

typedef enum SeId {
    /* se_menu */
    SE_MENU_OPEN = 0x64, /* the HUD opens the shop */
    SE_MENU_CLOSE = 0x65, /* the pause and merchant menus close */
    SE_MENU_CURSOR = 0x66, /* the cursor moves */
    SE_MENU_SELECT = 0x67, /* circle on an entry; an item is equipped */
    SE_MENU_DECIDE = 0x68, /* a dialog is accepted (save, sell, heal, repair); settings are kept */
    SE_MENU_SWITCH = 0x69, /* the screen changes to another menu: a page opens or cross backs out */
    SE_MENU_CHANGE = 0x6A, /* a setting or a quantity changes */
    SE_MENU_ERROR = 0x6B, /* refused: too many, not enough money, nothing to heal, broken item */
    /* se_static */
    SE_FOOTSTEP_0 =
            0xC8, /* footsteps: four variants from here, by surface (Player_PlayFootstepSe) */
    SE_FOOTSTEP_1 = 0xCD,
    SE_PLAYER_FALL = 0x118,
    SE_PLAYER_DEATH = 0x128, /* three variants from here */
    SE_PLAYER_LAND_WATER = 0x127, /* landing in water (surface 16) */
    SE_HEARTBEAT = 0x12C, /* HP at 30% or less, with a vibration */
    SE_STATUS_DARK = 0x12D,
    SE_STATUS_PARALYZE = 0x12F,
    SE_STATUS_POISON = 0x131,
    SE_STATUS_CURSE = 0x133,
    SE_STATUS_SEAL = 0x135,
    SE_STATUS_GRAVITY = 0x137,
    SE_STATUS_OVERWEIGHT = 0x139,
    SE_PLAYER_HURT = 0x13B,
    SE_RECOVER = 0x13C, /* a healing or repair item; Player_PlayLevelUpSe(0) */
    SE_BUFF = 0x140, /* a buff item; Player_PlayLevelUpSe(1) */
    SE_EQUIP_BREAK = 0x141, /* wear breaks an equipped item */
    SE_HUD_MENU_A = 0x2BC, /* the HUD opens the save menu */
    SE_HUD_MENU_B = 0x2BD, /* the HUD opens a menu (event 0x1F) */
    SE_FOOTSTEP_2 = 0x8A2,
    SE_FOOTSTEP_4 = 0x8A7,
    SE_FOOTSTEP_3 = 0x8AC,
    SE_FOOTSTEP_8 = 0x8B1,
    SE_FOOTSTEP_11 = 0x8CA,
    SE_FOOTSTEP_9 = 0x8CF,
    SE_LAND_0 = 0x8EA, /* landings by surface (Player_PlayLandingSe); 0 and 12 share one */
    SE_LAND_1 = 0x8EB,
    /* map banks */
    SE_FOOTSTEP_5 = 0x8B6,
    SE_FOOTSTEP_6 = 0x8BB,
    SE_FOOTSTEP_14 = 0x8C0,
    SE_FOOTSTEP_7 = 0x8C5,
    SE_FOOTSTEP_10 = 0x8D4, /* in no bank on the disc */
    SE_FOOTSTEP_WATER = 0x8D9, /* surface 16 */
    SE_FOOTSTEP_12 = 0x8DE, /* one variant */
    SE_FOOTSTEP_13 = 0x8E3, /* one variant */
    SE_LAND_2 = 0x8EC, /* and 13 */
    SE_LAND_4 = 0x8ED,
    SE_LAND_3 = 0x8EE,
    SE_LAND_8 = 0x8EF,
    SE_LAND_5 = 0x8F0,
    SE_LAND_6 = 0x8F1,
    SE_LAND_14 = 0x8F2,
    SE_LAND_7 = 0x8F3,
    SE_LAND_11 = 0x8F4,
    SE_LAND_9 = 0x8F5,
    SE_LAND_10 = 0x8F6, /* in no bank on the disc */
    /* weapon banks */
    SE_WEAPON_RAISE = 0x91A, /* a gun is raised or a bow drawn */
    SE_GUNSHOT = 0x91B,
    SE_SWING_1 = 0x924, /* melee swings by attack kind */
    SE_SWING_3 = 0x925,
    SE_SWING_4 = 0x926,
    SE_SWING_2 = 0x927,
    SE_HIT_ENEMY = 0x928, /* + material * 4 (six materials), then 0 to 3 like the swings */
    SE_BOW_RELEASE = 0x940,
    SE_RELOAD = 0x94A,
    SE_HIT_OBJECT = 0x952, /* + material (0x952-0x957 in the banks) */
    SE_NONE = 0x270F /* in no bank: plays nothing */
} SeId;

/* Snd_SetOutputMode's mode: the sound page's output row cycles it, and the option screen shows
   it by name (option_output_names). */
typedef enum SndOutputMode {
    SND_OUTPUT_MONO = 0, /* "MONO"; centres every pan (sound_types.h, sound_emitter.c) */
    SND_OUTPUT_STEREO = 1, /* "STEREO"; the save default (save_build.c) */
    SND_OUTPUT_DOLBY = 2 /* "Dolby ProLogic II" */
} SndOutputMode;

typedef void *(*SndDrvRpcHandler)(u32 fno, void *data, s32 size, s32 *reply_size);

extern sptr bgm_dma_alloc;
extern u8 *bgm_dma_buf;
extern s32 bgm_dma_buf_size;
extern BgmPort bgm_ports[4];
extern BgmState bgm_state;
extern const char map_se_path_fmt[16];
extern SeBankDma se_bank_dma;
extern s32 se_bank_upload_state;
extern s32 se_calc_vol_l;
extern s32 se_calc_vol_r;
extern u8 *se_cmd_ptr;
extern u8 se_cmd_queue[];
extern s32 se_cmd_reply_size;
extern SeOutput se_output;
extern s32 se_port_upload_state;
extern sceSifDmaData se_sif_dma;
extern SeSpuHeap se_spu_heap;
extern SeState se_state;
extern SeUpload se_upload;
extern u8 snd_bank_loaded[4];
extern SndBankLoad snd_bank_loads[4];
extern SndCh snd_channels[64];
extern f32 snd_default_falloff;
extern f32 snd_default_inner_radius;
extern volatile s32 snd_effect_volume;
extern s8 snd_emit_enabled;
extern s32 snd_emit_skip;
extern SndLoadCtl snd_load;
extern s32 snd_next_channel;
extern SndCh *snd_request;
extern SndSeDef snd_se_defs[SND_SE_MAX];
extern SndState snd_state;
extern StamChunk **snd_system_bank_file;
extern SndBankUpload snd_upload;
extern u8 snd_upload_buf[0x40000];
extern u16 strm_drv_active;

s32 Bgm_ApplyVolume(u16 volume0, u16 volume1);
s32 Bgm_DrvGetStatus(void);
s32 Bgm_GetState(void);
s32 Bgm_Init(void);
s32 Bgm_Play(u8 *bank, u8 *index, u8 *data, s32 size, u32 set_idx, u32 seq_idx, BgmTrack *out);
s32 Bgm_Poll(void);
s32 Bgm_Resume(void);
s32 Bgm_SetTrackParam(s32 port, void *data_in, s32 size, s32 param, u16 vol_r, u16 vol_l);
void Bgm_SetVolume(u16 volume0, u16 volume1);
s32 Bgm_Stop(void);
s32 Bgm_StopAfterFade(void);
void Bgm_TickWrap(void);
void MapSe_BindBank(StamChunk *root, void *file);
void MapSe_Flush(void);
void MapSe_Init(void);
s32 MapSe_IsReady(void);
void MapSe_Request(s32 area_id, s32 force);
s32 Se_AllocIopHeap(void);
s32 Se_ApplyEffect(s32 slot);
s32 Se_BindBank(s32 port, s32 bank);
s16 Se_Cos(s32 angle);
s32 Se_DmaBegin(u32 iop_addr, void *src, s32 size);
s32 Se_DmaStep(void);
s32 Se_FindFreeBank(void);
s32 Se_FindFreePort(void);
void Se_FlushQueue(void);
s32 Se_FreeEffect(s32 slot);
s32 Se_FreePort(s32 port);
s32 Se_GetFlag(void);
s32 Se_Init(void);
s32 Se_IsVoiceActive(s32 voice);
void Se_ParseVoiceMap(u8 *data);
s32 Se_PollTransfer(void);
s32 Se_PollTransferB(void);
void Se_QueueCommand(u8 cmd, s32 count, ...);
s32 Se_ReadStatus(void);
s32 Se_RegisterEffect(s32 mode, s16 depth_l, s16 depth_r, s16 delay, s16 feedback, s32 id);
void Se_SendCommand(u32 core, u32 voice);
void Se_SendVoiceParams(s32 count_in, SeVoiceParam *params);
s32 Se_SetBankSlot(s32 bank, s32 spu_addr);
s32 Se_SetChannel(s32 channel, s32 bank, s32 param);
void Se_SetMasterVolume(s32 volume);
void Se_SetPortVolume(s32 port, s16 volume);
void Se_SetSpuBase(s32 addr);
s32 Se_SetVoiceParams(s32 voice, s32 port, u8 param_a, u8 param_b, u8 loop);
s16 Se_Sin(s32 angle);
void Se_Start(void);
void Se_Stop(void);
void Se_StopGroup(s32 group);
s32 Se_StopVoice(s32 voice);
s32 Se_TransferBank(s32 bank, void *buf, u32 size);
s32 Se_UnloadBank(s32 bank);
void Se_UpdateStatus(void);
s32 Se_UploadBank(s32 bank, void *buf, u32 size);
s32 Se_UploadPort(s32 port, void *buf, u32 size);
s32 Se_WaitDma(void);
s32 SndBank_IopTransferA(StamBlock *block, u32 group);
s32 SndBank_IopTransferB(StamBlock *block, u32 group);
s32 SndBank_IopTransferC(StamBlock *block, u32 group);
s32 SndBank_LoadStam(StamChunk *chunk);
s32 SndBank_LoadStep(StamBlock *block, u32 group);
s32 SndBank_RegisterSet(StamChunk *chunk, s32 group);
s32 SndBank_TransferStep(StamBlock *block, u32 group);
s32 SndBank_UnregisterSet(StamBlock *block, s32 group);
s32 SndCh_IsPlaying(s32 ch_id);
void SndCh_OffsetPositions(Vec *offset);
void SndCh_PauseAll(void);
void SndCh_ResumePaused(void);
s32 SndCh_SetDir(s32 ch_id, Vec *dir);
s32 SndCh_SetDirPower(s32 ch_id, f32 power);
s32 SndCh_SetFalloff(s32 ch_id, f32 value);
s32 SndCh_SetPitch(s32 ch_id, s16 pitch);
s32 SndCh_SetPositionStatic(s32 ch_id, Vec *pos);
s32 SndCh_SetRadius(s32 ch_id, f32 *radii);
s32 SndCh_SetVolume(s32 ch_id, s16 volume);
s32 SndCh_Stop(s32 ch_id);
void SndCh_StopAllUnlooped(void);
void SndCh_StopGroup(s32 group);
s32 SndCh_StopNow(s32 ch_id);
void SndCh_Update3D(SndCh *ch);
void SndDrv_AllocBuffer(void);
s32 SndDrv_AllocIopBuffer(s32 size);
s32 SndDrv_Bind(void);
s32 SndDrv_Call(s32 target, s32 blocking, s32 cmd);
s32 SndDrv_Call1(s32 target, s32 blocking, s32 cmd, s32 arg);
s32 SndDrv_CallArgs(s32 target, s32 blocking, s32 cmd, ...);
s32 SndDrv_CallWithData(s32 target, s32 blocking, s32 ssize, s32 rsize, s32 cmd, void *src);
s32 SndDrv_FlushEffects(void);
s32 *SndDrv_GetRecvBuffer(void);
s32 SndDrv_IsInitialized(void);
void SndDrv_RestoreState(void);
void SndDrv_SaveState(void);
void SndDrv_SetCallback(s32 index, SndDrvRpcHandler handler);
void SndDrv_SetPan(s32 id, u16 value_a, u16 value_b);
void SndDrv_SetParam(s32 param, s32 value);
void SndDrv_SetPortParam(s32 port, s32 iop_addr, s32 size);
void SndDrv_SetReverb(s32, s32, s32);
s32 SndDrv_Shutdown(void);
s32 SndDrv_StartThread(void);
void SndEmit_Init(void);
void SndEmit_KillAll(void);
void SndEmit_OffsetPositions(Vec *offset);
void SndEmit_SetEnabled(s32 enabled);
void SndEmit_SpawnFromMap(MapObjArea *area);
void SndEmit_StopAllA(void);
void SndEmit_StopAllB(void);
void SndEmit_Update(void);
s32 Snd_CancelBankLoad(s32 group);
void Snd_CancelHandBank(void);
s32 Snd_CountActiveVoices(void);
void Snd_FadeOutBgm(void);
s32 Snd_Init(void);
s32 Snd_IsBankLoaded(u32 group);
void Snd_LoadBank(MapObjArea *area);
void Snd_LoadBankWrap(MapObjArea *area);
s32 Snd_LoadSystemBank(MemPool *pool);
s32 Snd_PlaySe(u32 id, s32 volume);
s32 Snd_PlaySeAt(u32 id, s32 volume, Vec *pos);
s32 Snd_PlaySeAtHandle(u32 id, s32 volume, void *handle, s32 offset);
s32 Snd_PlaySeAttached(u32 id, s32 volume, Vec *pos);
void Snd_QueuePortVolume(void);
s32 Snd_RequestHandBank(void);
void Snd_RequestMapBgmBank(void);
void Snd_RequestMapSeBank(s32 area_id);
void Snd_SetAllPortVolume(s32 volume);
void Snd_SetBank1Offset(s32 offset, s32 unused);
void Snd_SetBank2Offset(s32 offset, s32 unused);
void Snd_SetBankArea(s32 area_id);
void Snd_SetBgmBankRequested(void);
void Snd_SetBgmVolume(s32 volume);
void Snd_SetOutputMode(s32 mode);
void Snd_SetSeVolume(s32 volume);
void Snd_Shutdown(void);
void Snd_StartBgm(s32 volume);
void Snd_StopAll(void);
void Snd_Update(void);
s32 Snd_UpdateArea(void);
s32 Snd_UpdateBankLoad(void);
void Strm_DrvClose(void);
void Strm_DrvCloseFile(s32 ch);
s32 Strm_DrvGetStatus(void);
void Strm_DrvInit(void);
s32 Strm_DrvOpen(s32 ch, s32 lsn, s32 buf_size);
s32 Strm_DrvOpenFile(s32 ch, void *name, s32 buf_size);
s32 Strm_DrvSetMode(s32 ch, s32 loop);
void Strm_DrvSetVolume(s32 ch, u16 volume0, u16 volume1);
void Strm_DrvStop(s32 ch);
s16 Strm_GetVolume(void);
s32 Strm_PlayFile(const char *path, s32 mode, s32 loop);
void Strm_SetFadeStep(s32 step);
void Strm_SetVolume(u16 volume);
void Strm_Stop(void);
void Strm_Update(void);
#endif
