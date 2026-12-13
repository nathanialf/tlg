/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016af1f8.h"

/* derived names: the complete destructor (D1) of Object016af1f8
 * (tlg_game_object016af1f8.h), slot 0, as a tail call to FUN_013723f0, which
 * stores that vtable itself and whose only other caller is the deleting
 * destructor in slot 1 (0x1372630): FUN_013723f0 is the same class's
 * base-object destructor (D2). Under D45 it is the separate D1 the game
 * compiler emits for the class's inline destructor, a jump to the D2. Free
 * functions on the class until the D2 can be written: its body inlines
 * Object016cc130's destructor (0x1372502 on), the OPEN question of
 * tlg_game_object016cc130.h; written out of line here it calls it (the
 * link's cost 290 against 175, round 1842D). */
void FUN_013723f0(Object016af1f8 *self); /* derived name */

void FUN_013723e0(Object016af1f8 *self) /* derived name */
{
    FUN_013723f0(self);
}

/* derived name: the deleting destructor (D0) of the same class, slot 1:
 * FUN_013723f0 (D2), then operator delete as a tail call. */
void FUN_01372630(Object016af1f8 *self) /* derived name */
{
    FUN_013723f0(self);
    operator delete(self);
}
