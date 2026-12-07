/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01353b30.h"

/* derived name: FUN_01353b30, the base-object destructor (D2): the body is
 * empty; the two references go, the last first. FUN_01353b10, slot 1, is
 * the deleting one. The destructor is the class's key function, so this
 * file emits the vtable. */
Object016cae48::~Object016cae48() {}

// NONMATCHING: 0x13534f0's blocks: the base stores each block's 0x10..0x47
// as one run of 4-byte constants (ymm at +0x10, xmm at +0x30, two dwords),
// the words merged with the floats; the build SLP-vectorizes the floats
// alone (xmm at +0x10, the words, xmm at +0x28 and +0x38), the same with the
// block's constructor in reset()'s unit; the TLS reads general-dynamic in
// the probe (leaf_0139e0d0.cpp)
/* derived name: FUN_013534f0, the constructor: the two blocks made, no
 * references, a new Object016c70d0 (value-initialised: zeroed, then its
 * arrays made) put in the reference at +0x128 by exchange, then every
 * field put back (reset(), a tail call) */
Object016cae48::Object016cae48()
{
    held128.set(new Object016c70d0());
    reset();
}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_01353b00(Object016cae48 *self) /* derived name */
{
    self->Object016cae48::~Object016cae48();
}
