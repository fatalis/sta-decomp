#include "m2c.h"
#include "game/mdl.h"
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u8 fA;
    u8 fB;
    struct { u8 x:3; u8 type:3; u8 y:2; } fC;
    struct { u8 a:2; u8 b:1; u8 c:5; } fD;
    u8 fE;
} Hdr;
typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
} Res;
typedef struct {
    s32 f0;
    u8 f4[1];
} Pool;
MdlRes **Pool_Alloc_3_001288C0(s32, s32);
void Pool_ArrayAppend_0_001535B0(void *, MdlRes **);
void memset(MdlRes *, s32, s32);
void Mdl_Relocate_1_00170380(Res *, MdlRes *);

MdlRes **Tex_LoadArchive_0_0016F950(Pool *p, Res **r) {
    s32 size;
    MdlRes **h;
    Hdr *hdr;

    hdr = (Hdr *)((s8 *)*r + 0x10);
    hdr = (Hdr *)((s32)hdr + 0x10 + ((*r)->f1C + 0xF & ~0xF));
    size = hdr->fB * 8 + (hdr->fE * 4 + (hdr->fA * 0x50 + (hdr->f6 * 4 + (hdr->f0 * 16 + 0x40 + hdr->f2 * 8))));
    h = Pool_Alloc_3_001288C0(p->f0, size);
    if (h == 0) {
        return 0;
    }
    Pool_ArrayAppend_0_001535B0(p->f4, h);
    memset(*h, 0, size);
    ((Res **)(*h)->base) = r;
    (*h)->meshCount = hdr->f0;
    (*h)->motionCount = hdr->f2;
    (*h)->x18 = hdr->f6;
    (*h)->x1C = hdr->fA;
    (*h)->x1E = hdr->fE;
    (*h)->x20 = hdr->fB;
    (*h)->x1A = hdr->f8;
    (*h)->refCountu = 0;
    (*h)->x2C = 0;
    (*h)->flags = 0;
    (*h)->kind = hdr->fC.type;
    (*h)->b6 = 0;
    if (hdr->fC.type == 1 && !hdr->fD.a && !hdr->fD.b) {
        (*h)->b6 = 1;
    }
    (*h)->b3 = 0;
    Mdl_Relocate_1_00170380(*r, *h);
    return h;
}
