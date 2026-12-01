#include "m2c.h"
#include "game/data.h"
#include "actor.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "game/math.h"
#include "game/enemy.h"
#include "game/effect.h"

/* a view of Actor, not merged */
typedef struct {
    s32 x0;
    MdlRes **x4;
    u8 pad8[0x4A8];
    ActorDef *x4B0;
    u8 pad4B4[0x60];
    s8 *x514;
    s8 *x518;
    ActorPart *x51C;
} A;

typedef struct {
    u8 pad[0x204];
    s16 n;
    s16 a[0x81];
    u8 pad2[2];
} T;

typedef struct {
    u16 a, b, c, n;
    u8 pad[0x38];
    s8 data[1];
} Hd;

typedef struct {
    u8 pad[0xC];
    u8 a : 6;
    u8 en : 1;
    u8 b : 1;
} Fl;

extern Mtx matrix_from_data_001F2170;
extern T enemy_list_bss_004A4570;

void *Mdl_GetFrameData(void *);
void Arc_LoadFile(s32, s8 *, s8 ***, u32 *);

#define WRAPV(x, y)                                            \
    ((((PI + (x)) - TWO_PI * (s32)(INV_TWO_PI * (PI + (x)))) + \
             ((PI + (y)) < 0.0f ? TWO_PI : 0.0f)) -            \
            PI)

void Enemy_UpdateModelMatrix(Actor *a_in) {
    A *a = (A *)a_in;
    ActorCtl *p;
    f32 *r;

    if (a == NULL || a->x518 == NULL) {
        return;
    }
    p = (ActorCtl *)(a->x518 + 0x180);
    p->model = a->x4;
    p->base = (ActorBody *)a->x518;
    p->parts = a->x51C;
    p->body = p->base;
    p->def = a->x4B0;
    p->motions = a->x514;
    p->inst_handle = p->base->inst;
    if (p->inst_handle != NULL) {
        p->inst = *p->inst_handle;
    }
    p->frame = (s8 *)Mdl_GetFrameData((void *)(p->inst_handle));
    r = &p->base->rot.x;
    *r = WRAPV(p->base->rot.x, *r);
    r = &p->base->rot.y;
    *r = WRAPV(p->base->rot.y, *r);
    r = &p->base->rot.z;
    *r = WRAPV(p->base->rot.z, *r);
    sceVu0CopyVector(&p->base->unk_10, &p->base->pos);
    sceVu0CopyVector(&p->base->unk_30, &p->base->rot);
    sceVu0CopyMatrix(&p->body->m, &matrix_from_data_001F2170);
    p->scale[0] = (f32)(u32)a->x4B0->unk_244 * p->body->scale.x / 4096.0f;
    p->scale[1] = (f32)(u32)a->x4B0->unk_246 * p->body->scale.y / 4096.0f;
    p->scale[2] = (f32)(u32)a->x4B0->unk_248 * p->body->scale.z / 4096.0f;
    p->body->m.m[0].x = p->scale[0];
    p->body->m.m[1].y = p->scale[1];
    p->body->m.m[2].z = p->scale[2];
    sceVu0RotMatrixY(&p->unk_60, &p->body->m, WRAP(p->body->rot.y));
    sceVu0CopyMatrix(&p->body->m, &p->unk_60);
    sceVu0CopyVector(&p->body->m.m[3], &p->body->pos);
    p->body->m.m[3].w = 1.0f;
    sceVu0CopyVector(&p->pos, &p->base->pos);
    sceVu0CopyVector(&p->unk_50, &p->base->unk_40);
    sceVu0CopyVector(&p->unk_A0, &zero_vec_003139A0);
    p->unk_D0.hit = 0;
}

void ActorList_Init(void *arg0_in, s32 arg1) {
    s32 arg0 = (s32)arg0_in;
    u16 i;

    enemy_list_sbss_00202278 = arg0;
    enemy_list_sbss_00202280 = arg1;
    memset(&enemy_list_bss_004A4570, 0, 0x30C);
    for (i = 0; i < 0x81; i++) {
        enemy_list_bss_004A4570.a[i] = i;
    }
    enemy_list_bss_004A4570.n = 0x81;
}

void *EnemyType_Get(s32 i) {
    if (i < 0 || i > 0xFF) {
        return NULL;
    }
    if (!enemy_model_sbss_00202284) {
        return NULL;
    }
    return (u8 *)(i * 64) + (s32)enemy_model_sbss_00202284 + 16;
}

s32 EnemyType_LoadTable(s8 *p) {
    s32 b;
    s32 *a;

    Arc_LoadFile(0x3F114AF, p, &a, &b);
    (*(s32 *)&enemy_model_sbss_00202284) = *a;
    return 0;
}

void Enemy_UpdateSfxTransform(Actor *arg0) {
    f32 mtx[16];
    f32 tmp[16];
    s8 *v;
    s32 i;
    s8 *e;
    s32 off;
    s32 off4;
    s8 *base;
    ActorCtl *o;
    Hd *h;

    if (arg0 != NULL) {
        base = M2C_FIELD(arg0, s8 **, 0x518);
        o = (ActorCtl *)(base + 0x180);
        if (M2C_FIELD(base, Fl **, 0x19C)->en) {
            h = *M2C_FIELD(base, Hd ***, 0xB0);
            i = 0;
            off = 0;
            off4 = 0;
            v = (s8 *)((s32)h->data + sfx_all_sbss_00201F2C * (h->n * 0x140 + 0x200));
            do {
                s8 *t = ((s8 *)o->def) + off;

                e = t + 0x2B0;
                if (M2C_FIELD(t, u16 *, 0x2E0) != 0) {
                    sceVu0CopyMatrix(mtx, v + (M2C_FIELD(e, u8 *, 0x32) + 1) * 0x140 + 0xC0);
                    Mtx_Compose(tmp, e, e + 0x10, e + 0x20);
                    sceVu0MulMatrix(mtx, mtx, tmp);
                    Sfx_SetTransform(
                            (s8 *)(M2C_FIELD((s8 *)o->body + off4, s32 *, 0x124)), (s8 *)(mtx));
                }
                i++;
                off += 0x40;
                off4 += 4;
            } while (i < 8);
        }
    }
}
