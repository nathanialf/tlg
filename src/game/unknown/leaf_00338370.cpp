/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted002a8510.h"
#include "tlg_game_object016b85e0.h"

/* derived names: an object of the function FUN_00301ea0 (not traced): the
 * object its counted objects are attached to at +0x28 and the references
 * it keeps to them at +0x670. The rest is not traced. The object at +0x28
 * and the counted objects are nodes (FUN_00c55dd0 makes the first the
 * parent of the second, tlg_game_object016b85e0.h); the counted class is
 * not yet written over the node's. */
struct Owner00338370 { /* derived name */
    u8 unknown0[0x28];
    Object016b85e0 *owner28; /* +0x28 */
    u8 unknown30[0x640];
    Array05943280<Ref00503fb0<Counted002a8510>> kept670; /* +0x670 */
};

/* derived names: an object not yet attached to the owner's object is
 * attached to it and, unless the owner already keeps it, kept: in the first
 * empty reference of the array, else appended */
// NONMATCHING: 738 bytes for 737 in the gate's module (742 single-unit): the release of the
// temporary after FUN_002a8510 is a call where the base tail-jumps (0x338547, `jmp [rax+0x10]`),
// and `cmp [r12+8]` where the base reuses r13. The unit's TailCallElim marks no call after the
// temporary's address goes to the declared FUN_002a8510 (stage 1; the link has no TailCallElim).
// With FUN_002a8510's unit merged in (round 956B) the instructions are equal but the call goes to
// the out-of-line push, not 0x2a8510 (the wrapper is inlined): 0x2a8510 reads as push's own
// out-of-line instance, called directly here, which the module keeps out of line only with its
// other callers (FUN_0031db80, FUN_002f9ed0) written.
void FUN_00338370(Owner00338370 *self, Counted002a8510 *object) /* derived name */
{
    if (object && object->owner38 != self->owner28) {
        FUN_00c55dd0(static_cast<Object016b85e0 *>(static_cast<Counted00c14bc0 *>(object)),
                     self->owner28, 0);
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
