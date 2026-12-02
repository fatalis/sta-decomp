#include "sdk/string.h"
#include "game/map_object.h"
#include "game/entity.h"
#include "game/enemy.h"
#include "game/effect.h"

void Combat_ProcessHitWrap(s32, void *, Actor *, s32);

void Proj_SpawnFromSource(FxInstance *o, CollHit *hit, u32 id) {
    EnemyType *s;
    void *p;
    Attack buf;

    if (o->b17) {
        p = &o->attack;
    } else {
        s = EnemyType_Get((u16)id);
        memset(&buf, 0, 0x40);
        if (s) {
            buf.hit.head = s->hit.head;
            buf.hit.tail = s->hit.tail;
            buf.flags = s->flags;
        }
        p = &buf;
    }
    MapObj_Hit((void *)(p), hit);
}

void Proj_SpawnAttack(FxInstance *o, Actor *target, s32 part, u32 id) {
    EnemyType *s;
    void *p;
    Attack buf;

    if (o->b17) {
        p = &o->attack;
    } else {
        s = EnemyType_Get((u16)id);
        memset(&buf, 0, 0x40);
        if (s) {
            buf.hit.head = s->hit.head;
            buf.hit.tail = s->hit.tail;
            buf.flags = s->flags;
        }
        p = &buf;
    }
    Combat_ProcessHitWrap(Sfx_GetOwner(o), p, target, part);
}
