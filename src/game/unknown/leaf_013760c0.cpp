/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0092cba0.h"

/* FUN_013760c0 is the emptying of an array of counted references to the
 * scene nodes to a given size (tlg_game_array01343a80.h's
 * RefArray0134f620<T>::setSize), out of line: the layer's own member over
 * this class, instantiated here and called by FUN_00949e10 (the array at
 * +0x28 of its object, to 0x800; its class not traced) and FUN_01375860 (the copies at +0x390,
 * to 10). */
template void RefArray0134f620<Object0092cba0>::setSize(unsigned);
