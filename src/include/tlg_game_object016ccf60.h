/* src/include/tlg_game_object016ccf60.h: TricoParticleTextureSet, the class
 * whose vtable is at 0x16ccf60 (game region; docs/TARGETS.md), moved from
 * leaf_0137ffe0.cpp (its destructors) for its creator FUN_00969990. Every name
 * here but the registered ones is derived. */
#ifndef TLG_GAME_OBJECT016CCF60_H
#define TLG_GAME_OBJECT016CCF60_H

#include "tlg_game_multibase.h"

/* derived names: the class whose vtable is at 0x16ccf60
 * (config/vtables.derived.base.txt, stored by FUN_00969990 and
 * FUN_01380010), over Class137ba70 (tlg_game_multibase.h):
 * "TricoParticleTextureSet" (regs FUN_0092ddb0 0x944fab: 0x70 bytes, parent
 * ParticleObject; five fields "Texture" of kind 12 from +0x40, "ratio" of
 * kind 4 at +0x68). Its destructor stores the three vptrs, releases five
 * counted references from +0x40, the last first, then holds the bases'
 * (Object016cc450's reference at +0x38, the root's names). */
class Object016ccf60 : public Class137ba70 /* derived name */
{
  public:
    /* inlined in the creator (0x969a9d to 0x969ae2): the vptrs, then the
     * references and the ratio cleared in one run from +0x40 to +0x6b */
    Object016ccf60(const Name &name) : Class137ba70(name), ratio(0.0f) {}

    virtual ~Object016ccf60();

  private:
    AtomicRef0045c470<Object016b9108> unknown40[5]; /* +0x40 */
    float ratio;                                    /* +0x68 */
};

#endif
