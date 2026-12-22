/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d1a08.h"

/* derived names: the complete destructor of Object016d1a08
 * ("ConstraintBallSocket", tlg_game_object016d1a08.h), its own body empty,
 * so the base destructor (0xccfd00) runs as a tail call; slot 0 of the
 * vtables at 0x16d1a08 (stored by FUN_00ccd940), 0x16d1a78 (stored by
 * FUN_00ccfe60), 0x16d1bc8 (stored by FUN_00cd5380) and 0x16d31a0 (stored
 * by FUN_00e903d0), slot 1 (0x13af050) the deleting destructor calling
 * 0xccfd00 before operator delete. One body for the 4 vtables. */
Object016d1a08::~Object016d1a08() {}

void ConstraintPivot::setPivot(int index, const Float4 &point)
{
    Float4 &pivot = pivots[index];
    if (magnitude(pivot.x - point.x) >= 0.0001f || magnitude(pivot.y - point.y) >= 0.0001f ||
        magnitude(pivot.z - point.z) >= 0.0001f) {
        pivot.x = point.x;
        pivot.y = point.y;
        pivot.z = point.z;
        pivot.w = point.w;
        flags |= 1;
    }
}
