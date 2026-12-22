/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_constraint.h"
#include "tlg_game_object05945a38.h"

/* derived name: the type of the two targets the constructor below makes
 * (`mov rsi, [0x5945c20]` before FUN_00cbc5a0) */
extern Type00503fb0 *D_5945c20;

/* derived name: the constructor: the base built from the name with the
 * physicsType 4 ("Constraint", FUN_00ceb0b0's table; stored with the base's
 * fields, before the vptr, 0xccd3ad), the references and the ints cleared,
 * then each target made as an object of its type under the empty name and
 * pointed back at this object */
Constraint::Constraint(const Name &name) : PhysicsExt(name, 4), broken(0), userData(0)
{
    for (int i = 0; i < 2; ++i) {
        targets[i].set(D_5945a38->object(Name(), D_5945c20));
        targets[i].get()->constraint = this;
    }
}
