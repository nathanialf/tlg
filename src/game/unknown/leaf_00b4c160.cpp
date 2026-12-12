/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_soundgeneratorext.h"
#include "tlg_game_soundsource.h"

/* With a liner made (its name kept in entity_name), only its distance bias
 * is set; before that the time is counted and past half a second the liner
 * is made, given the generator's file, request and speed type, put under the
 * generator's node and handed each node of that node's tree that one of the
 * strings names. A generator of another type than 0 does neither. */
// NONMATCHING: 860 bytes for 840 in a mini with func_00503fb0, leaf_00cbc5a0, func_00c14bc0,
// leaf_00b4c4b0 and leaf_00b51aa0 (rounds 1777E to 1781E); the registers and the tests are the
// base's (generatorType in memory, then the node: 0xb4c244, 0xb4c250: the node read again at the
// test ranks after the type's load, so Reassociate leaves the type's test first in the `and`; with
// the local read at entry it ranks lower and comes first). Left: (1) the liner's distance bias store
// (0xb4c2b2 to 0xb4c2c7) is placed after the registry's walk in the base, here at the end; (2) the
// thread-local read at 0xb4c1e3 is initial-exec in the base, a __tls_get_addr call in the mini.
void SoundGeneratorExt::FUN_00b4c160(float elapsed)
{
    if (!unknown30)
        return;
    Object016b85e0 *owner = node; /* derived name */
    if (!(owner->unknown24 & 1))
        return;
    if (entity_name.index) {
        if (generatorType != 0)
            return;
        if (SoundSourceLiner *liner = findNamed<SoundSourceLiner>(entity_name, D_5833e58))
            liner->distanceBias = distanceBias;
        return;
    }
    timer += elapsed;
    if (!(timer > 0.5f) || generatorType != 0 || !node)
        return;
    SoundSourceLiner *liner =
        static_cast<SoundSourceLiner *>(D_5945a38->object(Name("SoundSourceLiner"), Name()));
    if (!liner)
        return;
    liner->unknown258 = 2;
    liner->unknown25c = speedType;
    liner->name268 = file;
    liner->request = request;
    liner->flags16 |= 1;
    FUN_00c55dd0(liner, owner, 0);
    entity_name = liner->name;
    for (unsigned i = 0; i < strings.size(); ++i) {
        if (Object016b85e0 *entity = FUN_00b4c4b0(this, i, owner))
            FUN_00b51aa0(liner, entity);
    }
}
