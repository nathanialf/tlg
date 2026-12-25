/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0135e680.h"

/* The destructor of an array of 64-byte records that each hold a counted
 * reference at +0x38 (tlg_game_object0135e680.h): the array's own member, a
 * function of its own in the executable, instantiated here. The body at
 * 0x135f4e0 is the base-object destructor (D2), the row's symbol: the
 * holders' destructors (Object016cb318, Object016cb7b0) call it, the
 * complete one (D1) being a jump to it that each unit inlines. */
template Array05943280<Result0134af20>::~Array05943280();
