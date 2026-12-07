#ifndef GAME_MAP_OBJECT_RECORDS_H
#define GAME_MAP_OBJECT_RECORDS_H

#include "common.h"
#include "game/fx.h"
#include "game/mdl.h"
#include "game/sound_types.h"

typedef struct Obj3D Obj3D;

/* One part of an area's map model (MapObjArea.parts, from the PAR chunk): its placement, the
   model mesh it draws (mesh_index) and the collision mesh it is hit through (coll_mesh), -1 for none. */
typedef struct {
    f32 pos[3];
    s16 rot[3];
    u16 scale[3];
    s16 mesh_index;
    s16 coll_mesh;
    u16 id;
    s16 area_link; /* entry of MapObjArea.sys's area table to load when stood on, or -1 */
    u8 group; /* becomes MapObjArea.group when stood on */
    s8 light_index;
    s8 light_index_override; /* Player_UpdateArea prefers it over light_index; -1 none */
    u8 pad_23;
    u8 only_in_area;
    s8 fog_id; /* its MapFog (Map_FindFog) when flags b5 is set */
    u8 pad_26[2];
    Flags8 flags;
    u8 pad_29[3];
    MdlDrawMode draw_mode;
} MapPart;

/* The runtime state of a part (MapObjArea.part_states, parallel to parts). The first one holds
   the instance of the whole area model. */
typedef struct {
    MdlInst **model;
    Flags8 flags;
    u8 pad_05[3];
} MapPartState;

/* A placed effect of an area (MapObjArea.sfx_entries, from the SFX chunk). */
typedef struct {
    f32 pos[3];
    s16 rot[3];
    u16 scale[3];
    u16 effect_id;
    u16 id; /* scripts address it by id % 100 */
    u8 grp_bit; /* the bit of MapObjArea.grp's masks that shows it; 0x20 and up: no mask */
    u8 pad_1D[0xD];
    u8 disabled : 1; /* Sfx_Spawn's disabled: shown only through MapSfxSlot.manual_visibility */
    u8 on_camera : 1;
    u8 b2 : 1;
    u8 pad_2B;
} MapSfxEntry;

/* The effect spawned for a MapSfxEntry (MapObjArea.sfx_slots, parallel to sfx_entries). */
typedef struct {
    FxInstance *effect;
    u8 loaded : 1; /* the effect was loaded already, not spawned from the area's STAM */
    u8 manual_visibility : 1;
    u8 pad_05[3];
} MapSfxSlot;

/* The enemy spawned for a MapSpawn (MapObjArea.spawn_states, parallel to spawns). */
typedef struct {
    Actor **enemy;
    s32 frame; /* Frame_IncCounter() when it was spawned */
} MapSpawnState;

/* A glow of an area (MapObjArea.ltp, from the LTP chunk); Map_OnAreaLoaded passes it to Glow_Add. */
typedef struct {
    Vec pos; /* w: Glow_Add's radius */
    Vec color; /* w: Glow_Add's height */
    u16 id; /* scripts address it by id % 100 */
    u8 kind; /* Glow_Add kind, 0 to GLOW_KIND_COUNT - 1 */
    u8 pad_23[0xD];
} MapGlow;

/* What an area's light set is built from (MapObjArea.ltd, from the LTD chunk): Map_OnAreaLoaded
   passes its vectors to Light_BuildModelLights for MapObjArea.lights. */
typedef struct {
    Vec v[8];
} MapLightDef;

/* One placed object of an area (MapObjArea.entries). */
typedef struct {
    u8 pad_00[0xC];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u16 scale_x;
    u16 scale_y;
    u16 scale_z;
    u16 node_index;
    u16 id;
    u8 pad_1C[4];
    u8 group;
    s8 light_index;
    s8 fog_id; /* its MapFog (Map_FindFog) when flags.has_fog is set */
    u8 pad_23;
    struct {
        u8 b0 : 1;
        u8 follow_head : 1; /* MapObj_Draw adds the player's head position to its translation */
        u8 mode : 2;
        u8 has_effect : 1; /* spawns MapObjNode.effect_id when the area's effects are made */
        u8 has_fog : 1; /* fog_id is its MapFog */
        u8 trigger_kind
                : 2; /* 1: the use button (MapObj_Interact); 2: proximity (MapObj_UpdateAll's case 1) */
    } flags;
    Flags8 anim_flags; /* bit 0: animate even when not visible or drawn; bits 1-7 unknown */
    s16 area_link; /* as MapPart.area_link */
    s16 item_id;
    u16 trigger_distance;
    u8 pad_2C[4];
} MapObjEntry;

/* The definition a placed object refers to (MapObjArea.nodes, by MapObjEntry.node_index). */
typedef struct {
    u16 id;
    u8 sfx_mesh;
    u8 pad_03;
    u16 type;
    u16 alternate_node_index;
    u16 effect_id;
    u8 pad_0A[2];
    u16 view_angle;
    u16 reach;
    u8 pad_10[2];
    Flags8 flags;
    Flags8 unk_13;
    u16 threshold;
    u8 resistance[6];
    MdlDrawMode draw_mode;
    Vec collision_sphere;
    u8 pad_30[0x10];
} MapObjNode;

/* The runtime state of a placed object (MapObjArea.states, parallel to MapObjArea.entries). */
typedef struct {
    Mtx transform;
    MdlInst **model;
    MdlInst **alternate_model;
    s32 create_stamp; /* Frame_IncCounter at creation; ActorBody.floor_stamp copies it */
    s32 unk_4C;
    u32 status : 2;
    u32 anim_playing : 1;
    u32 anim_loop : 1;
    u32 anim_done : 1;
    u32 anim_reverse : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 b8 : 1;
    u32 refresh_frames : 2;
    u32 light_index : 8; /* 0xFF: MapObjEntry.light_index */
    u32 visible : 1;
    u32 finished : 1;
    u32 opened : 1; /* the type-3 container's open animation played and its item was spawned */
    u32 triggered
            : 1; /* its one-shot trigger animation (motion 11) has started; type 4 clears it when the actor leaves */
    u32 idle_anim : 1;
    u32 drawn : 1;
    u32 no_interact
            : 1; /* skips the object in MapObj_Interact and MapObj_SearchFacingCorpse; the map script's SetObjectFlag sets it */
    u32 struck : 1;
    u32 searched : 1; /* the type-5 corpse's search animation played */
    u32 b28 : 1;
    u32 b29 : 1;
    u32 b30 : 1;
    u32 b31 : 1;
    FxInstance *sfx;
    f32 alpha;
    f32 timer;
    f32 max_scale;
    u8 pad_64[0xC];
    Vec collision_sphere; /* node->collision_sphere transformed to world space */
} MapObjState;

typedef struct {
    MdlRes **res;
    u32 count;
    u8 *motion_ids;
    s32 motion_offset;
} MapObjAnimationMap;

/* An enemy placed in an area (MapObjArea.spawns, from the CHR chunk). Map_UpdateEnemySpawns
   spawns it while the player is within spawn_range of it and its MapState counter is below
   max_count, and respawns it within respawn_range. */
typedef struct {
    f32 pos[3];
    u8 pad_0C[0xC];
    u16 enemy_id; /* EnemyData_Alloc's id */
    u16 id; /* scripts and the MapState counters address it by id % 100 */
    u16 unk_1C;
    u16 spawn_range[2]; /* distance in XZ, height (0: any) */
    u16 width, height;
    u16 respawn_range[2];
    u16 respawn_chance; /* percent */
    u8 max_count;
    s8 light_index;
    u8 pad_2E;
    u8 spawn_group;
    struct {
        u8 mode : 2;
        u8 b2 : 1;
        u8 uncounted : 1; /* not counted against MapSys.enemy_limit */
        u8 b4 : 1;
    } flags;
    u8 pad_31[0x23];
} MapSpawn;

/* An item placed in an area (MapObjArea.items, from the ITE chunk); ItemObj_SpawnFromSource
   makes its item object. */
typedef struct {
    f32 pos[3];
    s16 rot[3];
    u16 scale[3];
    s32 item_id;
    u16 id; /* MapObj_DropItem's id */
    u8 pad_1E[2];
    u8 new_game_plus_only : 1; /* only placed while Save_GetNewGamePlus() is set */
    u8 own_transform : 1; /* the item keeps exactly this transform (Obj3D.opts.own_transform) */
    u8 b2 : 6;
    u8 pad_21;
    u16 visibility_bit;
    u8 pad_24[4];
} MapItem;

/* The item object made for a MapItem (MapObjArea.item_states, parallel to items). */
typedef struct {
    Obj3D *object;
    s32 frame; /* Frame_IncCounter() when it was made */
} MapItemState;

/* MapFog.kind: light records feed Light_Add, fog records are Map_FindFog's. */
typedef enum MapFogKind {
    MAP_FOG_LIGHT = 0,
    MAP_FOG_FOG = 1
} MapFogKind;

/* A fog record of an area (MapObjArea.fog, from the FOG chunk). MAP_FOG_LIGHT records are lights
   (Map_LoadArea and Map_SetupLights pass them to Light_Add); MAP_FOG_FOG records are the fog
   settings objects and parts select by id (Map_FindFog): Fog_RangeToParams and Fog_SetReg take
   color and range. */
typedef struct {
    Vec pos;
    Vec color;
    Vec range; /* x, y: near and far distance; z, w: the fog amount at each */
    f32 intensity; /* a light's, as Light_CalcIntensity reads it */
    f32 exponent;
    u8 kind; /* MapFogKind */
    s8 id;
    u8 pad_3A[6];
} MapFog;

/* A point light of an area (MapObjArea.eff, from the EFF chunk): PointLight_Add's arguments in
 * its order after the reach, which is pos.w. */
typedef struct {
    Vec pos; /* w: PointLight_Add's reach */
    f32 intensity;
    f32 exponent;
    f32 facing;
    u8 alpha;
    u8 r;
    u8 g;
    u8 b;
    u16 radius;
    u8 angle_step;
    u8 pad_23[0xD];
} MapPointLight;

/* An entry of an area's link table (MapSys.links): the area that loads when a part or object
   that names it is stood on, and its position relative to this area. */
typedef struct {
    u16 id;
    s16 x, y, z;
} MapAreaLink;

/* An area's settings (MapObjArea.sys, from the SYS chunk). */
typedef struct {
    Vec start_pos; /* where Player_LoadStartPos puts the player; w: the yaw */
    u8 pad_10[0x26];
    MapAreaLink links[16]; /* by MapPart.area_link and MapObjEntry.area_link */
    u8 bg_color[4]; /* r, g, b, a: the screen clear colour the player's area fades to */
    u16 cull_far; /* Gfx_SetCullFar's distance, also the effects' range; Map_FindChunk makes 0 3000 */
    u8 flags; /* bit 0: Map_Draw draws the opaque parts */
    u8 out_of_range_horizontal;
    u16 light_pitch; /* degrees Player_UpdateArea rotates the player light direction by around X */
    u16 light_yaw; /* the same around Y */
    u8 light_level; /* percent Player_UpdateArea lerps player_light_level to */
    u8 out_of_range_vertical;
    u8 enemy_limit; /* Map_UpdateEnemySpawns spawns no counted enemy beyond it */
} MapSys;

/* An entry of an area's message table: the message's id and its offset from the table. */
typedef struct {
    s16 id;
    s16 pad_02;
    s32 offset;
} MapMsgEntry;

/* An area's message table (MapObjArea.msg, the MSG chunk's data). */
typedef struct {
    u8 pad_00[6];
    s16 count;
    u8 pad_08[8];
    MapMsgEntry entries[1];
} MapMsgTable;

/* An area's waypoint graph (MapObjArea.rout, the ROUT chunk). A point's w is its radius; a slot
   with w <= 0 is unused. next[a][b] is the waypoint to go to from a on the way to b, 0xFF none. */
typedef struct MapRoute {
    u8 pad_0[0x10];
    u8 next[256][256];
    Vec points[256];
} MapRoute;

/* A loaded map area (MapObj_Find). The chunk offsets and counts are what Map_FindChunk reads
   from the area's STAM chunks, named for the chunk tag. */
typedef struct MapObjArea {
    s32 id;
    MdlRes **res;
    s8 **work;
    struct ScriptMgr **script;
    Vec offset;
    s32 moved_frames;
    MemPoolBlock *
            file; /* the area's STAM file (Map_AllocAreaBuf); res and the script are made from it */
    s32 par_offset;
    s32 obj_offset;
    s32 chr_offset;
    s32 ite_offset;
    s32 ltd_offset;
    s32 ltp_offset;
    s32 se_offset;
    s32 unk_44;
    s32 sfx_offset;
    s32 grp_offset;
    s32 sys_offset;
    s32 fog_offset;
    s32 eff_offset;
    s32 node_offset;
    s32 rout_offset;
    s32 scr_offset;
    s32 msg_offset;
    u16 part_count;
    u16 entry_count;
    u16 spawn_count;
    u16 ite_count;
    u16 ltd_count;
    u16 ltp_count;
    u16 sfx_count;
    u16 se_count;
    u16 fog_count;
    u16 eff_count;
    u16 animation_count;
    u16 enemy_count;
    u16 unk_84;
    u16 unk_86;
    u16 parts_drawn;
    u16 objects_drawn;
    s16 group;
    s16 group_override;
    u32 spawned[2];
    u32 respawn_held[2];
    u32 respawn_enabled[2];
    u32 enemies_active;
    MapPart *floor_part;
    MapObjEntry *floor_entry;
    MdlRes **sfx_list[32]; /* its effects' models (Sfx_LoadStam) */
    MapPart *parts;
    MapObjEntry *entries;
    MapSpawn *spawns;
    MapItem *items;
    MapLightDef *ltd;
    MapGlow *ltp;
    MapSeSource *se;
    MapSfxEntry *sfx_entries;
    u32 *grp;
    MapSys *sys;
    MapAreaLink *links; /* sys->links */
    s8 *scr;
    MapMsgTable *msg;
    MapFog *fog;
    MapPointLight *eff;
    MapObjNode *nodes;
    MapRoute *rout;
    MapPartState *part_states;
    MapSpawnState *spawn_states;
    MapObjState *states;
    MapItemState *item_states;
    MdlLights *lights;
    s32 *glows; /* Glow_Add's handle per ltp record */
    MapSfxSlot *sfx_slots;
    MapObjAnimationMap *animations;
    Actor **enemies[16];
    Flags8 flags;
    u8 pad_1D9[7];
} MapObjArea;
#endif
