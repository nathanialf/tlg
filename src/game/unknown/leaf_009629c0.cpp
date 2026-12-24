/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016b1308.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_particleswingset.h"
#include "tlg_game_string01331840.h"

extern Type00503fb0 *D_58331d8; /* derived name: TricoParticleSwingNormal's type */
extern Type00503fb0 *D_58331e0; /* derived name: ParticlePositionSwing's type */
extern Type00503fb0 *D_58331f0; /* derived name: TricoParticleSwingSetNormal's type */

/* derived names: a table of an older version made one of this: the swings
 * its "ParticleObject" array holds become the "ParticlePositionSwing"s of a
 * new swing set, each under the name the old one gives up (it takes
 * "tmp_" and its name), the set the table's "TricoSwingObjectFactory" and
 * the array empty. The version is handed back as it came (FUN_00964aa0
 * calls it with 60000 and with a version it works out). The swings get their
 * size by the reference array's own setSize() (FUN_013760c0's body): the
 * growth has no test of the block's tag (0x962b37), and the shared array's
 * emptying over these references (0x138c8d0) is not called. */
int Object016b1308::FUN_009629c0(int version)
{
    if (objects60.size() && !child90.get()) {
        TricoParticleSwingSetNormal *set = static_cast<TricoParticleSwingSetNormal *>(
            FUN_00cbc5a0(D_5945a38, D_58331f0, Name(), 0));
        if (set) {
            set->swings.setSize(objects60.size());
            const unsigned count = set->swings.size();
            for (unsigned i = 0; i < count; ++i) {
                ParticleObject *object = objects60.at(i).get();
                if (!object || !object->isKindOf(D_58331d8))
                    continue;
                TricoParticleSwingNormal *old = static_cast<TricoParticleSwingNormal *>(object);
                String01331840 name("%s", old->name.string());
                if (!FUN_00cbc2d0(D_5945a38, old, Name(String01331840("tmp_%s", name.text))))
                    continue;
                ParticlePositionSwing *swing = static_cast<ParticlePositionSwing *>(
                    FUN_00cbc5a0(D_5945a38, D_58331e0, Name(), 0));
                if (!swing || !FUN_00cbc2d0(D_5945a38, swing, Name(name)))
                    continue;
                static_cast<Level01395e80 &>(*swing) = *old;
                set->swings.slot(i).set(swing);
            }
            objects60.removeAll();
            child90.set(set);
        }
    }
    return version;
}
