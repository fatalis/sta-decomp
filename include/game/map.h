/* Declarations src/game/map/ owns (or that only it uses so far). */
#ifndef GAME_MAP_H
#define GAME_MAP_H

#include "common.h"
#include "game/core.h"

#include "game/map_object_records.h"
#include "game/collision_mesh.h"

/* The placement a placed record of an area starts with (MapPart, MapSfxEntry, MapObjEntry,
   MapSpawn, MapItem): position, then rotation and scale in 1/4096 units. */
typedef struct {
    f32 pos[3];
    s16 rot[3];
    u16 scale[3];
} MapTransform;

/* The area being streamed in, as Map_StreamGetResult reports it: state is the request state
   (Res_GetState). */
typedef struct {
    sceVu0FVECTOR origin;
    s32 area_id;
    u8 state;
    MapObjArea **area;
} MapStreamResult;

/* The area stream (map_stream): Map_RequestArea sets request, the origin (the negated
   position it is given) and forced; Map_StreamUpdate moves request to id, reads the area's file
   through task (size bytes, copied so far) into area, decompresses it (lz_started) and sets
   ready. */
typedef struct {
    f32 origin[4];
    f32 unk_10[4];
    s32 request;
    s32 id;
    s32 forced;
    s16 ready;
    s16 lz_started;
    struct ResTask *task;
    MapObjArea **area;
    s32 size;
    s32 copied;
} MapStream;

extern MapStream map_stream;
extern MapObjArea **map_areas[2]; /* the two loaded areas (Map_LoadArea, Map_FindLoaded) */
extern s32 map_alloc_area_id;
extern s32 map_slot; /* the slot of map_areas the last area was loaded into */
extern Vec recenter_offset; /* the offset the world is drawn shifted by */
extern MapObjArea **player_map_area; /* the loaded area the player stands in (Player_UpdateArea) */

s16 Map_GetLightIndex(s32 id, s32 base);
void Map_RecenterWorld(void);
void Map_SetGroupOverride(s32 area_id, s32 group);
void Map_SetupAmbient(void);
void Map_StreamFlush(void);
void Map_FreeAll(void);
void Map_FreeAll(void);
void Map_StreamInit(void);
void Map_StreamStart(void);
s32 Map_StreamGetResult(MapStreamResult *out);
void Map_UpdateBones(MapObjArea *area);
void Map_UpdateFog(MapObjArea *area);
f32 Vec_DistXZ(Vec *, void *);
u8 *Map_FindMessage(s32 area_id, s32 msg_id);
void MapColl_QueryHit(MapObjArea *area, CollHit *hit, CollSegment *ray, u8 mask, s32 mode);
s32 MapColl_RayCastAll(MapObjArea *area, CollHit *out, CollSegment *ray, u8 mask, u8 first_hit);
s32 MapColl_RayCast(
        MapObjArea *area, CollHit *out, CollSegment *ray, u16 entry_idx, u8 mask, u8 first_hit);
s32 MapColl_CapsuleCast(
        MapObjArea *area, CollHit *out, Vec *endpoints, u16 entry_idx, u8 mask, u8 first_hit);
s32 MapColl_CapsuleCastAll(MapObjArea *area, CollHit *hit, Vec *endpoints, u8 mask, u8 first_hit);
s32 MapColl_SphereCast(
        MapObjArea *area, CollHit *out, Vec *sphere, u16 entry_idx, u8 mask, u8 first_hit);
s32 MapColl_SphereCastAll(MapObjArea *area, CollHit *hit, Vec *sphere, u8 mask, u8 first_hit);
MapObjEntry *MapObj_GetSection(MapObjArea *area, CollHit *hit, MapObjState **state);
MapPart *MapObj_FindCollider(MapObjArea *area, CollHit *hit);
void MapObj_SendEvent(MapObjArea *area, s32 entered);
MapObjArea **Map_AllocAreaBuf(s32 area_id);
void Map_BuildNodeMatrix(Mtx *m, MapTransform *t);
void Map_CopyOrigin(MapObjArea *area, void *out);
void Map_DecodeTransform(MapTransform *t, Vec *pos, Vec *rot, Vec *scale);
void Map_Draw(MapObjArea *area);
StamChunk *Map_FindChunk(MapObjArea *area, s32 root_in, s32 base);
MapObjArea **Map_FindLoaded(MapObjArea *area);
void Map_GetFile(s32 area_id, u8 *out_name, s32 *out_size);
void Map_InitObjects(MapObjArea *area_in);
void Map_FreeArea(MapObjArea **handle);
void Map_SetupLights(MapObjArea *area, s32 group);
void Map_SetupPointLights(MapObjArea *area, s32 group);
void Map_LoadArea(MapObjArea *area, MapAreaLink *link, s32 install);
s32 Map_LineTest(Vec *start, Vec *end, u8 flags, u8 mask, s32 first_hit, Vec *out);
void Map_LoadTextures(MapObjArea **handle);
void Map_OnAreaLoadedWrap(MapObjArea **handle);
s32 Map_RaycastCapsule(Vec *start, Vec *end, u8 mask, s32 first_hit, CollHit *out);
s32 Map_RaycastNearest(CollSegment *ray, u8 mask, s32 first_hit, CollHit *out);
s32 Map_RaycastSegment(Vec *start_in, Vec *end, u8 mask, s32 first_hit, CollHit *out_in);
void Map_RequestArea(s32 area_id, f32 *pos, s32 force);
void Map_ResetArea(MapObjArea *area);
void Map_SetOrigin(MapObjArea *area, f32 *offset);
void Map_SpawnItems(MapObjArea *area, MapObjArea **handle);
void Map_SpawnSfx(MapObjArea *area);
void Map_StreamFlush(void);
void Map_StreamStart(void);
s32 Map_StreamGetResult(MapStreamResult *out);
void Map_UpdateArea(MapObjArea *area, f32 dt);
void Map_ApplyFogScale(MapObjArea *area);
void MapObj_SpawnSfx(s16 area_id, s16 effect_id, Vec *pos, Vec *rot);
MapLightDef *Map_GetLightDef(MapObjArea *area, s32 i);

extern u32 player_area_id;

s32 MapObj_CheckActivate(MapObjArea *area, s32 entry_idx, s32 type);
s32 MapColl_RayVsObjects(MapObjArea *area, CollHit *hit, CollLine *line, s32 mask, s32 flags);
u16 Map_GetGlowIndex(s32 area_id, s32 glow_id);
void MapObj_SpawnItem(
        s32 item_id, Vec *pos, Vec *rot, Vec *unused, u16 unused2, u16 area_id, s32 ground);
#endif
