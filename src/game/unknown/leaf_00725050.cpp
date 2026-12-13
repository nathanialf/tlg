/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_character00724ca0.h"
#include "tlg_game_object016b85e0.h"

/* derived names: sets the pair of nodes the character refers to at +0x5b48
 * and +0x5b50 and marks them set (the int at +0x5b40 becomes 1); called by
 * the script function FUN_007d6590 under the character's lock at +0xad0. */
void FUN_00725050(Character00724ca0 *self, Object016b85e0 *first,
                  Object016b85e0 *second) /* derived name */
{
    self->pairSet = 1;
    self->first.set(first);
    self->second.set(second);
}
