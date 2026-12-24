/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_grid0097bb30.h"
#include "tlg_game_object016ab5d0.h"

/* derived name: the neck support, a reference taken while it is read (raised at 0x112d645, dropped at 0x112d65a). It has
 * no address of its own. INFERRED as a function of another unit, from its one call in FUN_0112bcd0: the answer is tested
 * once more behind the drop (`test rdx, rdx` at 0x112d6c1) though it is null on none of the ways that lead there, as
 * Controller00471a40::target()'s is at 0xa8d6c2 (holder00a8d620_target.cpp) */
Grid0097bb30 *Object016ab5d0::neckSupport() const
{
    Ref00503fb0<Grid0097bb30> support(held4d8);
    return support.get();
}
