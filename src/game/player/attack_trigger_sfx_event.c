#include "game/fx.h"
#include "game/effect.h"
#include "game/player.h"

/* The entry is fetched through this accessor at each use (test and address);
 * the CSE'd repeated use is what gives the retail register allocation. */
static inline FxEmitter *ent(FxParticle *o) {
    return *(FxEmitter **)((s32)o->inst + 0x210 + (o->node << 2));
}

void Attack_TriggerSfxEvent(FxParticle *o, s32 id) {
    Mtx m;
    FxEvent *x;
    s32 i;

    if (ent(o)->b2) {
        x = (FxEvent *)((ent(o)->b1 ? 4 : 0) * 16 +
                        (ent(o)->x6 * 12 + (ent(o)->x5 * 4 + (s32)((u8 *)(ent(o)->mod_count * 20) +
                                                                     (s32)ent(o)))) +
                        0x108);
        Fx_GetWorldMatrix(o, &m);
        for (i = 0; i < 4; i++, x++) {
            if (x->id == id) {
                Attack_HandleSfxEvent(o, id, x, &m, 0, 0, 0);
            }
        }
    }
}
