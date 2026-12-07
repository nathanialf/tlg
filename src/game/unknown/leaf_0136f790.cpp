/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_owner00c69e10.h"

/* derived name: the vertices at +0x48 replaced, then the bit set from their
 * kind (the argument is not tested for null); called at
 * 0x81b548, 0x820be6, 0x8f5e33 and 0xcb2bf3; the holder is the owner of the slots, both
 * called on the copy FUN_008f5dd0 makes (0x8f5e33, 0x8f60f2) */
void FUN_0136f790(Owner00c69e10 *self, Object016baa48 *vertices)
{
    self->vertices48.set(vertices);
    self->flags44 = (self->flags44 & ~1u) | (vertices->kind == 1 || vertices->kind == 2);
}
