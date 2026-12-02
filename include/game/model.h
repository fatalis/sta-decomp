/* Declarations src/game/model/ owns (or that only it uses so far). */
#ifndef GAME_MODEL_H
#define GAME_MODEL_H

#include "common.h"

#include "game/mdl.h"

/* Mdl_ClipFrustum's near and far distances, and its result: the part [t0, t1] of the swept
 * sphere inside the view volume. */
typedef struct {
    f32 t0;
    f32 t1;
    f32 near;
    f32 far;
} MdlClip;

/* The side planes of the view volume Mdl_ClipFrustum clips against: normals (+-side_x, 0,
 * -side_z) and (0, +-top_y, -top_z) in view space. */
typedef struct {
    f32 side_x;
    f32 side_z;
    f32 top_y;
    f32 top_z;
} MdlClipPlanes;

/* How a model's polygons are drawn, filled per batch by Mdl_BindMaterial and passed on by value.
 * gouraud, textured, fog, blend and antialias are the GS PRIM bits IIP, TME, FGE, ABE and AA1:
 * they pick the GIF tag in mdl_giftags the way Gfx_InitGifTagTables built it. */
typedef union {
    struct {
        u8 gouraud : 1; /* the material's (MdlMaterial.gouraud) */
        u8 textured : 1;
        u8 blend : 1; /* the material's blend, or always when translucent */
        u8 pabe : 1;
        u8 fog : 1;
        u8 sprite_pass : 1; /* a second GIF tag from mdl_sprite_giftags */
        u8 antialias : 1; /* game_settings.unk_40_4, off when translucent */
        u8 translucent : 1;
        u8 no_sprite : 1;
        u8 unk_1_1 : 7;
    };
    u32 w;
} MdlDrawFlags;

void Mdl_FlushLayer(void);
void Mdl_Nop(void);
void Mdl_ReleaseTexAnims(MdlRes **handle);
void Mdl_StartMotion(MdlInst *inst, s16 motion, f32 speed, f32 blend_in, f32 blend_out);
f32 Mtx_MaxAxisScale(Mtx *m);
void Mdl_AnimateBones(MdlInst *inst, u16 motion, u8 start_in, u8 count_in, f32 t);
void Mdl_AnimateIntoFrame(MdlInst *inst, u16 motion, s32 sel, f32 t);
void Mdl_AnimateAll(MdlInst *inst, u16 motion, f32 t);
void Mdl_BlendMotion(MdlInst *inst, u16 motion, s32 start, s32 count, f32 t, f32 weight);
void Mdl_GetSectionPtrs(MdlRes *res, MdlSections *out);
void Mdl_CopyOtherFrame(MdlInst **handle);
void Mdl_SetTextures(MdlRes *res, MemPoolBlock *textures, s32 owned);
s32 Mdl_SetLayerByDepth(void *pos, MdlDrawMode mode, s32 base);
void Mdl_SetLayerSlot(MdlInst **handle, MdlDrawMode mode, s32 base, s32 slot);
s32 Mdl_SetLayerFixed(MdlDrawMode mode, s32 base);
void Mdl_DrawMeshes(MdlRes *res, MdlInst *inst, MdlFrame *frame, MdlDrawMode mode);
void Mdl_DrawMeshesB(MdlRes *res, MdlInst *inst, MdlFrame *frame, MdlDrawMode mode);
void Mdl_DrawMesh(
        MdlRes *res, MdlInst *inst, MdlFrame *frame, s32 mesh, MdlDrawMode mode, u8 translucent);
void Mdl_DrawBoneMesh(MdlRes *res, MdlInst *inst, MdlFrame *frame, s32 bone, MdlDrawMode mode);
s32 Mdl_SetLayer(MdlInst **handle, MdlDrawMode mode, s32 base);
void Mdl_DrawWithOverlay(MdlRes *res, MdlInst *inst, MdlFrame *frame, Vec *light);
MdlRes **Mdl_Load(MdlPool *mp, MemPoolBlock *file);
s32 Mdl_FindMotionTable(MdlRes *res);
void Mdl_UpdateBoneMatrices(MdlInst *inst, Mtx *root, s32 sel);
void Mdl_UpdateBoneMatricesCur(MdlInst *inst, Mtx *root);
void Mdl_RunMotionEvents(MdlInst *inst, s32 motion, f32 t0, f32 t1, MdlMotionEventFn cb);

extern s32 vu1_mesh_inside_addr;
extern s32 tex_anim_tables_ready;
extern u8 alpha_test_refs[4];
/* GIF tags by draw flags (Gfx_InitGifTagTables fills them, the emitters point packets at them). */
extern Qword mdl_giftags[0x500][2];
extern Qword mdl_sprite_giftags[0x28][2];

void Mdl_RegisterTexAnims(MdlRes **handle);

extern s32 mdl_cur_lights;
extern s32 mdl_last_key_kinds;
extern s32 mdl_layer_open;
extern s32 mdl_layer;
extern s32 mdl_layer_sorted;
extern s32 mdl_layer_slot;

/* Mdl_LoadAnimModels only matches with the pool parameter spilled to a 16-byte aligned slot, as
   this type gives it. */
typedef MdlPool MdlPoolArg[1] __attribute__((aligned(16)));

void Mdl_LoadAnimModels(MdlPoolArg pool, MemPoolBlock *file, MdlRes ****out_models,
        u32 **out_counts, s32 **out_offsets);
#endif
