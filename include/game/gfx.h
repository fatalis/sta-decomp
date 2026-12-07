#ifndef GAME_GFX_H
#define GAME_GFX_H

#include "common.h"
#include "game/gfx_types.h"
#include "game/libvu0.h"
#include "game/mdl.h"
#include "sdk/libgraph.h"

/* A record of a mesh's KAGG chain (MdlOverlay.kagg): the quadword count of the packet that
 * follows it, ScreenFx_DrawSprite's loop count + 1 (0 ends the chain), the byte offset of the
 * next record (0 for the last). */
typedef struct MdlKagg {
    u32 qwc;
    s32 count;
    s32 next;
    u8 pad_C[4];
} MdlKagg;

/* One mesh's overlay pass, from Mdl_DrawWithOverlay to ScreenFx_DrawModelOverlay: the model, its
 * instance, the mesh and its KAGG record chain, the light direction in view space (w: the depth
 * the overlay is cast over), the mesh's depth range and the file's relocation offset. */
typedef struct {
    MdlRes *model;
    MdlInst *inst;
    s32 mesh;
    u8 *kagg;
    Vec dir;
    f32 near;
    f32 far;
    s32 reloc; /* MemPoolBlock dest - addr */
    s32 pad_2C;
} MdlOverlay;

/* A light of the area's two groups, or the ambient one: a copy of a kind-0 MapFog (Light_Add).
 * Light_UpdateFog blends the colours and fog ranges of the lights near the camera. */
typedef struct {
    Vec pos; /* w: its reach */
    Vec color; /* 0..1; w: added to the facing term */
    Vec range; /* the fog range, as MapFog.range */
    f32 intensity; /* percent */
    f32 exponent; /* of the falloff over the reach */
    u8 used : 1;
    u8 pad_39[7];
} Light;

/* The fog registers of one frame buffer (Fog_ApplyDefault): the VU1 fog parameters and FOGCOL. */
typedef struct {
    Vec params;
    Vec color;
} FogRegs;

/* The lights and the fog they make. */
typedef struct {
    FogRegs fog[2]; /* per frame buffer */
    Light current; /* the blend, smoothed (LightGroup_Get(-1)) */
    Light accum; /* the blend being summed (Light_CalcIntensity) */
    Light ambient; /* Light_SetAmbient (LightGroup_Get(-2)) */
    Light lights[2][64];
    u16 next[2]; /* where Light_Add starts looking */
    u16 count[2];
    u8 pad_2108[8];
} LightState;

/* A point light of the area's two groups (PointLight_Add). Its colour and the two words after
 * it are blended over the lights near the camera into the radial blur (PointLight_Update). */
typedef struct {
    Vec pos; /* w: its reach */
    f32 intensity; /* percent */
    f32 exponent; /* of the falloff over the reach */
    f32 facing; /* added to the facing term */
    u8 alpha;
    u8 r;
    u8 g;
    u8 b;
    u16 radius;
    u8 angle_step;
    u8 used;
    u8 pad_24[0xC];
} PointLight;

/* The point lights and their blend. */
typedef struct {
    f32 sum[6]; /* alpha, r, g, b, radius, angle_step, each weighted by intensity */
    u8 pad_18[8];
    PointLight unk_20;
    PointLight blend; /* the blended values */
    PointLight base; /* PointLight_Init's defaults */
    PointLight lights[2][32];
    u8 pad_CB0[4];
    u16 count[2];
    u8 pad_CB8[8];
} PointLightState;

/* A screen rectangle for Draw_Sprite, in GS fixed point (1/16 pixel, the screen centred on 0x800),
 * drawn as two triangles: its corners, texture corners, colour and PRIM bits. */
typedef struct {
    s32 x0;
    s32 y0;
    s32 z0;
    u8 pad_0C[4];
    s32 x1;
    s32 y1;
    s32 z1;
    u8 pad_1C[4];
    s32 u0; /* used when textured */
    s32 v0;
    u8 pad_28[8];
    s32 u1;
    s32 v1;
    u8 pad_38[0xC];
    u32 color; /* RGBA */
    u8 pad_48[4];
    u8 gouraud : 1; /* PRIM IIP */
    u8 textured : 1; /* PRIM TME */
    u8 blend : 1; /* PRIM ABE */
    u8 pad_4C : 5;
    u8 pad_4D[3];
} SpriteRect;

/* A motion blur: the last frame drawn again, offset, forwards and backwards (ScreenFx_DrawMotionBlur). */
typedef struct ScreenFxEcho {
    s32 dx;
    s32 dy;
    s16 buffer; /* which frame buffer to read */
    u8 alpha; /* the forward copies */
    u8 alpha2; /* the backward copies */
} ScreenFxEcho;

/* A radial blur: the frame copied into a small buffer, tinted, and drawn back in rings of copies
 * (ScreenFx_DrawRadialBlur; ScreenFx_InitRadialBlur sets the defaults). */
typedef struct ScreenFxBlur {
    u32 fbp; /* the small buffer, GS FRAME FBP */
    u16 width;
    u16 height;
    u8 r; /* the tint */
    u8 g;
    u8 b;
    u8 alpha; /* of the first ring, falloff/128 each ring after */
    s16 u0_off;
    s16 v0_off;
    s16 u1_off;
    s16 v1_off;
    u16 radius; /* per ring */
    u16 angle; /* degrees, of the first copy in a ring */
    u16 angle_step;
    u8 copies; /* rings, 0 off */
    u8 falloff;
    s8 buffer; /* which frame buffer to read */
    s8 soften;
    s8 angle_speed;
    s8 dither; /* GS DTHE while drawing */
} ScreenFxBlur;

/* The screen warp drawn while the player is in water: the frame drawn back through a grid of
 * points that move like a spring mesh, two such grids blended over time. */
typedef struct {
    f32 color[3]; /* the tint (WaterWarp_GetColor) */
    f32 scale;
    ShortVec2 pos[2][8][11];
    ShortVec2 vel[2][8][11];
    f32 t; /* the blend between the grids */
} WaterWarp;

/* The screen effects drawn over the frame (ScreenFx_DrawAll), each with its enable bit. */
typedef struct {
    s32 layer; /* GsPkt layer */
    u8 pad_04[0xC];
    ScreenFxEcho echo[2];
    s32 unk_28;
    s32 unk_2C;
    f32 shift_depth; /* the depth ScreenFx_ProjectPoint projects */
    u8 pad_34[0x64];
    s16 shift_holdoff; /* one-shot shift suppression counter (ScreenFx_DrawAll counts it down) */
    u8 pad_9A[6];
    Vec fade_color;
    ScreenFxBlur blur[2];
    Vec filter; /* the colour filter */
    Vec filter_to; /* ScreenFx_SetFilterTarget */
    Vec filter_from;
    f32 filter_time;
    f32 filter_duration;
    u8 pad_128[8];
    WaterWarp water_warp;
    u8 pad_6C4[4];
    struct {
        u64 motion_blur : 1; /* echo[0] */
        u64 motion_blur2 : 1; /* echo[1] */
        u64 shift : 1;
        u64 color_filter : 1;
        u64 radial_blur : 1; /* blur[0] */
        u64 radial_blur2 : 1; /* blur[1] */
        u64 water_warp : 1;
        u64 enabled : 1;
        u64 pad : 56;
    } flags;
    Mtx prev_view; /* the camera matrix of the frame before (ScreenFx_ProjectPoint) */
} ScreenFx;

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

/* A DMA chain tag: its id and quadword count, its address and the quadword's upper half. In the
 * second quadword of a layer entry (GsPacket.cur) the upper half holds the layer chain's last tag
 * and the address the chain starts at. */
/* PORTING: addr, last and first are 32-bit EE addresses, as the DMA hardware reads them. A 64-bit
   host needs the packet buffers, and everything a tag points at, below 4 GB, or tags that carry
   offsets. */
typedef union DmaTag {
    u128 q;
    struct {
        u32 id; /* qwc in the low half, the tag id from bit 28 */
        u32 addr;
        u32 last; /* low EE address of the chain's last tag */
        u32 first;
    } s;
    u64 d[2];
    u32 w[4];
} DmaTag;

/* A layer's entry in the packet buffer's layer table: the tag that links it to the next entry,
 * and the layer's own chain (chain.s.last: its last tag, chain.s.first: where it starts). */
typedef struct {
    DmaTag link;
    DmaTag chain;
} GsLayer;

/* The GS packet buffer: two layer tables in the VU1 program's memory, one filled while the other
 * is sent (Gfx_UploadVu1Program), the layer cursor with its stack, and the open DMA chain. */
typedef struct {
    s32 buf;
    s32 size;
    s32 depth; /* of the layer stack, -1 empty */
    GsLayer *cur;
    GsLayer *stack[16];
    Qword *next; /* where the next chain starts */
    Qword *wp; /* the open chain's write pointer, 0 none */
    Qword *tag; /* the open chain's header: a DMA tag and a GIF tag */
    GsLayer *bufs[2]; /* uncached addresses */
    s32 unk_64;
    GsLayer *base; /* the layer table being filled */
    Qword *start; /* the frame's first free quadword, after the layer table */
} GsPacket;

/* The frame's matrices, in the order the VU1 uploads read them: GsPkt_UploadMatrices sends the
   four from vu1_world_screen or the four from world_screen with one tag. */
typedef struct {
    Mtx vu1_world_screen;
    u8 world_screen[64];
    Mtx world_clip;
    Mtx clip_screen;
    Mtx view_screen;
} FrameMatrices;

/* A capsule drawn as wire rings (game_settings.debug_lines: colliders, weapon segments). */
typedef struct {
    Vec pos; /* one end; w: the radius */
    Vec dir; /* unit vector to the other end; w: the length */
    Mtx m;
    u32 col; /* RGBA */
} DrawCapsule;

extern f32 cull_far;
extern Vec default_light_ambient[];
extern Vec default_light_bone;
extern Vec default_light_colors[4];
extern Vec default_light_dirs[4];
extern Vec default_light_param;
extern FrameMatrices frame_mtx;
extern Mtx frame_view; /* the view matrix */
extern Mtx frame_view_clip;
extern Mtx frame_view_flip;
extern u8 glow_fx_count;
extern GlowPool glow_pool;
extern Glow glows[256];
extern s32 gs_alt_view;
extern s32 gs_clear_color;
/* The display's double buffer (Gfx_FlipBuffers swaps it each frame), and a copy of it set up for
   drawing context 2. */
extern sceGsDBuff gs_dbuff;
extern sceGsDBuff gs_dbuff_ctxt2;
extern s32 gs_dbuff_index;
extern s32 gs_packet_sent;
extern GsPacket gs_pkt;
extern f32 guard_y, guard_yw, guard_x, guard_xw, frustum_y, frustum_yw, frustum_x, frustum_xw;
extern u8 offscreen_active;
extern u32 offscreen_fbp;
extern u32 offscreen_h;
extern u32 offscreen_tbp;
extern u32 offscreen_w;
extern u32 offscreen_zbp;
extern GsDimx screen_dimx; /* ScreenFx_Init sets it, the screen effects send it */
extern ScreenFx screen_effects;
extern s32 tex_chunk_tag;
extern const s8 tex_magic_ttix[];
extern const s8 tex_prefix_txfn[];
extern const s8 tex_prefix_txmi[];
extern s32 tex_upload_flag;
extern Mtx view_mtx;
extern s32 vu1_billboard_addr;
extern u8 vu1_billboard_entry[];
extern Mtx vu1_clip_screen;
extern u8 vu1_entry_2710[];
extern u32 vu1_entry_2710_addr;
extern u8 vu1_entry_3C70[];
extern u32 vu1_entry_3C70_addr;
extern u32 vu1_mesh_clip_addr;
extern u8 vu1_mesh_clip_entry[];
extern u32 vu1_mesh_light_tex_addr;
/* Entry points of the VU1 microprogram Gfx_UploadVu1Program loads: byte addresses in VU1
 * micro memory, absolute symbols of vu1_program.s (MSCAL takes them >> 3). */
extern u8 vu1_mesh_light_tex_entry[];
extern s32 vu1_mesh_noclip_addr;
extern u8 vu1_mesh_noclip_entry[];
extern u32 vu1_mesh_setup_addr;
extern s32 vu1_prim_addr;
extern u8 vu1_prim_entry[];
extern u32 vu1_program[0xf40];
extern Mtx vu1_proj_view_screen;
extern u8 vu1_screen_model_entry[];
extern f32 vu1_wave0_phase, vu1_wave1_phase;
extern f32 vu1_wave0_pi, vu1_wave0_freq, vu1_wave0_amp, vu1_wave1_pi, vu1_wave1_freq, vu1_wave1_amp;
extern Mtx vu1_world_clip;

void Color_Double(f32 unused, u8 *c);
void Color_Pulse(f32 t, u8 *c);
void Color_PulseB(f32 t, u8 *c);
void Display_BuildProjection(Mtx *matrix, f32 screen_scale, f32 near_plane, f32 far_plane);
void Draw_DebugCapsule(DrawCapsule *cap);
void Draw_Rect(s32 left, s32 top, s32 right, s32 bottom, s32 col);
void Draw_Sprite(SpriteRect *rect);
void Fog_ApplyDefault(void);
void Fog_RangeToParams(Vec *dst, Vec *range);
void Fog_SetReg(Vec *params, Vec *color);
void Gfx_BeginFramePacket(void);
void Gfx_EndScene(void);
void Gfx_FlipBuffers(void);
void Gfx_InitGifTagTables(void);
void Gfx_Nop(void);
void Gfx_ResetBlendState(void);
void Gfx_SendPacket(void);
void Gfx_SetCullFar(f32 far);
s32 Gfx_SphereInFrustum(Vec *sphere);
void Gfx_UploadVu1Program(sptr buf_in, sptr size_in);
void GlowFx_Init(void);
s32 GlowFx_SetParams(s32 slot, Vec *pos, Vec *color, f32 radius, f32 height);
s32 GlowFx_Start(void);
s32 GlowFx_Stop(f32 fade, s32 slot);
s32 GlowFx_StopAll(void);
void GlowFx_Update(f32 dt);
s32 Glow_Add(s32 kind, Vec *pos, Vec *color, f32 radius, f32 height);
s32 Glow_FindNear(s64 kinds, s32 max, s32 *ids, Vec *pos, s32 unused);
Glow *Glow_Get(s32 i);
void Glow_GetParams(s32 id, Vec *pos, Vec *color, f32 *radius, f32 *height);
void Glow_Init(void);
void Glow_OffsetAll(Vec *offset);
void Glow_Release(s32 id);
void Glow_Reset(void);
void Glow_SetParams(s32 id, Vec *pos, Vec *color, f32 radius, f32 height);
s32 Glow_UploadList(s32 count, s32 *ids);
void GsPkt_AddRegData(u32 reg, u64 data);
void *GsPkt_Alloc(s32 qwc);
void *GsPkt_AllocDirect(s32 qwc);
void GsPkt_BeginAD(void);
void GsPkt_BeginADDirect(void);
void GsPkt_BeginFrame(void);
void GsPkt_CloseChain(void);
void GsPkt_Commit(void);
void GsPkt_DrawClearRect(void);
void GsPkt_DrawFadeRect(s32 color);
void GsPkt_EndAD(void);
void GsPkt_EndADDirect(void);
void GsPkt_EndLayer(void);
void GsPkt_Flush(void);
s32 GsPkt_GetLayerCount(void);
s32 GsPkt_GetUsedQw(void);
void GsPkt_Nop(void);
void GsPkt_PushLayer(s32 slot);
void GsPkt_PushTag(DmaTag *pkt);
void GsPkt_ResetFrame(void);
void GsPkt_ResetLayer(void);
void GsPkt_SetLayer(s32 layer, s32 slot);
void GsPkt_SetLayerB(s32 layer, s32 slot);
void GsPkt_SetLayerRange(s32 layer, s32 slot);
void GsPkt_SetLayerTop(s32 layer);
void GsPkt_SetReg(s32 reg_in, u64 data);
void GsPkt_UploadMatrices(void *src_in);
void LightGroup_Clear(s32 group);
Light *LightGroup_Get(s32 id);
s32 Light_Add(s32 group, Vec *pos, Vec *color, Vec *range, f32 reach, f32 facing, f32 intensity,
        f32 exponent);
void Light_BuildModelLights(MdlLights *out, Vec *dir0, Vec *dir1, Vec *dir2, Vec *dir3, Vec *col0,
        Vec *col1, Vec *col2, Vec *col3, Vec *ambient, Vec *extra);
void Light_Init(void);
void Light_OffsetAll(Vec *offset);
void Light_SetAmbient(Vec *range, Vec *color, f32 intensity);
void Light_UpdateDefaultLights(void);
void Light_UpdateFog(void *view, s32 mask);
void PointLightGroup_Clear(s32 group);
s32 PointLight_Add(s32 group, Vec *pos, f32 reach, f32 facing, f32 intensity, f32 exponent,
        u8 alpha, u8 r, u8 g, u8 b, u16 radius, u8 angle_step);
void PointLight_Init(void);
void PointLight_OffsetAll(Vec *offset);
void PointLight_Update(void *view);
void ScreenFx_BeginOffscreen(s32 fbp, s32 width, s32 height);
void ScreenFx_DrawAll(void);
void ScreenFx_DrawCopy(s32 w, s32 h);
void ScreenFx_DrawDistort(void);
void ScreenFx_DrawFade(u8 level);
void ScreenFx_DrawFlash(void);
void ScreenFx_DrawLetterbox(void);
void ScreenFx_DrawModelOverlay(MdlOverlay *ov);
void ScreenFx_DrawSprite(MdlKagg *rec, u32 width, u32 height, MdlOverlay *overlay);
ScreenFxEcho *ScreenFx_EnableMotionBlur(s32 on);
ScreenFxEcho *ScreenFx_EnableMotionBlur2(s32 on);
ScreenFxBlur *ScreenFx_EnableRadialBlur(s32 on);
ScreenFxBlur *ScreenFx_EnableRadialBlur2(s32 on);
void ScreenFx_EnableShift(s32 on);
f32 *ScreenFx_EnableWaterWarp(s32 on);
void ScreenFx_EndOffscreen(Vec *color);
void ScreenFx_Init(void);
void ScreenFx_InitRadialBlur(ScreenFxBlur *blur);
void ScreenFx_SetEnabled(s32 on);
void ScreenFx_SetFadeColor(Vec *color);
void ScreenFx_SetFilterTarget(Vec *color, f32 duration);
void ScreenFx_SetRadialBlur(u8 alpha, u8 r, u8 g, u8 b, u16 radius, u8 angle_step);
void ScreenFx_TargetFrame(void);
void ScreenFx_TargetOffscreen(void);
void ScreenFx_Update(f32 dt);
void TexAnim_DrawAll(void);
void TexAnim_FreeAll(void);
void TexAnim_Init(void);
void TexAnim_SetScroll(s32 id, s32 layer, f32 scroll_u, f32 scroll_v);
void TexAnim_Tick(f32 dt);
void Tex_BeginFrame(void);
void Tex_FlushAll(void);
void Vram_Clear(s32 y, s32 end);
void Vram_Init(s32 base, s32 size);
void Vram_Reset(void);
f32 *WaterWarp_GetColor(void);
void WaterWarp_ResetGrid(s32 grid_in);
void WaterWarp_Update(f32 dt);

static inline s32 ScreenFx_DrawBufAddr(void) {
    return gs_dbuff_index ? 0 : 0x1180;
}
#endif
