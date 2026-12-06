/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_sensors002dab30.h"

/* derived names: FUN_002db990 appends a counted reference to an array unless
 * the array holds one to the same object (tlg_game_array.h's addUnique),
 * out of line: the array's own member over the sensors FUN_002da210 takes
 * out (tlg_game_sensors002dab30.h; called at 0x2da26c, 0x2da9b1, 0x2daa12),
 * instantiated here. FUN_005a42c0 is the same body. */
template void Array05943280<AtomicRef0045c470<Object016a7ff8>>::addUnique(
    const AtomicRef0045c470<Object016a7ff8> &);
