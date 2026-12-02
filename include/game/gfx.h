/* Declarations src/game/gfx/ owns (or that only it uses so far). */
#ifndef GAME_GFX_H
#define GAME_GFX_H

#include "common.h"
#include "sdk/libvu0.h"
#include "sdk/libgraph.h"
#include "game/mdl.h"

/* One mesh's overlay pass, from Mdl_DrawWithOverlay to ScreenFx_DrawModelOverlay: the model, its
 * instance, the mesh and its KAGG record chain, the light direction in view space (w: the depth
 * the overlay is cast over), the mesh's depth range and the file's relocation offset. */
typedef struct {
    MdlRes *model; /* 0x00 */
    MdlInst *inst; /* 0x04 */
    s32 mesh; /* 0x08 */
    u8 *kagg; /* 0x0C */
    Vec dir; /* 0x10 */
    f32 near; /* 0x20 */
    f32 far; /* 0x24 */
    s32 reloc; /* 0x28 MemPoolBlock dest - addr */
    s32 pad_2C;
} MdlOverlay;

/* A light of the area's two groups, or the ambient one: a copy of a kind-0 MapFog (Light_Add).
 * Light_UpdateModel blends the colours and fog ranges of the lights near the camera. */
typedef struct {
    sceVu0FVECTOR pos; /* 0x00 w: its reach */
    sceVu0FVECTOR color; /* 0x10 0..1; w: added to the facing term */
    sceVu0FVECTOR range; /* 0x20 the fog range, as MapFog.range */
    f32 intensity; /* 0x30 percent */
    f32 exponent; /* 0x34 of the falloff over the reach */
    u8 used : 1; /* 0x38 */
    u8 pad_39[7];
} Light;

/* The fog registers of one frame buffer (Fog_ApplyDefault): the VU1 fog parameters and FOGCOL. */
typedef struct {
    Vec params; /* 0x00 */
    Vec color; /* 0x10 */
} FogRegs;

/* The lights and the fog they make. */
typedef struct {
    FogRegs fog[2]; /* 0x0000 per frame buffer */
    Light current; /* 0x0040 the blend, smoothed (LightGroup_Get(-1)) */
    Light accum; /* 0x0080 the blend being summed (Light_CalcIntensity) */
    Light ambient; /* 0x00C0 Light_SetAmbient (LightGroup_Get(-2)) */
    Light lights[2][64]; /* 0x0100 */
    u16 next[2]; /* 0x2100 where Light_Add starts looking */
    u16 count[2]; /* 0x2104 */
    u8 pad_2108[8];
} LightState;

/* A point light of the area's two groups (PointLight_Add). Its colour and the two words after
 * it are blended over the lights near the camera into the radial blur (PointLight_Update). */
typedef struct {
    sceVu0FVECTOR pos; /* 0x00 w: its reach */
    f32 intensity; /* 0x10 percent */
    f32 exponent; /* 0x14 of the falloff over the reach */
    f32 unk_18; /* 0x18 added to the facing term */
    u8 alpha; /* 0x1C */
    u8 r;
    u8 g;
    u8 b;
    u16 radius; /* 0x20 */
    u8 angle_step; /* 0x22 */
    u8 used; /* 0x23 */
    u8 pad_24[0xC];
} PointLight;

/* The point lights and their blend. */
typedef struct {
    f32 sum[6]; /* 0x000 alpha, r, g, b, radius, angle_step, each weighted by intensity */
    u8 pad_18[8];
    PointLight unk_20; /* 0x020 */
    PointLight blend; /* 0x050 the blended values */
    PointLight base; /* 0x080 PointLight_Init's defaults */
    PointLight lights[2][32]; /* 0x0B0 */
    u8 pad_CB0[4];
    u16 count[2]; /* 0xCB4 */
    u8 pad_CB8[8];
} PointLightState;

/* A screen rectangle for Draw_Sprite, in GS fixed point (1/16 pixel, the screen centred on 0x800),
 * drawn as two triangles: its corners, texture corners, colour and PRIM bits. */
typedef struct {
    s32 x0; /* 0x00 */
    s32 y0;
    s32 z0;
    u8 pad_0C[4];
    s32 x1; /* 0x10 */
    s32 y1;
    s32 z1;
    u8 pad_1C[4];
    s32 u0; /* 0x20 used when textured */
    s32 v0;
    u8 pad_28[8];
    s32 u1; /* 0x30 */
    s32 v1;
    u8 pad_38[0xC];
    u32 color; /* 0x44 RGBA */
    u8 pad_48[4];
    u8 gouraud : 1; /* 0x4C PRIM IIP */
    u8 textured : 1; /* PRIM TME */
    u8 blend : 1; /* PRIM ABE */
    u8 pad_4C : 5;
    u8 pad_4D[3];
} SpriteRect;

/* A motion blur: the last frame drawn again, offset, forwards and backwards (ScreenFx_DrawMotionBlur). */
typedef struct ScreenFxEcho {
    s32 dx; /* 0x0 */
    s32 dy; /* 0x4 */
    s16 buffer; /* 0x8 which frame buffer to read */
    u8 alpha; /* 0xA the forward copies */
    u8 alpha2; /* 0xB the backward copies */
} ScreenFxEcho;

/* A radial blur: the frame copied into a small buffer, tinted, and drawn back in rings of copies
 * (ScreenFx_DrawRadialBlur; ScreenFx_InitEntry sets the defaults). */
typedef struct ScreenFxBlur {
    u32 fbp; /* 0x00 the small buffer, GS FRAME FBP */
    u16 width; /* 0x04 */
    u16 height; /* 0x06 */
    u8 r; /* 0x08 the tint */
    u8 g;
    u8 b;
    u8 alpha; /* 0x0B of the first ring, falloff/128 each ring after */
    s16 unk_0C; /* 0x0C */
    s16 unk_0E;
    s16 unk_10;
    s16 unk_12;
    u16 radius; /* 0x14 per ring */
    u16 angle; /* 0x16 degrees, of the first copy in a ring */
    u16 angle_step; /* 0x18 */
    u8 copies; /* 0x1A rings, 0 off */
    u8 falloff; /* 0x1B */
    s8 buffer; /* 0x1C which frame buffer to read */
    s8 unk_1D; /* 0x1D */
    s8 angle_speed; /* 0x1E */
    s8 dither; /* 0x1F GS DTHE while drawing */
} ScreenFxBlur;

/* The weather overlay: two grids of points moving like a spring mesh, blended over time. */
typedef struct {
    f32 color[3]; /* 0x000 Weather_GetState */
    f32 scale; /* 0x00C */
    Rec4B pos[2][8][11]; /* 0x010 */
    Rec4B vel[2][8][11]; /* 0x2D0 */
    f32 t; /* 0x590 the blend between the grids */
} Weather;

/* The screen effects drawn over the frame (ScreenFx_DrawAll), each with its enable bit. */
typedef struct {
    s32 layer; /* 0x000 GsPkt layer */
    u8 pad_04[0xC];
    ScreenFxEcho echo[2]; /* 0x010 */
    s32 unk_28;
    s32 unk_2C;
    f32 unk_30; /* 0x030 the depth ScreenFx_ProjectPoint projects */
    u8 pad_34[0x64];
    s16 unk_98; /* 0x098 */
    u8 pad_9A[6];
    Vec fade_color; /* 0x0A0 */
    ScreenFxBlur blur[2]; /* 0x0B0 */
    Vec filter; /* 0x0F0 the colour filter */
    Vec filter_to; /* 0x100 ScreenFx_SetFadeTarget */
    Vec filter_from; /* 0x110 */
    f32 filter_time; /* 0x120 */
    f32 filter_duration; /* 0x124 */
    u8 pad_128[8];
    Weather weather; /* 0x130 */
    u8 pad_6C4[4];
    struct {
        u64 motion_blur : 1; /* 0x6C8 echo[0] */
        u64 motion_blur2 : 1; /* echo[1] */
        u64 shift : 1;
        u64 color_filter : 1;
        u64 radial_blur : 1; /* blur[0] */
        u64 radial_blur2 : 1; /* blur[1] */
        u64 weather : 1;
        u64 enabled : 1;
        u64 pad : 56;
    } flags;
    f32 prev_view[4][4]; /* 0x6D0 the camera matrix of the frame before (ScreenFx_ProjectPoint) */
} ScreenFx;

extern ScreenFx screen_fx_002F19B0;

/* The GS DIMX register, the dither matrix: sixteen 3-bit entries four bits apart, two a byte. */
typedef union {
    u64 d;
    struct {
        u8 e0 : 3;
        u8 : 1;
        u8 e1 : 3;
        u8 : 1;
    } b[8];
} GsDimx;

extern GsDimx
        screen_fx_update_sbss_00201F78; /* ScreenFx_Init sets it, the screen effects send it */

/* Below: generated by tools/headers.py from the units' own declarations. */

/* A DMA chain tag: its id and quadword count, its address and the quadword's upper half. In the
 * second quadword of a layer entry (GsPacket.cur) the upper half holds the layer chain's last tag
 * and the address the chain starts at. */
typedef union DmaTag {
    u128 q;
    struct {
        u32 id; /* qwc in the low half, the tag id from bit 28 */
        u32 addr;
        union DmaTag *last;
        u32 first;
    } s;
    u64 d[2];
    u32 w[4];
} DmaTag;

/* The GS packet buffer: two chains of 32-byte entries in the VU1 program's memory
 * (Gfx_UploadVu1Program), the layer cursor with its stack, and the open DMA chain. */
typedef struct {
    s32 buf; /* 0x00 */
    s32 size; /* 0x04 */
    s32 depth; /* 0x08 of the layer stack, -1 empty */
    s32 cur; /* 0x0C the current layer's entry */
    s32 stack[16]; /* 0x10 */
    s32 next; /* 0x50 where the next chain starts */
    s32 wp; /* 0x54 the open chain's write pointer, 0 none */
    s32 tag; /* 0x58 the open chain's header */
    s32 bufs[2]; /* 0x5C */
    s32 unk_64;
    s32 base; /* 0x68 the chain the layers index */
    s32 start; /* 0x6C the frame's first free quadword */
} GsPacket;

extern GsPacket gs_packet_002F1940;
/* The display's double buffer (Gfx_FlipBuffers swaps it each frame), and a copy of it set up for
   drawing context 2. */
extern sceGsDBuff gs_dbuff;
extern sceGsDBuff gs_dbuff_ctxt2;
extern Mtx game_main_bss_002F1680;
extern Mtx sound_emitter_bss_002F16C0; /* the view matrix */
extern Mtx game_main_bss_002F1700;
extern Mtx game_main_bss_002F1740;
extern Mtx game_main_bss_002F1780;
extern Mtx game_main_bss_002F17C0;
extern Mtx game_main_bss_002F1800;
extern Mtx game_main_bss_002F1880;
extern Mtx game_main_bss_002F18C0;
extern Mtx game_main_bss_002F1900;
extern Mtx mdl_draw_with_overlay_bss_002F15C0;
extern const s8 texture_find_rodata_001FB8F8[];
extern const s8 texture_find_rodata_001FB908[];

/* A capsule drawn as wire rings (game_settings.debug_lines: colliders, weapon segments). */
typedef struct {
    Vec pos; /* 0x00 one end; w: the radius */
    Vec dir; /* 0x10 unit vector to the other end; w: the length */
    Mtx m; /* 0x20 */
    u32 col; /* 0x60 RGBA */
} DrawCapsule;

void Draw_Rect(s32 a0, s32 a1, s32 a2, s32 a3, s32 col);
void Draw_DebugCapsule(DrawCapsule *s);
void Fog_ApplyDefault(void);
void Fog_UpdatePlanes(void);

extern Vec matrix_from_data_001F2100;
extern Vec matrix_from_data_001F2110;

void Gfx_FlipBuffers(void);
void Gfx_KickFrame(void);
void Gfx_Nop(void);
void Gfx_ResetBlendState(void);
void Gfx_SetFogScale(f32);
void Gfx_WaitDraw(void);
void GlowFx_Init(void);
s32 GlowFx_Start(void);
s32 GlowFx_Stop(f32 t, s32 i);
s32 GlowFx_StopAll(void);
void GlowFx_Update(f32);
s32 Glow_DrawList(s32, s32 *);
void Glow_Enable(s32 arg0);
void Glow_GetParams(s32 i, Vec *pos, Vec *color, f32 *radius, f32 *height);
void Glow_SetParams(s32 i, Vec *pos, Vec *color, f32 radius, f32 height);
s32 GlowFx_SetParams(s32 i, Vec *pos, Vec *color, f32 radius, f32 height);
s32 Glow_FindNear(s64 kinds, s32 max, s32 *ids, Vec *pos, s32 unused);
void Glow_OffsetAll(f32 *d);
void Glow_Reset(void);
void GsPkt_BeginADDirect(void);
void GsPkt_BeginAD(void);
void GsPkt_BeginFrame(void);
void GsPkt_CloseChain(void);
void GsPkt_Commit(void);
void GsPkt_DrawClearRect(void);
void GsPkt_EndADDirect(void);
void GsPkt_EndAD(void);
void GsPkt_EndLayerEx(s32);
void GsPkt_EndLayer(void);
void GsPkt_Flush(void);
s32 GsPkt_GetLayerCount(void);
s32 GsPkt_GetUsedQw(void);
void GsPkt_Nop(void);
void GsPkt_ResetLayer(void);
void GsPkt_SetLayerB(s32, s32);
void GsPkt_SetLayerRange(s32, s32);
void GsPkt_SetLayerTop(s32);
void GsPkt_SetLayer(s32, s32);
void LightGroup_Clear(s32 i);
s32 Light_Add(s32 idx, Vec *a, Vec *b, Vec *c, f32 f0, f32 f1, f32 f2, f32 f3);
void Light_Init(void);
void Light_SetAmbient(Vec *, Vec *, f32);
void Light_UpdateModel(void *, s32);
void PointLightGroup_Clear(s32 i);
void PointLight_Init(void);
void PointLight_Update(void *);
void ScreenFx_Begin(s32, s32, s32);
void ScreenFx_DrawAll(void);
void ScreenFx_DrawBars(u8 a0);
void ScreenFx_DrawLetterbox(void);
void ScreenFx_DrawRestore(void);
void ScreenFx_InitEntry(ScreenFxBlur *b);
void ScreenFx_Init(void);
void ScreenFx_SetEnabledB(s32);
void ScreenFx_SetEnabled(s32);
void ScreenFx_Update(f32);
void TexAnim_DrawAll(void);
void TexAnim_FreeAll(void);
void TexAnim_InitTables(void);
void TexAnim_Init(void);
void TexAnim_SetScroll(s32, s32, f32, f32);
void TexAnim_Tick(f32);
void Tex_BeginFrame(void);
void Tex_FlushAll(void);
void Vram_Reset(void);
/* Declared here by their owner, for the units that call them (the definition's spelling). */
void Color_Double(f32 unused, u8 *c);
void Color_Pulse(f32 t, u8 *c);
void Color_PulseB(f32 t, u8 *c);
void Fog_SetReg(Vec *params, Vec *color);
s32 Glow_Add(s32 kind, f32 *a, f32 *b, f32 r, f32 h);
void Light_CopyColor(Vec *dst, Vec *range);
void Light_OffsetAll(f32 *arg0);
s32 PointLight_Add(
        s32 idx, Vec *v, f32 f0, f32 f1, f32 f2, f32 f3, u8 c0, u8 c1, u8 c2, u8 c3, u16 h, u8 c4);
void PointLight_OffsetAll(f32 *arg0);
void ScreenFx_DrawCopy(s32 w, s32 h);
void ScreenFx_DrawSprite(Word2 *a0, u32 a1, u32 a2, MdlOverlay *a3);
void ScreenFx_Draw(Vec *arg0);
f32 *ScreenFx_EnableWeather(s32 on);
void ScreenFx_SetFadeColor(f32 *arg0);
void ScreenFx_SetFadeTarget(Vec *color, f32 duration);
void ScreenFx_SetFlashParams(u8 a0, u8 a1, u8 a2, u8 a3, u16 a4, u8 a5);
void Weather_RespawnParticle(s32 a0_in);

extern Vec player_data_001F2070[];
extern Vec player_data_001F2080[4];
extern Vec player_data_001F20C0[4];

/* Functions the game's units call across files. */
void ScreenFx_DrawModelOverlay(MdlOverlay *arg0);
void GsPkt_DrawFadeRect(s32 a0);
s32 Gfx_SphereInFrustum(Vec *s_in);
void GsPkt_PushTag(DmaTag *pkt);
void GsPkt_AddRegData(u32 reg, u64 data);
s32 GsPkt_AllocDirect(s32 arg0);
void GsPkt_SetReg(s32 a_in, u64 b);
void *GsPkt_Alloc(s32 qwc);
void GsPkt_SetBaseTex(void *arg0_in);
void Gfx_UploadVu1Program(s32 buf_in, s32 size_in);

extern u32 vu1_program[0xf40];

void Draw_Sprite(SpriteRect *s);
f32 *Weather_GetState(void);
s32 Weather_Update(f32 dt);
ScreenFxBlur *ScreenFx_GetParamsA(int v);
ScreenFxBlur *ScreenFx_GetParamsB(int v);
ScreenFxEcho *ScreenFx_GetParamsC(int v);
ScreenFxEcho *ScreenFx_GetParamsD(int v);
Light *LightGroup_Get(s32 i);
void Glow_Init(void);
void Gfx_EndScene(void);
void Vram_Init(s32 a0, s32 a1);
void Display_BuildProjection(f32 (*matrix)[4], f32 screen_scale, f32 near_plane, f32 far_plane);
void Vram_Clear(s32 y, s32 end);

extern s32 draw_sbss_00201F3C;

void Fog_BuildPlanes(MdlLights *o, Vec *a, Vec *b, Vec *c, Vec *d, Vec *pa, Vec *pb, Vec *pc,
        Vec *q0, Vec *q1, Vec *q2);
void GsPkt_ResetFrame(void);
void ScreenFx_DrawFlash(void);
void ScreenFx_DrawFade(void);
void ScreenFx_DrawDistort(void);

extern u8 game_main_bss_002F1840[64];
extern s32 gs_packet_sdata_00201C5C;
extern s32 model_draw_sbss_00201F48;
extern u32 model_emit_sbss_00201F4C;
extern u32 screen_fx_draw_sbss_00201F00;
extern u32 screen_fx_draw_sbss_00201EF4;
extern u32 screen_fx_begin_sbss_00201EF0;
extern u8 screen_fx_begin_sbss_00201F0C;
extern s32 sfx_draw_billboard_sbss_00201F40;
extern s32 texture_hash_sdata_00201CB4;
extern f32 gfx_build_view_matrices_sbss_00201F58, gfx_build_view_matrices_sbss_00201F5C,
        gfx_build_view_matrices_sbss_00201F60, gfx_build_view_matrices_sbss_00201F64,
        gfx_build_view_matrices_sbss_00201F68, gfx_build_view_matrices_sbss_00201F6C,
        gfx_build_view_matrices_sbss_00201F70, gfx_build_view_matrices_sbss_00201F74;
extern u32 gfx_upload_sbss_00201F38;
extern u32 gfx_upload_sbss_00201F44;
extern u8 glow_fx_sbss_002023AC;
extern s32 gs_packet_sbss_00201F28;
extern f32 gs_packet_sbss_00201F30, gs_packet_sbss_00201F34;
extern s32 gs_packet_sdata_00201C58;
extern f32 gs_packet_sdata_00201C60;
extern f32 gs_packet_sdata_00201C64, gs_packet_sdata_00201C68, gs_packet_sdata_00201C6C,
        gs_packet_sdata_00201C70, gs_packet_sdata_00201C74, gs_packet_sdata_00201C78;
extern u32 mdl_emit_strip_d_sbss_00201F54;
extern u32 model_emit_sbss_00201F50;
extern u16 screen_fx_begin_sbss_00201F04;
extern u16 screen_fx_begin_sbss_00201F08;
extern s32 sfx_all_sbss_00201F2C;
extern s32 tex_resident_sbss_00202018;
extern const s8 texture_hash_rodata_001FB910[];
#endif
