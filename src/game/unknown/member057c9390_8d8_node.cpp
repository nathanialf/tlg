/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_member057c9390_8d8.h"

/* derived name: the object held, a reference taken while it is read. It has
 * no address of its own: the link takes it in line at its call in
 * FUN_00aba610, which tests the answer once more after the reference is
 * dropped (`test r13, r13` at 0xaba6d8) */
Object016b9108 *Member057c9390_38_8d8::node() const
{
    Ref00503fb0<Object016b9108> node(unknown28);
    return node.get();
}
