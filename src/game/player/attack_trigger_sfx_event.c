#include "game/fx.h"
#include "game/effect.h"
#include "game/player.h"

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
