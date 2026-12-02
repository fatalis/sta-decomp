#include "m2c.h"
#include "game/enemy.h"
#include "game/effect.h"
#include "game/data.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "game/math.h"
#include "game/sound.h"
#include "game/player.h"

typedef union {
    u16 h;
    Rec1e f;
} FU;

void Attack_PlaySe(MdlInst *m, u8 bone, MdlMotionEvent *ev, MdlMotionParam *params, s32 starting) {
    Vec v;
    f32 *p;
    MdlFrame *base;

    p = &params[ev->param].f + ev->offset;
    base = (MdlFrame *)(sfx_all_sbss_00201F2C * (m->bone_count * 0x140 + 0x200) + (s32)m->data);
    sceVu0CopyVector(&v, &base->bones[bone + 1].m.m[3]);
    Snd_PlaySeAt(ev->id, (s32)*p, &v);
}

s8 *Attack_SpawnSfx(MdlInst *a0, MdlRes **list, s32 motion, f32 t, u8 a3, MdlMotionEvent *e,
        MdlMotionParam *params, s32 starting) {
    FU fl;
    f32 mat[4][4];
    Attack d;
    f32 pos[4];
    f32 rot[4];
    f32 scl[4];
    MdlMotionParam *base;
    f32 *s5;
    MdlFrame *s4;
    s32 id;
    s8 *obj;
    EnemyType *src;
    s32 k;

    s4 = (MdlFrame *)((s32)a0->data + sfx_all_sbss_00201F2C * (a0->bone_count * 0x140 + 0x200));
    base = &params[e->param];
    s5 = &base[e->offset].f;
    id = base[0].i;
    fl.h = base[1].i;
    if (id == 0) {
        return 0;
    }
    if (Sfx_IsLoaded(id)) {
        obj = (s8 *)Sfx_Spawn(id, fl.f.b0, fl.f.b1, fl.f.b2);
    } else {
        obj = (s8 *)Sfx_SpawnFromStam(id, (*a0->res)->file, list, fl.f.b0, fl.f.b1, fl.f.b2);
    }
    if (obj != 0) {
        pos[0] = s5[0];
        pos[1] = s5[1];
        pos[2] = s5[2];
        rot[0] = PI * s5[3] / 180.0f;
        rot[1] = PI * s5[4] / 180.0f;
        rot[2] = PI * s5[5] / 180.0f;
        scl[0] = s5[6];
        scl[1] = s5[7];
        scl[2] = s5[8];
        Mtx_Compose(mat, pos, rot, scl);
        sceVu0MulMatrix(mat, &s4->bones[a3 + 1].m, mat);
        Sfx_SetTransform(obj, mat);
        if ((k = e->id) != 0) {
            src = EnemyType_Get((u16)k);
            if (src != 0) {
                memset(&d, 0, 0x40);
                d.hit.head = src->hit.head;
                d.hit.tail = src->hit.tail;
                d.flags = src->flags;
                d.magic = 1;
                Sfx_SetAttack((void *)obj, &d);
                Sfx_AimMatrix(obj, src->unk_8, src->unk_C);
            }
        }
    }
    return obj;
}
