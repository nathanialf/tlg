/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00b0a9f0.h"

/* derived names: by the reference's owner's mode at +0x2550 (1 to 5, the
 * jump table 0x1558ee8; 3 and any other mode do nothing) takes one of four
 * marks of the owner (+0x5580, +0x4ba0, +0x5e30, +0x3ad0 for 1, 2, 4, 5); when
 * the owner has its body (+0x28), the object's mark at +0x10 becomes the
 * owner's less the body's position (+0x120), its int taken from the owner's,
 * and FUN_00b0a9f0 runs on the object with that int (a tail call), as
 * FUN_00b0adf0 does with its points. What the modes and the int mean is not
 * traced. */
void FUN_00b0acf0(Object00b0a9f0 *self, const Reference00b0a9f0 *reference) /* derived name */
{
    const Owner00b0a9f0 *owner = reference->owner;
    Mark00b0a9f0 mark;
    switch (owner->mode) {
    case 1:
        mark = owner->firstMark;
        break;
    case 2:
        mark = owner->secondMark;
        break;
    case 4:
        mark = owner->fourthMark;
        break;
    case 5:
        mark = owner->fifthMark;
        break;
    default:
        return;
    }
    const Object016b85e0 *body = owner->body;
    if (body) {
        Mark00b0a9f0 offset = {mark.x - body->unknown120.x, mark.y - body->unknown120.y,
                               mark.z - body->unknown120.z, mark.id};
        self->offset = offset;
        FUN_00b0a9f0(self, reference, mark.id);
    }
}
