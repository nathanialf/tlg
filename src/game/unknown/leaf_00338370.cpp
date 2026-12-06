/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016b85e0.h"

/* derived names: an object of the function FUN_00301ea0 (not traced): the
 * object its counted objects are attached to at +0x28 and the references
 * it keeps to them at +0x670. The rest is not traced. The object at +0x28
 * and the counted objects are nodes (FUN_00c55dd0 makes the first the
 * parent of the second, tlg_game_object016b85e0.h): the paths of
 * tlg_game_object016ab1d8.h, appended through push's instance 0x2a8510 as
 * FUN_0031db80 appends them. */
struct Owner00338370 { /* derived name */
    u8 unknown0[0x28];
    Object016b85e0 *owner28; /* +0x28 */
    u8 unknown30[0x640];
    Array05943280<Ref00503fb0<Object016ab1d8>> kept670; /* +0x670 */
};

/* derived names: an object not yet attached to the owner's object is
 * attached to it and, unless the owner already keeps it, kept: in the first
 * empty reference of the array, else appended */
// NONMATCHING: 738 bytes for 737 in a module (742 single-unit): the release of the temporary
// after push (0x2a8510, called through the explicit instantiation's declaration in
// tlg_game_object016ab1d8.h) is a call where the base tail-jumps (0x338547, `jmp [rax+0x10]`),
// and `cmp [r12+8]` where the base reuses r13. The unit's TailCallElim marks no call after the
// temporary's address goes to the declared push (stage 1; the link has no TailCallElim). Round
// 960B: push is now called directly, its other caller FUN_0031db80 written; 738 bytes in a probe
// of the two callers' units with push's and FUN_00cbc5a0's.
void FUN_00338370(Owner00338370 *self, Object016ab1d8 *object) /* derived name */
{
    if (object && object->parent != self->owner28) {
        FUN_00c55dd0(object, self->owner28, 0);
        if (self->kept670.indexOf(Ref00503fb0<Object016ab1d8>(object)) < 0) {
            for (unsigned i = 0; i < self->kept670.size(); ++i) {
                if (!self->kept670.at(i).get()) {
                    self->kept670.at(i).set(object);
                    return;
                }
            }
            self->kept670.push(Ref00503fb0<Object016ab1d8>(object));
        }
    }
}
