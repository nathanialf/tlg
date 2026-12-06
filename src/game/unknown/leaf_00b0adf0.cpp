/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00b0a9f0.h"

/* derived names: three slots of the vtable at 0x16b3500 (with FUN_00b0ade0,
 * FUN_00b0ae60 between them): when the reference's owner is set, has its
 * body (+0x28) and its int at +0x4130 (+0x5b24, +0x6280 in the second and
 * third) is non-zero, the object's vector at +0x10 becomes the owner's point
 * (+0x4140, +0x5b30, +0x6290) less the body's position (+0x120), its w taken
 * from the point, and FUN_00b0a9f0 runs on the object. Classes and methods
 * unknown. */
static inline void place(Object00b0a9f0 *self, const Reference00b0a9f0 *reference, int set,
                         const Mark00b0a9f0 &point) /* derived name */
{
    const Float4A &position = reference->owner->body->unknown120;
    Mark00b0a9f0 offset = {point.x - position.x, point.y - position.y, point.z - position.z,
                           point.id};
    self->offset = offset;
    FUN_00b0a9f0(self, reference, set);
}

void FUN_00b0adf0(Object00b0a9f0 *self, const Reference00b0a9f0 *reference) /* derived name */
{
    const Owner00b0a9f0 *owner = reference->owner;
    if (owner && owner->body && owner->firstSet)
        place(self, reference, owner->firstSet, owner->firstPoint);
}

void FUN_00b0ae70(Object00b0a9f0 *self, const Reference00b0a9f0 *reference) /* derived name */
{
    const Owner00b0a9f0 *owner = reference->owner;
    if (owner && owner->body && owner->secondSet)
        place(self, reference, owner->secondSet, owner->secondPoint);
}

void FUN_00b0b550(Object00b0a9f0 *self, const Reference00b0a9f0 *reference) /* derived name */
{
    const Owner00b0a9f0 *owner = reference->owner;
    if (owner && owner->body && owner->thirdSet)
        place(self, reference, owner->thirdSet, owner->thirdPoint);
}
