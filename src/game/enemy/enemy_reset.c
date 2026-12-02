#include "game/gfx.h"
#include "game/math.h"
#include "actor.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"

void Enemy_ShowPart(Actor *a, u8 i) {
    MdlInst *h;
    s32 off;
    s32 z;
    u8 *v;

    h = *a->body->inst;
    v = h->data;
    off = (a->part_defs[i]->unk_2A + 1) * 0x140;
    z = 0;
    ((Flags8 *)(v + off))[0x1F8].f.b4 = z;
    ((Flags8 *)(v + (h->bone_count * 0x140 + 0x200) + off))[0x1F8].f.b4 = z;
}

void Enemy_ScatterPart(Actor *a, u8 idx) {
    u8 *nb;
    ActorPart *e;
    u8 *na;
    s32 off;
    u8 pk;
    s32 sz;
    u8 *src;
    s32 k;
    Vec *m1;
    u8 *b;
    Vec *m2;
    MdlInst *h;
    MdlBoneFlags *f;
    u8 *p;
    Mtx m;
    Vec c;
    Vec r;
    Vec t1;
    Vec t2;
    Vec t3;

    e = &a->parts[idx];
    k = a->part_defs[idx]->unk_2A;
    h = *a->body->inst;
    sz = h->bone_count * 0x140 + 0x200;
    na = (u8 *)((s32)h->data + sfx_all_sbss_00201F2C * sz);
    nb = (u8 *)((s32)h->data + !sfx_all_sbss_00201F2C * sz);
    off = (k + 1) * 0x140;
    f = (MdlBoneFlags *)(na + off + 0x1F8);
    if (!f->detached) {
        a->pad_520[a->unk_80] = idx;
        a->unk_80++;
        b = nb + off;
        p = &((MdlBone *)(na + 0x200))[k].parent;
        pk = *p;
        f->detached = 1;
        src = nb + pk * 0x140 + 0xC0;
        ((MdlBoneFlags *)(b + 0x1F8))->detached = 1;
        sceVu0CopyMatrix(&m, src);
        sceVu0CopyVector(&e->unk_A0, &m.m[3]);
        sceVu0CopyVector(&e->unk_B0, &e->unk_A0);
        e->unk_C0.x = sqrtf(sceVu0InnerProduct(&m.m[0], &m.m[0]));
        m1 = &m.m[1];
        e->unk_C0.y = sqrtf(sceVu0InnerProduct(m1, m1));
        m2 = &m.m[2];
        e->unk_C0.z = sqrtf(sceVu0InnerProduct(m2, m2));
        sceVu0CopyVector(&e->unk_D0, &vec_zero);
        sceVu0Normalize(&e->unk_E0.m[0], &m.m[0]);
        sceVu0Normalize(&e->unk_E0.m[1], m1);
        sceVu0Normalize(&e->unk_E0.m[2], m2);
        sceVu0CopyVector(&e->unk_E0.m[3], &vec_origin);
        sceVu0CopyVector(&e->unk_120, &vec_zero);
        sceVu0CopyVector(&e->unk_130, &vec_origin);
        sceVu0CopyMatrix((Mtx *)((s32)na + off + 0x100), &m);
        sceVu0CopyMatrix((Mtx *)(b + 0x100), &m);
        sceVu0CopyVector(&c, (Vec *)(na + *p * 0x140 + 0xE0));
        sceVu0Normalize(&c, &c);
        sceVu0ScaleVector(&c, &c, 250.0f);
        c.y += -350.0f;
        sceVu0CopyVector(&e->unk_D0, &c);
        sceVu0ScaleVector(&r, &axis_x, 0.0625f * (f32)(rand() % 256 - 128));
        sceVu0ScaleVector(&t1, &axis_y, 0.0078125f * (f32)(rand() % 256 - 128));
        sceVu0AddVector(&r, &t1, &r);
        sceVu0ScaleVector(&t2, &axis_z, 0.0078125f * (f32)(rand() % 256 - 128));
        sceVu0AddVector(&r, &t2, &r);
        sceVu0Normalize(&r, &r);
        Quat_FromAxisAngle(&e->unk_130, &r, 0.09424778f);
        sceVu0ScaleVector(&e->unk_120, &axis_z, 50.0f);
        sceVu0ScaleVector(&t3, &axis_y, -30.0f);
        sceVu0AddVector(&e->unk_120, &t3, &e->unk_120);
    }
}

void Enemy_HidePart(Actor *a, u8 id) {
    MdlInst *m;
    s32 o;
    u8 *t;

    m = *a->body->inst;
    t = m->data;
    o = (a->part_defs[id]->unk_2A + 1) * 0x140;
    ((Flags8 *)(t + o))[0x1F8].f.b4 = 1;
    ((Flags8 *)(t + (m->bone_count * 0x140 + 0x200) + o))[0x1F8].f.b4 = 1;
}
