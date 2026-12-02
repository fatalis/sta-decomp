#ifndef GAME_COLLISION_MESH_H
#define GAME_COLLISION_MESH_H

#include "common.h"
#include "game/collision.h"
#include "game/map_object_records.h"

enum {
    MESH_COUNTS = 0,
    MESH_VERTICES = 1,
    MESH_BOUNDS = 2,
    MESH_STRIP_OFFSETS = 4,
    MESH_STRIP_BOUNDS = 12,
    MESH_HEADER_WORDS = 20
};

typedef struct {
    u16 vertexCount;
    u16 pad02;
    s32 vertexOffset;
    u8 pad08[0x18];
} CollMeshStrip;

/* A mesh vertex record; the byte after the position holds the surface flags. */
typedef struct {
    f32 x, y, z;
    u8 type : 4; /* surface type */
    u8 unk_0C_4 : 4;
    u8 unk_0D_0 : 3; /* Player_UpdateSlide tests 1 with type 12 or 13 */
    u8 unk_0D_3 : 5;
    u8 pad_0E[2];
    Vec normal;
    u8 pad_20[0x10];
} CollMeshVertex;

/* What a collision query hit: the contact, the mesh triangle, and the area, placed object and
   model part it belongs to (entry and state are NULL for the area's own mesh). */
typedef struct {
    sceVu0FVECTOR contact[2]; /* point and normal */
    MdlRes *model;
    u16 *group_counts; /* non-NULL once something was hit */
    CollMeshStrip *strip;
    CollMeshVertex *vertex; /* the triangle's vertex record */
    MapObjArea *object;
    MapObjEntry *entry;
    MapObjState *state;
    s32 part; /* index into object->parts, -1 none */
} CollHit;

typedef s32 CollMeshOffsets[MESH_HEADER_WORDS];

s32 Coll_CapsuleVsMesh(
        CollHit *, CollMeshOffsets, u8 *, CollisionVector, CollisionVector, Mtx *, u8, u8);
s32 Coll_SphereVsMesh(CollHit *, CollMeshOffsets, u8 *, CollisionVector, Mtx *, u8, u8);
s32 Coll_RayVsMesh(CollHit *out, s32 *mesh, s32 base, CollSegment *ray, Mtx *m, u8 mask, u8 flag);
#endif
