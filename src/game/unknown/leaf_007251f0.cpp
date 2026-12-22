/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_character00724ca0.h"
#include "tlg_game_object016b85e0.h"

/* derived names: sets a pair of nodes the character refers to at +0x5ab8
 * and +0x5ac0 and a name at +0x5ac8, and marks them set (the int at +0x5ab0
 * becomes 1); called by the script function FUN_007d6b30 under the
 * character's lock at +0xad0. */
void FUN_007251f0(Character00724ca0 *self, Object016b85e0 *first, Object016b85e0 *second,
                  const Name &name) /* derived name */
{
    self->unknown5ab0 = 1;
    self->unknown5ab8.set(first);
    self->unknown5ac0.set(second);
    self->unknown5ac8 = name;
}
