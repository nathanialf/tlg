/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01353b30.h"

/* derived name: FUN_01353b30, the base-object destructor (D2): the body is
 * empty; the two references go, the last first. FUN_01353b10, slot 1, is
 * the deleting one. The destructor is the class's key function, so this
 * file emits the vtable. */
Object016cae48::~Object016cae48() {}

// NONMATCHING: 0x13534f0 (566 B; here 602): the first block as the base
// (ymm at +0x70, vmovaps at +0x90, dwords at +0xa0..+0xa8: the copies of
// FLOAT_ZERO / FLOAT_ONE are integer stores in one chain with the words, the
// aligned vector at +0x30 a float chain of its own); the second splits (dword
// at +0xc0, xmm at +0xc4): the link's SLP takes the object's stores in chunks
// of 16 and the vector at +0x30, already one store from the unit stage, is
// not counted, so +0xc0 closes the first chunk. The base's chunks (+0xa0 and
// +0xf0 their ends) need the four lanes at +0x30 still scalar at the link,
// i.e. not vectorised at the unit stage (a unit-stage chunk end between +0x98
// and +0x9c); the TLS reads general-dynamic in the probe (leaf_0139e0d0.cpp)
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
