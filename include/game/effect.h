/* Declarations src/game/effect/ owns (or that only it uses so far). */
#ifndef GAME_EFFECT_H
#define GAME_EFFECT_H

#include "common.h"

#include "game/fx.h"

/* A 16x16 light texture and the DMA packet that uploads and binds it (LightTex_InitPacket lays
 * it out, LightTex_Build lights the texels), kept per key and frame; LightTex_Bind calls it. */
/* A GIF tag as LightTex_InitPacket writes it: the low and high words of the tag, then the
 * register list. */
typedef struct LightTexGifTag {
    u32 lo;
    u32 hi;
    u64 regs;
} LightTexGifTag;

/* An A+D register write: the value and the GS register number. */
typedef struct LightTexReg {
    u64 data;
    u32 reg;
    u32 pad;
} LightTexReg;

typedef struct LightTex {
    s32 unk_0;
    s32 id; /* 0x004 LightTex_HashKey of the light block and the colour */
    f32 params[4]; /* 0x008 the TXFN digits / 9 */
    u8 pad_18[0x8];
    u32 dma_tag[4]; /* 0x020 the bind's DMA call lands here (return tag, VIF DIRECT) */
    LightTexGifTag upload_tag;
    LightTexReg texflush; /* 0x040 */
    LightTexReg bitbltbuf;
    LightTexReg trxpos;
    LightTexReg trxreg;
    LightTexReg trxdir;
    LightTexGifTag image_tag; /* 0x090 */
    u32 texels[0x100]; /* 0x0A0 */
    LightTexGifTag bind_tag; /* 0x4A0 */
    LightTexReg bind_texflush;
    LightTexReg tex0;
    LightTexReg tex1;
} LightTex;

/* The light textures of the two frames (gs_dbuff_index picks one) and their counts. */
typedef struct LightTexCache {
    u32 count[4];
    LightTex textures[2][64];
} LightTexCache;

extern LightTexCache light_tex_cache;

void FxProc_PlaceAheadOfPlayer(FxParticle *part);
void FxProc_PlaceAtBestTarget(FxParticle *part);
void FxProc_PlaceAtEnemyOnGround(FxParticle *part);
void FxProc_AttachRotatedB(FxParticle *part);
void FxProc_AttachRotated(FxParticle *part, f32 dt);
void FxProc_ChaseEnemy(FxParticle *part, f32 dt);
void FxProc_DropToGround(FxParticle *part, f32 dt);
void FxProc_FireAtTarget(FxParticle *part, f32 dt);
void FxProc_UpdateBeam(FxParticle *part, f32 dt_in);
void FxProc_InitAreaDamage(FxParticle *part);
void FxProc_ClearState(FxParticle *part);
void FxProc_InitChase(FxParticle *part);
void FxProc_InitBeam(FxParticle *part);
void FxProc_InitLight(FxParticle *part);
void FxProc_InitSeekCone(FxParticle *part);
void FxProc_InitHomeOnPlayer(FxParticle *part);
void FxProc_HomeOnPlayer(FxParticle *part, f32 dt);
void FxProc_NopA(FxParticle *part);
void FxProc_NopB(FxParticle *part, f32 dt);
void FxProc_NopC(FxParticle *part, f32 dt);
void FxProc_Tumble(FxParticle *part, f32 dt);
void FxProc_HomeOnEnemy(FxParticle *part, f32 dt);
void FxProc_DeflectOntoGround(FxParticle *part);
void FxProc_RandomWander(FxParticle *part);
void FxProc_ReleaseChild(FxParticle *part);
void FxProc_FadeByDistance(FxParticle *part, f32 dt);
void FxProc_PlaceAroundPlayer(FxParticle *part);
void FxProc_SeekEnemyInCone(FxParticle *part, f32 dt);
void FxProc_InitAtNearestEnemy(FxParticle *part);
void FxProc_InitFadeByDistance(FxParticle *part);
void FxProc_InitOnGround(FxParticle *part);
void FxProc_SpawnOnLanding(FxParticle *part, f32 dt);
void FxProc_FollowGround(FxParticle *part, f32 dt);
void FxProc_StopLight(FxParticle *part);
void FxProc_InitHomeOnEnemy(FxParticle *part);
void FxProc_UpdateLight(FxParticle *part, f32 dt);
void LightTex_BeginFrame(void);
void LightTex_ReleaseVram(void);
void Fx_RandomInSphere(Vec *out, f32 radius, f32 exponent);
void LightTex_ResetBound(void);
s32 Fx_UpdateParticle(FxParticle *part, FxPrim *prim, f32 dt);
void LightTex_InitAll(void);
void Sfx_ClearAll(void);
s32 Sfx_InitSystem(void *mem, s32 size, s32 file_hash);
void Sfx_CompactPool(void);
void Fx_CopyLastFramePrims(void);
void Sfx_DrawAll(void);
void Sfx_Free(FxInstance *inst);
u16 Sfx_GetFreeSlots(void);
s32 Sfx_IsLoaded(s32 id);
u16 Fx_AllocParticle(u16 head, s32 sorted);
void Fx_FreeParticle(u16 head, u16 id, s32 sorted);
void Sfx_OffsetAll(f32 *offset);
void Sfx_PlanCompactPool(void);
void Sfx_SetDrawLayer(FxInstance *inst, int on);
void Sfx_SortByDepth(u16 head);
void Sfx_UpdateAll(f32 dt);
void FxProc_AreaDamageWrap(FxParticle *part, f32 dt);
void FxProc_AimAtEnemyById(FxParticle *part);
void FxProc_FollowPlayer(FxParticle *part, f32 dt);
void FxProc_RandomJitter(FxParticle *part);
void FxProc_RandomRingPos(FxParticle *part);
void FxProc_InitTumble(FxParticle *part);
void FxProc_FindGround(FxParticle *part);
void FxProc_SplashDamage(FxParticle *part, f32 dt);
void FxProc_SpawnEffectDelayed(FxParticle *part, f32 dt);
s32 LightTex_Bind(u32 params, s32 lights_in, Vec *color_in);
void Fx_EvalEmitterCurves(FxSample *out, FxEmitter *emitter, f32 time);
void Fx_EvalShapeCurves(FxShape *out, FxHeader *header, f32 t);
void Fx_EvalCurveVec(f32 t, Vec *out, FxCurveVec *curve, FxMod *mods, f32 *keys, s32 loop, f32 len);
void Fx_EvalCurve(f32 t, f32 *out, FxCurve *curve, FxMod *mods, f32 *keys, s32 loop, f32 len);
u32 LightTex_HashKey(u32 hash, u8 *block_in, s32 tail_in);
s32 Fx_SpawnBurst(FxParticle *parent, s32 n, FxInstance *inst, FxEmitter *emitter, FxSample *sample,
        FxNode *node, s32 node_idx);
s32 Fx_SpawnParticle(s32 part_id, s32 node_idx, FxParticle *parent, FxInstance *inst,
        FxEmitter *emitter, FxNode *node, FxSample *sample);
void Fx_EmitNodes(FxInstance *inst, s32 node_idx, f32 dt);
void Fx_EmitChildNodes(FxParticle *part, s32 node_idx, s32 depth, f32 dt);
s8 Sfx_BuildNodeTree(u8 *base, StamChunk *chunk, s8 node, FxNode *nodes);
void LightTex_InitPacket(LightTex *tex);
void LightTex_Build(LightTex *tex, u32 *out, Vec *dirs, Vec *colors, Vec *color);
Attack *Sfx_GetAttack(FxInstance *inst);
f32 Sfx_GetAlpha(FxInstance *inst);
f32 Sfx_GetScale(FxInstance *inst);
void Sfx_SetOwner(void *ptr, struct Actor *actor);
void Sfx_SetAlpha(FxInstance *inst, f32 alpha);
void Sfx_SetScale(FxInstance *inst, f32 scale);
s32 Sfx_Release(void *ptr);
void Sfx_RequestStop(FxInstance *inst);
void Sfx_AimMatrix(s8 *mtx, f32 max_yaw, f32 max_pitch);
struct Actor *Sfx_GetOwner(FxInstance *inst);
void Sfx_SetLine(FxInstance *inst, CollSegment *line);
void Sfx_DrawMesh(FxInstance *inst, FxNode *node, FxEmitter *emitter, FxDraw *draw);
void Sfx_DrawBillboard(FxInstance *inst, FxNode *node, FxEmitter *emitter, FxDraw *draw);
s32 Sfx_SetAttack(FxInstance *inst, Attack *attack);
void Sfx_SetEnabled(FxInstance *inst, int on);
void Sfx_ReleaseOwned(struct Actor *actor);
void Sfx_GetMatrix(void *ptr, Mtx *dst);
void Sfx_SetPosition(FxInstance *inst, Vec *pos);
void Sfx_SetMatrixOrAim(void *ptr, void *src);
void Sfx_SetTransform(FxInstance *inst, Mtx *src);
FxInstance *Sfx_Spawn(s32 id, s32 disabled, s32 on_camera, s32 flag6);
FxInstance *Sfx_SpawnFromStam(
        s32 id, MemPoolBlock *file, MdlRes ***models, s32 disabled, s32 on_camera, s32 flag6);

extern MdlPool sfx_mdl_pool;

s32 Sfx_LoadStam(MemPoolBlock *file, MdlRes ***models, u32 n);
void Sfx_FreeStam(MdlRes ***models, u32 n);
FxInstance *Sfx_Create(MemPoolBlock *file, s32 offset, MdlRes ***models, s32 disabled,
        s32 on_camera, s32 flag6, u16 id);

extern struct MemPool sfx_pool;

void Fx_GetWorldMatrix(FxParticle *part, Mtx *out);
void Fx_GetWorldVel(FxParticle *part, Vec *out);

extern u8 sfx_world_offset[16];
#endif
