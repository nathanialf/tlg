/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_constraint.h"

/* derived name: FUN_0134c610: the constraint's data exchanged for another by
 * compare-and-swap (the new raised, the old dropped), then bit 1 of the
 * flags at +0x20 */
void Constraint::setData(ConstraintData *value)
{
    data.set(value);
    flags |= 2;
}

/* derived name: FUN_0134c6f0: the same with the body at an index, then bit 3
 * of the flags */
void Constraint::setBody(unsigned index, RigidBodyExt *value)
{
    bodies[index].set(value);
    flags |= 8;
}
