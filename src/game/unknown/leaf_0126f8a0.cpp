/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_sortentry00ff2bf0.h"

/* FUN_0126f8a0: std::sort's worker over FUN_0125f2c0's records, ordered by
 * the vector's third lane (called at 0x125ffd1 when the first lanes span little). */
// NONMATCHING: a reading, not proven: the base's instance has internal linkage (its order a type local to FUN_0125f2c0, a lambda or a local class), so that the unit's own inliner takes the partition into the loop before the loop is rotated and the count `last - first` is one value (`mov rax, r15` at the loop's top). This instance, over an order with a name, keeps the partition out of line until the link (2727 against 2615 bytes for FUN_01003940). Compiled from a caller with a local order (not kept) FUN_01003940 is 2647 bytes: left are the loop-strength forms of the partition's two scans (three `neg` and `cmp x, -0x20` the base does not have) and the reload of `last - 1` at the loop's top. Claimed from FUN_0125f2c0's unit when it is written. Iterators of a class over the pointer (tried, not kept: 3066 bytes) give the scans the base's forms (3 `neg`, one `cmp x, -0x20`): the callers' array may hand std::sort such iterators; their class is not known.
template void std::sortRange<SortEntry00ff2bf0 *, long, LessZ0125f2c0>(SortEntry00ff2bf0 *,
                                                                       SortEntry00ff2bf0 *, long,
                                                                       LessZ0125f2c0);
