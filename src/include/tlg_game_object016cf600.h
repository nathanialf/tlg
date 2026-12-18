/* src/include/tlg_game_object016cf600.h: ParticleTextureBlender, the class
 * whose vtable is at 0x16cf600 (game region; docs/TARGETS.md), moved from
 * leaf_00b40a00.cpp: FUN_00b40a00 makes it and ParticleTextureBlenderSwing
 * (FUN_00b40b80) is built on it. Every name here but the registered ones is
 * derived. */
#ifndef TLG_GAME_OBJECT016CF600_H
#define TLG_GAME_OBJECT016CF600_H

#include "tlg_game_multibase.h"

/* derived names: the class whose vtable is at 0x16cf600
 * (config/vtables.derived.base.txt, stored by FUN_00b40a00): "ParticleTextureBlender" (regs
 * FUN_0092ddb0 0x93a625: 0x40 bytes, parent ParticleObject, Class137ba70), nothing of its own.
 * Slots 0 and 1 are the destructors folded with Object016b10c8's (0x1397860, 0x1397980); slots 5
 * to 8 Class137ba70's. */
class Object016cf600 : public Class137ba70 /* derived name */
{
  public:
    /* inlined in the creator (0xb40b0d to 0xb40b42): the vptrs at +0x0, +0x28 and +0x30 and
     * the reference at +0x38 cleared */
    Object016cf600(const Name &name) : Class137ba70(name) {}

    virtual ~Object016cf600();
};

#endif
