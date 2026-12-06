/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted002a8510.h"

/* derived names: an object of the function FUN_00301ea0 (not traced): the
 * object its counted objects are attached to at +0x28 and the references
 * it keeps to them at +0x670. The rest is not traced. */
struct Owner00338370 { /* derived name */
    u8 unknown0[0x28];
    void *owner28; /* +0x28 */
    u8 unknown30[0x640];
    Array05943280<Ref00503fb0<Counted002a8510>> kept670; /* +0x670 */
};

void FUN_00c55dd0(Counted002a8510 *object, void *owner, int flags); /* derived name */

/* derived names: an object not yet attached to the owner's object is
 * attached to it and, unless the owner already keeps it, kept: in the first
 * empty reference of the array, else appended */
void FUN_00338370(Owner00338370 *self, Counted002a8510 *object) /* derived name */
{
    if (object && object->owner38 != self->owner28) {
        FUN_00c55dd0(object, self->owner28, 0);
        if (self->kept670.indexOf(Ref00503fb0<Counted002a8510>(object)) < 0) {
            for (unsigned i = 0; i < self->kept670.size(); ++i) {
                if (!self->kept670.at(i).get()) {
                    self->kept670.at(i).set(object);
                    return;
                }
            }
            FUN_002a8510(&self->kept670, Ref00503fb0<Counted002a8510>(object));
        }
    }
}
