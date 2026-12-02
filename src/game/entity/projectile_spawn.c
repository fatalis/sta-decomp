#include "sdk/string.h"
#include "game/map_object.h"
#include "game/entity.h"
#include "game/enemy.h"
#include "game/effect.h"

void Combat_ProcessHitWrap(s32, void *, Actor *, s32);

void Proj_SpawnFromSource(FxInstance *fx, CollHit *hit, u32 id) {
    EnemyType *type;
    void *attack;
    Attack attack_buf;

    if (fx->has_attack) {
        attack = &fx->attack;
    } else {
        type = EnemyType_Get((u16)id);
        memset(&attack_buf, 0, 0x40);
        if (type) {
            attack_buf.hit.head = type->hit.head;
            attack_buf.hit.tail = type->hit.tail;
            attack_buf.flags = type->flags;
        }
        attack = &attack_buf;
    }
    MapObj_Hit((void *)(attack), hit);
}

void Proj_SpawnAttack(FxInstance *fx, Actor *target, s32 part, u32 id) {
    EnemyType *type;
    void *attack;
    Attack attack_buf;

    if (fx->has_attack) {
        attack = &fx->attack;
    } else {
        type = EnemyType_Get((u16)id);
        memset(&attack_buf, 0, 0x40);
        if (type) {
            attack_buf.hit.head = type->hit.head;
            attack_buf.hit.tail = type->hit.tail;
            attack_buf.flags = type->flags;
        }
        attack = &attack_buf;
    }
    Combat_ProcessHitWrap(Sfx_GetOwner(fx), attack, target, part);
}
