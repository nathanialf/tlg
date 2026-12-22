/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c7880.h"

/* derived name: the complete destructor: lets the constraint at +0xb0 go, as the
 * destructors of the classes over it do, then the references are released,
 * the last first, then the root's destructor in line (its two names).
 * FUN_007a7ed0, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. */
RagdollNodeConstraint::~RagdollNodeConstraint()
{
    constraint.get()->clearBody(0);
    constraint.get()->clearBody(1);
    if (constraint.get()->node)
        FUN_00c5a160(constraint.get());
}
