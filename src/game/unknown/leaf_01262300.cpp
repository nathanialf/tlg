/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_fadeslot00ff5c30.h"

/* derived names: slot 64 of the class whose vtable is at 0x16c2738 (its
 * pointer at 0x16c2948; the class is not named), FUN_00ff5c30's condition
 * (leaf_00ff5c30.cpp) over this class's fade at +0x10: the x FUN_0135b050
 * gives for the rotation of the fade's first target entry and the vector
 * looked up for the second argument's position, at most 0.5. Slot 69,
 * FUN_01262400, is FUN_00ff5d30's: the found vector's dot product with the
 * rotation's axis, not below -0.5. The types are not traced. */
int FUN_01262300(Object00ff5c30 *self, const Source00ff5c30 *source, void *,
                 Target00ff5c30 *target) /* derived name */
{
    const Float4A &rotation = rootRotation(self->fade);
    const Float4 &found = lookup(target, source->unknown30);
    Float4A point(found.x, found.y, found.z, found.w);
    return FUN_0135b050(&rotation, &point)->x <= 0.5f;
}

// NONMATCHING: FUN_00ff5d30's residual (leaf_00ff5c30.cpp), whose instructions these are: the dot product's
// (y + x) + z rewritten (x + z) + y by the machine combiner
int FUN_01262400(Object00ff5c30 *self, const Source00ff5c30 *source, void *,
                 Target00ff5c30 *target) /* derived name */
{
    const Float4A *pose = rootPose(self->fade);
    const Float4 found = lookup(target, source->unknown30);
    Float4Data axis;
    FUN_01353470(axis, pose[1]);
    return axis.x * found.x + axis.y * found.y + axis.z * found.z >= -0.5f;
}
