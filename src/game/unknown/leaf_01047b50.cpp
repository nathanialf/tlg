/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_vector.h"

/* derived names: a pair of vectors copied member by member (its own copy
 * constructor: the array's copy goes element by element, two aligned
 * 16-byte moves each, not one memcpy) */
struct Pair01047b50 { /* derived name */

    Pair01047b50(const Pair01047b50 &other) : first(other.first), second(other.second) {}

    Vector4 first;  /* +0x0 */
    Vector4 second; /* +0x10 */
};

/* FUN_01047b50 is the copy of an array of the pairs with its lock
 * (tlg_game_array01343a80.h), out of line: instantiated here until its
 * caller FUN_01035ba0 is written. */
template Array01343a80<Pair01047b50>::Array01343a80(const Array01343a80<Pair01047b50> &other);
