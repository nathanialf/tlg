/* src/include/tlg_game_particleswingset.h: the set of the particles' swings
 * (game region; docs/TARGETS.md), over the information classes
 * (tlg_game_multibase.h) and the swings themselves
 * (tlg_game_particleswing.h). */
#ifndef TLG_GAME_PARTICLESWINGSET_H
#define TLG_GAME_PARTICLESWINGSET_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_multibase.h"
#include "tlg_game_particleswing.h"

/* "TricoParticleSwingSetNormal" (regs FUN_0092ddb0 0x944255: 0x70 bytes, its
 * type at 0x58331f0, which the creator FUN_00b3dc00 leaves for the root's
 * constructor; the parent "ParticleSwingObjectInformation", 0x58 bytes, the
 * type of the creator of Object016b5900): the class whose vtable is at
 * 0x16b59a0 */
class TricoParticleSwingSetNormal : public Object016cf1c0
{
  public:
    /* inlined in its creator FUN_00b3dc00 after Object016cf1c0's members and
     * this class's vptrs: the array at +0x58 empty, its heap the current
     * one, its lock made free (0xb3dd7f..0xb3ddb0) */
    TricoParticleSwingSetNormal(const Name &name) : Object016cf1c0(name) {}

    virtual ~TricoParticleSwingSetNormal();
    void FUN_0137ba50();              /* FUN_00b3e270 */
    int FUN_00004340(int mask) const; /* FUN_00b3e130 */
    void *slot9(void *context); /* FUN_00b3de50 (leaf_00b3de50.cpp): the swung particle object */

    /* +0x58: the swings ("ParticlePositionSwing", regs FUN_0092ddb0
     * 0x944255), an array with its lock: the lock word at +0x6c made free
     * last (0xb3ddb0); FUN_009629c0 sets its elements by compare-and-swap
     * (0x962eb6). An array of the layer that knows the referenced class:
     * inferred from that function's growth (0x962b0a to 0x962b98), the
     * layer's setSize() in line */
    RefArray0134f620<ParticlePositionSwing> swings;
};

static_assert(sizeof(TricoParticleSwingSetNormal) == 0x70,
              "TricoParticleSwingSetNormal is registered with 0x70 bytes");

#endif
