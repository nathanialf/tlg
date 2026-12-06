/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013752a0.h"
#include "tlg_game_object016b85e0.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name */

/* The complete destructor (0x13752a0): each scene node of the array at
 * +0x390 handed to FUN_00c57220 and its reference taken out by exchange
 * (an unsigned counter, `jb`, handed to the
 * array's signed at(), `movsxd` at each pass, cookbook 1166; the block read
 * again after the call), then the members' and the bases' destructors. */
// NONMATCHING: 154/175 in a probe module (c1042/p2a0.sh), 712 bytes as the base: registers only, the
// counter in r14 and the index, element and count pointers in r13 where the base has them the other way
// (r13d the counter, `movsxd r14, r13d`); single-unit FUN_00ebf3f0 stays a call (module-only)
Object013752a0::~Object013752a0()
{
    for (unsigned i = 0; i < array390.size(); ++i) {
        if (Object016b9108 *node = array390.at(i).get()) {
            FUN_00c57220(static_cast<Object016b85e0 *>(node));
            array390.at(i).clear();
        }
    }
}
