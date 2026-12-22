/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_holder00a8d620.h"

/* derived name: the receiver held, a reference taken while it is read. It has
 * no address of its own: the link takes it in line at its two calls
 * (FUN_00a8d620, FUN_00a8d6f0), which test the answer once more after the
 * reference is dropped (`test r15, r15` at 0xa8d6c2) */
Object016bdb18 *Controller00471a40::target() const
{
    Ref00503fb0<Object016bdb18> target(target28);
    return target.get();
}
