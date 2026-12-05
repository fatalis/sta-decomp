#ifndef GAME_TEXTURE_H
#define GAME_TEXTURE_H

#include "common.h"

typedef struct {
    u64 TBP0 : 14, TBW : 6, PSM : 6, TW : 4, TH : 4, TCC : 1, TFX : 2;
    u64 CBP : 14, CPSM : 4, CSM : 1, CSA : 5, CLD : 3;
} GsTexture0;

typedef struct {
    u64 LCM : 1, pad01 : 1, MXL : 3, MMAG : 1, MMIN : 3, MTBA : 1, pad10 : 9;
    u64 L : 2, pad21 : 11, K : 12, pad44 : 20;
} GsTexture1;

/* Texture.kind: where the image lives. */
typedef enum TextureKind {
    TEX_KIND_NONE = 0, /* a free slot */
    TEX_KIND_FILE = 1, /* an image in a loaded file (Tex_Lookup) */
    TEX_KIND_RESIDENT = 3 /* uploaded to VRAM (Tex_Resident) */
} TextureKind;

/* A texture: its GS registers, where its image comes from, the ring it is on and its VRAM. */
typedef struct Texture {
    union {
        GsTexture0 tex0;
        u64 tex0_word; /* as written to the GS */
    };
    union {
        GsTexture1 tex1;
        u64 tex1_word;
    };
    union {
        struct MemPoolBlock *file; /* TEX_KIND_FILE: the file holding the image (Tex_Lookup) */
        u32 vram_base; /* TEX_KIND_RESIDENT: Tex_Resident */
    };
    u16 size;
    u8 pad_16[6];
    s16 next; /* the ring it is on (free, in use) */
    s16 prev;
    u16 index; /* its entry in the file's TTIX table */
    s16 block; /* its VRAM block, -1 none */
    s32 offset; /* the TTIX table's offset in the file */
    u8 kind : 3; /* TextureKind */
    u8 flags : 5;
    u8 pad_29;
    u16 image_size; /* in quadwords, mipmaps included (Tex_CalcVramSize) */
    u16 level0_size; /* the first mip level alone */
    u16 palette_size;
} Texture;

/* GS BITBLTBUF: where an image goes in VRAM. */
typedef union {
    struct {
        u64 SBP : 14, pad14 : 2, SBW : 6, pad22 : 2, SPSM : 6, pad30 : 2;
        u64 DBP : 14, pad46 : 2, DBW : 6, pad54 : 2, DPSM : 6, pad62 : 2;
    };
    u64 word; /* as written to the GS */
} GsBitbltbuf;

/* One texture of a TTIX table: its image and palette in the file, their transfers, the GS
 * registers and the Texture made from it while it is in use. */
typedef struct {
    u64 hash; /* Tex_Find's name hash */
    s32 level_off[7]; /* each mip level's image, from the table; 0 ends the list */
    s32 palette_off; /* 0 when there is no palette */
    GsBitbltbuf image_bitbltbuf;
    GsBitbltbuf palette_bitbltbuf;
    u32 tex; /* low address of the Texture in use */
    s32 refs;
    GsTexture0 tex0;
    GsTexture1 tex1;
} TtixEntry;

/* A TTIX chunk: a texture table in a model or effect file (Texture.offset). */
typedef struct {
    s32 unk_00;
    s32 unk_04;
    u32 count;
    u8 pad_0C[4];
    TtixEntry entries[1];
} TtixTable;

/* A file whose TTIX table Tex_FindByHash searches (Tex_RegisterTtix). */
typedef struct {
    struct MemPoolBlock *file;
    s32 offset; /* of its TTIX table */
} TtixFile;

/* A run of VRAM: on the address-ordered chain and on the free or the in-use ring. */
typedef struct {
    s16 next; /* the chain */
    s16 prev;
    s16 ring_next; /* the free or in-use ring */
    s16 ring_prev;
    u16 off; /* in 256-byte blocks */
    u16 size;
    Texture *owner; /* NULL when free */
} VramBlock;

/* The texture and VRAM manager: each ring is a head index and a count. */
typedef struct {
    s32 vram_base; /* Vram_Init */
    s32 vram_size;
    s16 free_head; /* unused textures */
    s16 free_count;
    s16 used_head; /* textures in use */
    s16 used_count;
    s16 spare_head; /* unused VRAM blocks */
    s16 spare_count;
    s16 chain_head; /* the VRAM blocks in address order */
    s16 chain_count;
    s16 hole_head; /* free VRAM blocks */
    s16 hole_count;
    s16 busy_head; /* VRAM blocks holding a texture, the last one used first */
    s16 busy_count;
    s32 uploads;
    s32 uploads_total;
    s32 binds;
    s32 binds_total;
    s32 unk_30;
    s32 last_bind;
} TexManager;

/* One frame of a texture animation as the model file stores it (TexAnim_Register copies them):
 * the texture, its scroll step and wave, the sprite's rectangle and its GS blend. */
typedef struct {
    u64 hash; /* Tex_Find's name hash */
    s16 step_u; /* the scroll per tick, times the layer's scroll_u */
    s16 step_v;
    s16 wave_u; /* the wave's amplitude */
    s16 wave_v;
    s16 wave_speed;
    u8 pad_12[2];
    s32 color; /* the sprite colour (Draw_Sprite) */
    f32 size_u; /* fractions of the texture */
    f32 size_v;
    f32 u;
    f32 v;
    struct {
        u8 a : 2;
        u8 b : 2;
        u8 c : 2;
        u8 d : 2;
    } alpha; /* the GS ALPHA register */
    u8 alpha_fix;
    u8 pabe : 1; /* the GS PABE register */
    u8 pad_2B[5];
} TexAnimFrame;

/* A frame's running state, in GS fixed point (1/16 texel). */
typedef struct {
    f32 u; /* wraps at the texture's size */
    f32 v;
    f32 scroll_u; /* TexAnim_SetScroll */
    f32 scroll_v;
    f32 phase_u; /* the wave */
    f32 phase_v;
    f32 size_u;
    f32 size_v;
    Texture *texture;
    u16 width;
    u16 height;
    u16 wave; /* the frame has a wave */
    u8 pad_2A[2];
} TexAnimLayer;

/* A texture animation: up to eight frames drawn into one resident texture. */
typedef struct {
    s32 id; /* -1 free */
    u32 count; /* frames */
    u32 ref;
    s32 size; /* the texture's size in 256-byte blocks */
    u16 width;
    u16 height;
    u8 pad_14[4];
    GsTexture0 tex0;
    GsTexture1 tex1;
    Texture *texture; /* the texture drawn into */
    struct MemPoolBlock *file; /* the model file holding the frames' textures */
    TexAnimFrame frames[8];
    TexAnimLayer layers[8];
} TexAnim;

typedef struct {
    s32 count;
    s32 pad_04;
    TexAnim anims[4];
} TexAnimState;

extern Texture tex_slots[256];
extern VramBlock vram_blocks[256];
extern TexManager tex_mgr;
extern TtixFile tex_archives[8];

Texture *Tex_Find(u64 hash, struct MemPoolBlock *file);
Texture *Tex_FindByHash(u64 hash);
u64 Tex_HashName(const char *s);
void Tex_Bind(Texture *tex);
void Tex_UploadQueuedWrap(void);
void Tex_BindFlush(Texture *tex);
s16 Tex_Release(Texture *tex);
Texture *TexAnim_GetFrame(s32 id);
void TexAnim_Release(s32 id, struct MemPoolBlock *file);
void TexAnim_Register(s32 id, u32 n, TexAnimFrame *src, struct MemPoolBlock *file);
Texture *Tex_Resident(u16 size, const GsTexture0 *tex0, const GsTexture1 *tex1);
void Tex_RegisterTtix(struct MemPoolBlock *file);
void Tex_ReleaseList(struct MemPoolBlock *file);
void Tex_SetTex0(Texture *tex, TtixTable *tbl, TtixEntry *ent);
u16 Vram_AllocForTex(Texture *tex, u16 qwc);
#endif
