/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_constraint.h"

/* the constructor of ConstraintPivot (tlg_game_constraint.h): the base built from the name and
 * the kind, then each point the origin. The base has no copy of it: the link inlines it in the
 * creators of the classes over it (the 32-byte store at +0x60, 0xcd3a79, 0xccff85) */
ConstraintPivot::ConstraintPivot(const Name &name, int type)
    : ConstraintData(name, type),
      pivots{Float4(0.0f, 0.0f, 0.0f, 1.0f), Float4(0.0f, 0.0f, 0.0f, 1.0f)}
{
}
