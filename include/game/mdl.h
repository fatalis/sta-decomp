/* Models. Mdl_LoadChunk makes a MdlRes from a STAM chunk,
 * Mdl_CreateInstance an instance of it; both are used through handles. */
#ifndef GAME_MDL_H
#define GAME_MDL_H

#include "common.h"
#include "game/core.h"
#include "sdk/libvu0.h"

/* One mesh of a model: offsets into the model's file. */
typedef struct {
    s32 geom;
    s32 verts;
    s32 world_mtx; /* 0 is none */
    s32 local_mtx;
} MdlMesh;

/* Motion list entries and their tracks (after the meshes). */
typedef struct {
    s32 data;
    u16 first_track;
    u16 track_count;
} MdlMotion;

/* A mesh's geometry header (at MdlMesh.geom). Its bounds follow if has_bounds is set, then its
 * batch_count batches (MdlBatch, or MdlBoundedBatch if batch_bounds is set). */
typedef struct {
    u16 batch_count; /* 0x00 */
    u8 parent; /* 0x02 the parent mesh, 0xFF for none */
    u8 unk_3;
    u8 unk_4;
    u8 bone; /* 0x05 the bone whose matrix and morph weights the mesh is drawn with */
    u8 bones[4]; /* 0x06 the bones a skinned mesh blends, bone_count of them */
    u16 material; /* 0x0A 0xFFFF for none */
    u8 unk_C;
    u8 unk_D;
    u8 morph_count : 3; /* 0x0E the morph weights sent with the mesh */
    u8 unk_E_3 : 3;
    u8 bone_count : 2;
    u8 has_bounds : 1; /* 0x0F */
    u8 batch_bounds : 1;
    u8 unk_F_2 : 6;
    Vec bounds; /* 0x10 centre and radius, if has_bounds */
} MdlMeshHeader;

/* One draw batch of a mesh: a material and a run of vertex data. */
typedef struct {
    u16 material; /* 0x00 0xFFFF for none */
    u16 nloop;
    u16 vertex_offset; /* 0x04 in quadwords from the mesh's vertex data */
    u16 unk_6;
    u16 vertex_qwc; /* 0x08 quadword count of its vertex data */
    u16 unk_A;
    u16 unk_C;
    u16 unk_E;
} MdlBatch;

/* A batch with its bounding sphere (MdlMeshHeader.batch_bounds). */
typedef struct {
    MdlBatch batch;
    Vec bounds; /* 0x10 centre and radius */
} MdlBoundedBatch;

/* A model's material (0x40; MdlRes.materials, material_count of them). Mdl_BindMaterial sends its
 * first quadwords to VU1 as they are, then sets the GS state and texture from the rest. */
typedef struct MdlMaterial {
    s16 unk_0[12]; /* 1.0 is 0x1000 */
    s16 sprite_x; /* 0x18 where the sprite effect is drawn, 1/4096 units */
    s16 sprite_y;
    s16 sprite_z;
    s16 unk_1E;
    f32 unk_20;
    union { /* 0x24 */
        u32 flags;
        struct {
            u32 unk_24_0 : 1;
            u32 gouraud : 1;
            u32 blend : 1; /* sets the GS ALPHA register from the alpha fields */
            u32 pabe : 1; /* the GS PABE register */
            u32 alpha_a : 2;
            u32 alpha_b : 2;
            u32 alpha_c : 2;
            u32 alpha_d : 2;
            u32 alpha_fix : 8;
            u32 unk_24_20 : 12;
        };
    };
    u64 texture_hash; /* 0x28 -1 for none */
    u64 sprite_name; /* 0x30 "TXFN" and four digits, the sprite effect drawn with it; -1 for none */
    struct Texture *texture; /* 0x38 found on first use */
    struct Texture *unk_3C;
} MdlMaterial;

typedef struct MdlRes {
    Vec center; /* 0x00 Mdl_SetLayer depth-sorts the model at this point */
    MemPoolBlock *file; /* 0x10 the STAM file the model was made from */
    u16 mesh_count; /* 0x14 */
    u16 motion_count; /* 0x16 */
    u16 track_count; /* 0x18 TRK_ */
    u16 material_count; /* 0x1A */
    u16 hitg_count; /* 0x1C HITG */
    u16 kagg_count; /* 0x1E KAGG */
    u16 tex_anim_count; /* 0x20 MXTa */
    s16 ref_count; /* 0x22 instances */
    s32 materials; /* 0x24 offset */
    s32 key_values;
    MemPoolBlock *textures; /* 0x2C the archive Mdl_BindMaterial looks textures up in, if any */
    u8 pad_30[0xC];
    union { /* 0x3C */
        u32 flags;
        struct {
            u8 kind : 3;
            u8 owns_textures : 1;
            u8 has_tex_dict : 1;
            u8 shared_file : 1;
            u8 allow_noclip : 1;
            u8 b7 : 1;
        };
    };
    MdlMesh meshes[1]; /* 0x40 */
} MdlRes;

/* A model pool (Mdl_InitPool): the memory pool its models and instances are allocated from,
 * and the lists (rings of pool blocks) of the MdlRes and MdlInst handles made in it. */
typedef struct MdlPool {
    MemPool *pool;
    MemPoolBlock models; /* 0x04 */
    MemPoolBlock instances; /* 0x34 */
    u8 pad_64[0xC];
} MdlPool;

/* A model's hit group (HITG and HBBX chunks, 0x50): offsets into the model's file that
 * Mdl_Relocate fills from the chunks. */
typedef struct {
    s32 hitg_offset; /* 0x00 */
    s32 unk_4;
    s32 hbbx_offset; /* 0x08 */
    s32 unk_C;
    s32 hitg_offsets[8]; /* 0x10 */
    s32 hbbx_offsets[8]; /* 0x30 */
} MdlHitGroup;

/* A model's texture animation (MXTa chunk; MdlSections.tex_anims, tex_anim_count of them):
 * Mdl_RegisterTexAnims registers it as animation id. */
typedef struct {
    s32 frames; /* 0x00 offset of its TexAnimFrame records in the model's file */
    u16 id; /* 0x04 */
    u16 frame_count; /* 0x06 */
} MdlTexAnim;

/* The record tables after a MdlRes's meshes (Mdl_GetSectionPtrs), in Mdl_Relocate's order. */
typedef struct {
    MdlMesh *meshes; /* mesh_count */
    MdlMotion *motions; /* motion_count */
    s32 *tracks; /* track_count */
    MdlHitGroup *hitgs; /* hitg_count */
    s32 *kaggs; /* kagg_count */
    MdlTexAnim *tex_anims; /* tex_anim_count */
} MdlSections;

/* The third byte of a draw mode: mostly how the model blends. */
typedef struct {
    u8 unk_0_0 : 1;
    u8 alpha_ref : 2; /* index of Mdl_SetTestMode's alpha test reference */
    u8 skip_mesh_0 : 1; /* mesh 0 is neither drawn nor collided with */
    u8 translucent : 1; /* Mdl_DrawMeshesB: no alpha reference, no depth write */
    u8 no_sprite : 1;
    u8 unk_0_6 : 2;
} MdlBlend;

/* How a model is drawn (Obj3D.draw_mode, from ItemDefinition.draw_mode, MapPart.draw_mode,
 * MapObjNode.draw_mode, ActorDef.draw_mode, ActorPartDef.draw_mode), passed by value to the mesh
 * drawers and the layer filters. The 4-bit field at bit 7 and the two bits after it are read as
 * halfword bitfields. */
typedef union MdlDrawMode {
    u32 w;
    struct {
        u8 layer : 2; /* added to the caller's layer base (Mdl_SetLayer) */
        u8 unk_0_2 : 1;
        u8 unk_0_3 : 1;
        u8 depth_sort : 1; /* layer from the depth of the model's centre (Mdl_SetLayerByDepth) */
        u8 no_depth_test : 1; /* Mdl_SetTestMode: ZTST always */
        u8 no_depth_write : 1; /* Mdl_SetTestMode: alpha test fails to the frame buffer only */
        u8 : 1;
        u8 : 5;
        u8 unk_1_5 : 1;
        u8 unk_1_6 : 1;
        u8 unk_1_7 : 1; /* Mdl_DrawMeshes, else Mdl_DrawMeshesB */
        MdlBlend blend;
        u8 unk_3;
    };
    struct {
        u16 : 7;
        u16 unk_0_7 : 4;
        u16 unk_1_3 : 1;
        u16 unk_1_4 : 1;
        u16 : 3;
        u16 : 16;
    };
} MdlDrawMode;

/* A bone's flag word. Mdl_UpdateBoneMatrices recomputes unk_0_2 and tree_hidden from the bit
 * before each and the parent's copy; the drawers skip a hidden or tree_hidden bone's mesh. */
typedef union {
    u64 w;
    struct {
        u8 unk_0_0 : 1;
        u8 unk_0_1 : 1;
        u8 unk_0_2 : 1; /* unk_0_1, or the parent's unk_0_2 */
        u8 hidden : 1;
        u8 hide_tree : 1; /* hides the bone and all its children */
        u8 tree_hidden : 1; /* hide_tree, or the parent's tree_hidden */
        u8 detached : 1; /* parented to detached_parent, not to the parent bone */
        u8 unk_0_7 : 1;
    };
} MdlBoneFlags;

typedef struct {
    Mtx m; /* 0x000 */
    Mtx detached_parent; /* 0x040 */
    Mtx base; /* 0x080 */
    Mtx blend_pose; /* 0x0C0 Mdl_Animate blends from this pose while the instance's frame < 0 */
    Vec unk_100;
    f32 morph_weights[8]; /* 0x110 the base shape's weight, then one per morph target */
    u8 index; /* 0x130 its own number, 0xFF for the root */
    u8 parent; /* 0x131 0 is the root */
    u8 coll_mesh; /* 0x132 the mesh the collision tests use, 0xFF for none */
    u8 unk_133;
    f32 scale; /* 0x134 */
    MdlBoneFlags flags; /* 0x138 */
} MdlBone;

/* The light set Mdl_UploadLights sends with a model: an ambient colour, four directional lights
 * and their colours. Each frame carries a copy (the area's, or default_lights). */
typedef struct MdlLights {
    sceVu0FVECTOR amb; /* 0x00 */
    f32 dir[4][4]; /* 0x10 */
    f32 col[4][4]; /* 0x50 */
    f32 unk_90[4];
} MdlLights;

extern MdlLights default_lights;
/* Mdl_BindMaterial draws with it instead of a model's material while
 * game_settings.use_override_material is set; Mdl_InitMaterial fills it with the defaults. */
extern MdlMaterial mdl_override_material;
extern Mtx mdl_mtx_identity;

/* One of an instance's two frames: its lights and its bones, bone 0 the root, bone i + 1 the
 * instance's mesh first_mesh + i. Mdl_GetFrameData returns the current one. */
typedef struct {
    s32 kind; /* 0x00 MdlRes.kind, copied by Mdl_CreateInstance */
    s32 glow_count;
    u8 pad_8[8];
    MdlLights lights; /* 0x10 */
    s32 dma_offset;
    u8 pad_B4[0xC];
    MdlBone bones[1]; /* 0xC0 bone_count + 1 */
} MdlFrame;

/* An instance of a model: its motion state and two frames (MdlFrame) of bone_count + 1 bones,
 * one built while the other is drawn. */
typedef struct {
    MdlRes **res; /* 0x00 */
    u16 first_mesh; /* 0x04 */
    u16 bone_count; /* 0x06 */
    union {
        struct {
            u16 motion; /* 0x08 */
            u16 unk_A;
        };
        u32 motion_w;
    };
    f32 frame; /* 0x0C */
    f32 prev_frame; /* 0x10 */
    f32 speed;
    f32 blend_in;
    f32 blend_out;
    f32 blend_frames; /* 0x20 Mdl_Animate blends in from the old pose while frame < 0 */
    union { /* 0x24 */
        u32 flags;
        struct {
            u8 b0 : 1;
            u8 visible : 1;
            u8 b2 : 1;
            u8 batch_materials : 1;
            u8 textured : 1;
            u8 skinned : 1;
            u8 hide_frames : 2;
            u8 no_cull : 1;
            u8 blend_normalize : 1; /* Mdl_Animate: Mtx_LerpNormalizeB, else Mtx_LerpScaledB */
            u8 blend_curve : 3; /* Mdl_Animate: the easing of the blend */
            u8 c5 : 3;
        };
    };
    u8 pad_28[8];
    Vec root_offset;
    u8 data[1]; /* 0x40 two MdlFrame */
} MdlInst;

/* One event of a motion: fires while the frame (in 1/2400 s) passes [start, end). Its values
 * are words of the motion's parameter table, which follows the events. */
typedef struct {
    s32 start;
    s32 end;
    u16 kind; /* Combat_DispatchAttack: 0 sound, 1 effect, 2 attack, 3 flags */
    u16 id; /* sound, effect or enemy type */
    u8 offset; /* of the transform within the event's values */
    u8 pad_D;
    u16 param; /* index of the event's values in the parameter table */
} MdlMotionEvent;

typedef union {
    s32 i;
    f32 f;
} MdlMotionParam;

/* Called by Mdl_RunMotionEvents for each event the frame is inside; starting is set on the
 * frame its start was crossed. */
typedef void (*MdlMotionEventFn)(MdlInst *inst, s32 motion, u8 bone, MdlMotionEvent *ev, f32 t,
        MdlMotionParam *params, u8 starting);

s32 Mdl_InitPool(MdlPool *mp, MemPool *pool);
MdlRes **Mdl_LoadChunk(MdlPool *mp, MemPoolBlock *file, StamChunk *chunk);
void Mdl_Free(MdlPool *mp, MdlRes **handle);
MdlInst **Mdl_CreateInstance(MdlPool *mp, MdlRes **res_handle, s32 first_mesh, s32 count);
void Mdl_DestroyInstance(MdlPool *mp, MdlInst **inst);
f32 Mdl_GetMotionLength(MdlRes *res, u16 motion);
MdlFrame *Mdl_GetFrameData(MdlInst **handle);
void Mdl_UploadLights(MdlFrame *frame, MdlLights *lights, Vec *center, Mtx *mtx, s32 point_lights,
        s32 glow_lights, s32 flags);
void Mdl_UploadLightsCopy(MdlFrame *frame, MdlLights *lights, Vec *center, Mtx *mtx,
        s32 point_lights, s32 glow_lights);
#endif
