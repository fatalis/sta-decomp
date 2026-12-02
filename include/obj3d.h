/* 0xD0-byte item objects (models of items in the world), kept in three pools:
 * item_objs_map (2x64, pool 0), item_objs_dropped (2x16, pool 1) and
 * item_object_spawn_bss_004AC630 (4, pool 2). */
#ifndef OBJ3D_H
#define OBJ3D_H

#include "common.h"
#include "game/fx.h"
#include "game/mdl.h"
#include "game/model.h"

typedef struct Obj3D {
    Mtx m; /* world matrix; m.m[3] is the position */
    Vec pos; /* Mtx_Compose's translate, rotate and scale */
    Vec rot;
    Vec scale;
    Vec offset; /* added to the position (ItemObj_OffsetAll, ItemMdl_SetTransform) */
    MdlDrawMode draw_mode;
    MdlInst **mdl;
    s8 *caps;
    struct MapObjArea **area;
    s32 tex_anim;
    u8 pad_94[8];
    s16 item_id; /* -1 = slot free */
    s16 pool; /* set by ItemObj_ClearTables */
    f32 fall_speed;
    u8 pick_delay;
    s8 unk_A5;
    s8 light_index;
    s8 fog_id; /* -1 after init */
    union {
        struct {
            Flags8 unk_A8;
            Flags8 unk_A9; /* b1 = no parent transform, b2 = hidden */
        };
        u16 flags;
    };
    u16 map_item_id;
    s16 slot;
    s16 visibility_bit; /* -1 after init */
    f32 ground_y;
    f32 alpha;
    FxInstance *sfx;
    FxInstance *sfx_weapon;
    FxInstance *sfx_armour[2][2];
} Obj3D;

extern Obj3D item_object_spawn_bss_004AC630[4];
extern Obj3D item_objs_dropped[2][16];
extern Obj3D item_objs_map[2][64];
#endif
