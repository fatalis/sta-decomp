#include "game/enemy.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "sdk/string.h"
#include "game/sound.h"
#include "game/player.h"

typedef union {
    u16 h;
    struct {
        u8 b0 : 1;
        u8 b1 : 1;
        u8 b2 : 1;
    } f;
} SpawnFlags;

void Attack_PlaySe(
        MdlInst *inst, u8 bone, MdlMotionEvent *ev, MdlMotionParam *params, s32 starting) {
    Vec pos;
    f32 *volume;
    MdlFrame *frame;

    volume = &params[ev->param].f + ev->offset;
    frame = MDL_FRAME(inst, gs_dbuff_index);
    sceVu0CopyVector(&pos, &frame->bones[bone + 1].m.m[3]);
    Snd_PlaySeAt(ev->id, (s32)*volume, &pos);
}

s8 *Attack_SpawnSfx(MdlInst *inst, MdlRes **list, s32 motion, f32 t, u8 bone, MdlMotionEvent *ev,
        MdlMotionParam *params, s32 starting) {
    SpawnFlags spawn_flags;
    f32 mtx[4][4];
    Attack attack;
    f32 pos[4];
    f32 rot[4];
    f32 scl[4];
    MdlMotionParam *param;
    f32 *xform;
    MdlFrame *frame;
    s32 id;
    s8 *obj;
    EnemyType *type;
    s32 type_id;

    frame = MDL_FRAME(inst, gs_dbuff_index);
    param = &params[ev->param];
    xform = &param[ev->offset].f;
    id = param[0].i;
    spawn_flags.h = param[1].i;
    if (id == 0) {
        return 0;
    }

    if (Sfx_IsLoaded(id)) {
        obj = (s8 *)Sfx_Spawn(id, spawn_flags.f.b0, spawn_flags.f.b1, spawn_flags.f.b2);
    } else {
        obj = (s8 *)Sfx_SpawnFromStam(id, (*inst->res)->file, (MdlRes ***)list, spawn_flags.f.b0,
                spawn_flags.f.b1, spawn_flags.f.b2);
    }

    if (obj != 0) {
        pos[0] = xform[0];
        pos[1] = xform[1];
        pos[2] = xform[2];
        rot[0] = PI * xform[3] / 180.0f;
        rot[1] = PI * xform[4] / 180.0f;
        rot[2] = PI * xform[5] / 180.0f;
        scl[0] = xform[6];
        scl[1] = xform[7];
        scl[2] = xform[8];
        Mtx_Compose((Mtx *)mtx, (Vec *)pos, (Vec *)rot, (Vec *)scl);
        sceVu0MulMatrix(mtx, &frame->bones[bone + 1].m, mtx);
        Sfx_SetTransform((FxInstance *)obj, (Mtx *)mtx);
        if ((type_id = ev->id) != 0) {
            type = EnemyType_Get((u16)type_id);
            if (type != 0) {
                memset(&attack, 0, sizeof(attack));
                attack.hit.head = type->hit.head;
                attack.hit.tail = type->hit.tail;
                attack.flags = type->flags;
                attack.magic = 1;
                Sfx_SetAttack((void *)obj, &attack);
                Sfx_AimMatrix(obj, type->unk_8, type->unk_C);
            }
        }
    }

    return obj;
}

/* The entry is fetched through this accessor at each use (test and address);
 * the CSE'd repeated use is what gives the retail register allocation. */
static inline FxEmitter *Attack_ParticleEmitterInline(FxParticle *o) {
    return *(FxEmitter **)((s32)o->inst + 0x210 + (o->node << 2));
}

void Attack_TriggerSfxEvent(FxParticle *o, s32 id) {
    Mtx mtx;
    FxEvent *ev;
    s32 i;

    if (Attack_ParticleEmitterInline(o)->b2) {
        ev = (FxEvent *)((Attack_ParticleEmitterInline(o)->b1 ? 4 : 0) * 16 +
                         (Attack_ParticleEmitterInline(o)->x6 * 12 +
                                 (Attack_ParticleEmitterInline(o)->x5 * 4 +
                                         (s32)((u8 *)(Attack_ParticleEmitterInline(o)->mod_count *
                                                       20) +
                                                 (s32)Attack_ParticleEmitterInline(o)))) +
                         0x108);
        Fx_GetWorldMatrix(o, &mtx);
        for (i = 0; i < 4; i++, ev++) {
            if (ev->id == id) {
                Attack_HandleSfxEvent(o, id, ev, &mtx, 0, 0, 0);
            }
        }
    }
}
