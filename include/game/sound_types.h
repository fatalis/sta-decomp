/* Records several units share, merged from their views (tools/type_views.py merge);
 * a member is named by its offset until it is understood. */
#ifndef GAME_SOUND_TYPES_H
#define GAME_SOUND_TYPES_H

#include "common.h"

/* A sound-effect channel: snd_ch_0022CBC0 holds 63 of them and, last, the request record
 * the Snd_PlaySe* functions fill before Snd_StartRequest copies it into a free channel. */
typedef struct {
    s8 active;
    s8 voice;
    s8 group;
    s8 restart;
    s16 unk_04;
    s16 unk_06;
    s16 volume;
    s16 base_volume;
    s16 pan;
    s8 state;
    s8 looped;
    Vec pos;
    f32 *attach_pos;
    f32 inner_radius;
    f32 falloff;
    f32 prev_dist;
    s32 sound_id;
    u8 **pos_base;
    s32 pos_offset;
    s16 pitch;
    s16 base_pitch;
    f32 unk_40;
    f32 dir_power;
    u8 pad_48[8];
    Vec dir;
    f32 box_x;
    f32 box_y;
    f32 box_z;
    u8 box_mode;
    s8 saved_state;
    s8 fade;
    u8 pad_6F[0x11];
} SndCh;

/* An entry of the sound table (sound_bank_load_bss_00222BC0, indexed by sound id, -1 when no
 * bank defines it), copied from a bank's header by SndBank_ParseHeader. Snd_StartRequest gives a
 * channel unk_00 and unk_01 (Se_SetVoiceParams' bank indices), the group (its port and the
 * stream flag), loop and the pitch offset. */
typedef union {
    s32 word;
    struct {
        s8 unk_00;
        s8 unk_01;
        s8 group;
        s8 loop : 2;
        s8 pitch : 6;
    };
} SndSeDef;

/* A sound source in a map area's se chunk (MapObjArea.se, se_count of them). */
typedef struct {
    f32 pos[4]; /* w: the emitter's radius */
    f32 unk_10[4];
    u16 sound_id;
    u16 type;
    f32 falloff;
    f32 unk_28;
    s32 unk_2C;
    u8 volume;
    u8 use_box;
    u16 sound_id2;
    f32 size[3];
} MapSeSource;

/* A map sound emitter (snd_emit_0026F0D0, 64 of them), spawned from the area's se records
 * (MapSeSource). type 0 loops while the listener is in range, 1 plays at random spots
 * around it, 2 and 3 play sound_id and sound_id2 inside a sphere or box. */
typedef struct {
    s32 sound_id;
    s32 ch;
    f32 radius;
    s32 use_box;
    f32 falloff;
    union {
        s32 sound_id2;
        f32 unk_14;
    };
    union {
        s32 ch2;
        f32 unk_18;
    };
    s8 volume;
    s8 active;
    s16 type;
    f32 pos[4];
    f32 unk_30[4];
    f32 box[3];
    u8 pad_4C[4];
} SndEmitter;

/* A sound-effect bank: its data in IOP memory and its place in sound RAM. */
typedef struct {
    u32 iop_addr;
    s32 unk_04;
    u32 spu_addr;
    u32 iop_size;
    s32 spu_size;
    s16 unk_14;
    s16 unk_16;
    u8 pad_18[8];
} SeBank;

/* A sound-effect port: the bank bound to it and the driver channel it plays on. */
typedef struct {
    u32 iop_addr;
    u32 size;
    s32 bank;
    s32 channel;
} SePort;

/* A sounding voice: its port and its bit in the driver's status word. */
typedef struct {
    s8 bit;
    s8 port;
    s8 state;
    u8 unk_3;
} SeVoice;

typedef struct {
    s32 id;
    s32 unk_04;
    s16 unk_08;
    s16 unk_0A;
    s32 unk_0C;
    s32 unk_10;
    s16 unk_14;
    s16 unk_16;
    u8 pad_18[8];
} SeSfx;

/* What Snd_Update sends for each channel (Se_SendVoiceParams). */
typedef struct {
    s32 volume;
    s32 pan;
    s32 unk_08;
    s32 pitch;
} SeVoiceParam;

/* A bank's SEEa record (Snd_LoadBank), the arguments of its Se_RegisterSfx call. */
typedef struct {
    s32 active;
    s32 bank;
    s16 param2;
    s16 param4;
    s32 param6;
    s32 param7;
} SndSfxParams;

/* The sound system's state (snd_state_0022EBC0). The arrays of eight are per sound group (four in
 * use: 0 the resident bank, 1 the map's, 2 the music, 3 the one Snd_BindMapSe finds in a model). */
typedef struct {
    s8 bank[8]; /* the SeState.banks entry the group's bank is in, -1 when none */
    s8 port[8]; /* the SeState.ports entry it plays through, -1 when none */
    s8 unk_10[8];
    u8 unk_18;
    u8 bgm_volume; /* Snd_SetBgmVolume */
    u8 se_volume; /* Snd_SetSeVolume; scales every channel in Snd_Update */
    u8 pad_1B;
    u32 unk_1C;
    s32 spu_addr[8]; /* where the group's bank goes in sound RAM */
    Vec unk_40;
    s32 unk_50;
    u8 output_mode; /* Snd_SetOutputMode; 0 centres every pan */
    u8 port_volume_pending; /* Snd_QueuePortVolume: Snd_Update sends se_volume to the ports */
    u8 sfx_pending; /* set when Snd_LoadBank registers sfx, cleared once Snd_Update applied it */
    u8 unk_57;
    s32 unk_58;
    s32 unk_5C;
    u8 bgm_playing;
    s8 bgm_fade_volume; /* what the music plays at; bgm_fading lowers it by 4 a frame */
    s8 bgm_fading;
    u8 pad_63[5];
    SndSfxParams sfx_params;
    s32 sfx; /* the Se_RegisterSfx handle of sfx_params */
} SndState;

/* The sound groups' load requests (snd_load_0022EC40), worked through by Snd_UpdateBgm. */
typedef struct {
    Flags8 flags[4]; /* per group: b0 load requested, b1 header registered, b2 channels stopped */
    s32 reset_pending; /* a load was cut off: Snd_UpdateBgm waits for the transfers first */
    s16 pending; /* some group has b0 set */
    s16 loading; /* the requested group's header is registered, its data loading */
    u8 pad_0C[4];
} SndLoadCtl;

/* A sound group's bank load (snd_bank_load_0022F040[group]): the step SndBank_LoadStep or
 * SndBank_TransferStep is at, the offset of the group's bank chunk in its source data, and flags
 * (b0: SndBank_ParseHeader has entered its sounds in the sound table). */
typedef struct {
    s32 state;
    s32 offset;
    s32 unk_08;
    Flags8 flags;
    u8 pad_0D[3];
} SndBankLoad;

/* A bank block on its way to the IOP through snd_upload_buf_0022F090 (snd_upload_0022F080), used
 * by SndBank_IopTransferA/B/C: offset into the block, step, size of this piece, bytes left. */
typedef struct {
    u32 offset;
    s32 state;
    u32 size;
    u32 remaining;
} SndBankUpload;

/* Sound RAM allocation (se_dma_bss_004BAA20): Se_TransferBank places a bank at next and moves it
 * on; Se_Init and Se_SetSpuBase set start and next. iop_buf is the IOP buffer driver command 0xA00
 * returns, the destination of every upload. */
typedef struct {
    s32 unk_00;
    s32 start;
    s32 next;
    s32 iop_buf;
} SeSpuHeap;

/* The sound-effect output (se_dma_bss_004BAA30): Se_Init sends volume to the driver (0x400);
 * Se_Start sets enabled once (0x500), Se_Stop checks it. */
typedef struct {
    s32 volume;
    s16 unk_04;
    u16 enabled;
    u8 pad_08[8];
} SeOutput;

/* An upload to IOP memory in 0x4000-byte pieces (se_dma_bss_004BAA40): Se_DmaBegin starts it,
 * Se_DmaStep sends each piece through the IOP buffer until remaining runs out. */
typedef struct {
    s32 iop_addr;
    s32 src;
    s32 remaining;
    s32 size_aligned;
    s32 size;
    s32 dma_id;
    s32 busy;
    s32 pad_1C;
} SeUpload;

/* The sound-effect system (se_state_004BA500). sfx[4] is the record sent to the driver. */
typedef struct {
    SeBank banks[16];
    SePort ports[8];
    SeVoice voices[64];
    SeSfx sfx[5];
    s8 voice_map[8][32]; /* voice index per port and status bit, or -1 */
} SeState;

/* A track Bgm_Play found: its sample data and size, unk_04 (from the track record), and the right
 * and left volumes it worked out from the bank's, entry's and record's volume and pan. */
typedef struct {
    u8 *data;
    s32 unk_04;
    s32 size;
    u16 vol_r;
    u16 vol_l;
} BgmTrack;

/* Streamed music (bgm_bss_004B9FA0): dma_id is the transfer Bgm_DmaChunk started (0 when none),
 * volume what Bgm_SetVolume sent, state what Bgm_GetState returns. */
typedef struct {
    s32 unk_00;
    s32 dma_id;
    u16 volume[2];
    u8 state;
    u8 unk_0D;
    u8 unk_0E;
    u8 unk_0F;
    s32 unk_10;
    s32 unk_14;
    u8 pad_18[8];
} BgmState;

/* The map's sound stream load (map_se_load_bss_004BC2D0): MapSe_Request sets request (and unk_08),
 * MapSe_LoadTask moves it to id, reads the file through task (size bytes, copied so far) and sets
 * ready, which MapSe_GetState returns. */
typedef struct {
    s32 request;
    s32 id;
    s32 unk_08;
    s32 ready;
    struct ResTask *task;
    u32 size;
    u32 copied;
    s32 pad_1C;
} MapSeLoad;

/* Se_TransferBank's upload of a bank to sound RAM (se_bss_004BA2E0): the step it is at, the bytes
 * left, where the next piece goes, the IOP buffers it sends through, the piece size and the DMA. */
typedef struct {
    s32 state;
    u32 remaining;
    u32 spu_addr;
    s32 iop_buf[2];
    u32 chunk;
    s32 dma_id;
    s32 pad_1C;
} SeBankDma;

/* The voice parameters Se_SendVoiceParams sends (se_voice_batch): up to 63 voices, one row each for the
 * two volumes, the voice and port, and the pitch. */
typedef struct {
    s16 param[4][63];
    s32 count;
    s32 pad_1FC;
} SeVoiceBatch;

/* The sound driver's status block (se_driver_status), copied from its reply by Se_ReadStatus; Se_GetFlag
 * returns unk_04. */
typedef struct {
    s32 unk_00;
    s32 unk_04;
    u8 pad_08[0x98];
} SeDriverStatus;

/* A music port (bgm_bss_004B9F20[4]): SndDrv_SetPortParam sets unk_00 / unk_04, Bgm_SetTrackParam
 * the rest; unk_08 is the offset Bgm_DmaChunk copies the port's data from. */
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    u16 unk_14;
    u16 unk_16;
    u8 unk_18;
    u8 pad_19[7];
} BgmPort;
#endif
