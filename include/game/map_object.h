/* Declarations src/game/map_object/ owns (or that only it uses so far). */
#ifndef GAME_MAP_OBJECT_H
#define GAME_MAP_OBJECT_H

#include "common.h"

#include "game/map_object_records.h"
#include "game/collision_mesh.h"

s32 MapObj_UseItem(s16 item_id);
s32 MapObj_Interact(void);
u16 MapObj_GetLight(s32 area_id, s32 id);
s32 MapObj_GetFloorEntry(s32 *out_area_id);
MapObjEntry *MapObj_FindEntry(s32 area_id, s32 id);
MapObjNode *MapObj_FindNode(s32 area_id, s32 id);
s32 MapObj_FindEntryIndex(s32 area_id, s32 id);
void MapObj_GetSfxMatrix(s32 area_id, s32 id, Mtx *matrix);
void MapObj_Trigger(s32 area_id, s32 idx);
s32 MapObj_SetBgColor(s32 area_id, f32 red, f32 green, f32 blue, f32 alpha);
void MapObj_SetSfxVisible(s32 area_id, s32 id, s32 visible);
void MapObj_SetSfxMatrix(s32 area_id, s32 id, Mtx *matrix);
void MapObj_UpdateAll(MapObjArea *area, f32 dt);
void MapObj_Create(struct MdlPool *pool, MapObjArea *area, s32 objects);
s32 MapObj_Hit(u16 *attack, CollHit *hit);
s32 MapObj_IsActorNear(Vec *center, s32 with_y, f32 radius);
u8 MapObj_GetMaterial(MapObjArea *area, MapObjEntry *entry);
void MapObj_TriggerEx(s32 area_id, s32 index, s32 reverse);
void MapObj_ResetBones(MapObjArea *area);
MapFog *Map_GetDefaultFog(void);
void Map_SetPools(struct MemPool *pool, struct MdlPool *models);
void MapObj_UpdateIdleAnim(MapObjArea *area, f32 dt, u32 i, f32 unused);
void MapObj_SetAnimFrame(MapObjArea *area, u32 index, s32 anim, s32 flags, f32 frame, f32 speed);
void MapObj_UpdateStatus(MapObjArea *area, s32 idx, f32 dt, f32 unused);
void MapObj_UpdateNearTrigger(MapObjArea *area, s32 index, f32 dt, f32 unused);
s32 MapObj_GetBgColor(s32 area_id, f32 *out_red, f32 *out_green, f32 *out_blue, f32 *out_alpha);
s32 MapObj_GetFloorPart(int *out_area_id);
MapObjArea *MapObj_Find(s32 area_id);
MapFog *Map_FindFog(MapObjArea *area, s32 id);
f32 MapObj_GetAnimLengthById(s32 area_id, s32 id, s32 anim);
void MapObj_GetBoneMatrix(s32 area_id, s32 id, u32 mesh, Mtx *out);
void MapObj_OnMotionEvent(MdlInst *inst, s32 motion, u8 bone, MdlMotionEvent *ev, f32 t,
        MdlMotionParam *params, s32 starting);
s32 MapObj_CheckFacing(MapObjArea *area, s32 idx);
void MapObj_CheckProximity(MapObjEntry *entry, MapObjState *state, s32 area_id, s32 idx);
void MapObj_DrawAll(MapObjArea *area, s32 (*filter)(MdlInst **, MdlDrawMode), u32 mask,
        u32 drawn_groups, s16 group);
struct Obj3D *MapObj_OpenFacingChest(void);
void MapObj_GetTransform(s32 area_id, s32 id, Mtx *out);
void MapObj_SetTransform(s32 area_id, s32 id, Mtx *mtx);
void MapObj_TriggerById(s32 area_id, s32 id);
void MapObj_SetLight(s32 area_id, s32 id, s32 light);
s32 MapObj_SetPartLight(s32 area_id, s32 id, s32 light);
void MapObj_ResetById(s32 area_id, s32 id);
void MapObj_TriggerBySwing(f32 *pos, f32 *rot, f32 reach, f32 max_height);

extern s32 recenter_state;
extern struct MemPool *map_area_pool;
extern struct MdlPool *map_mdl_pool;
extern struct MapObjArea *map_obj_event_area;
#endif
