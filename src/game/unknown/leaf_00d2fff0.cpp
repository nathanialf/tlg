/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted00c23a40.h"

/* derived name: the object whose array at +0x31e78 FUN_00c23a40 appends to
 * (its caller FUN_00d48920); the rest is not traced */
struct Owner00d2fff0 /* derived name */
{
    u8 unknown0[0x31e78];
    Array05943280<Ref00503fb0<Counted00c23a40>> objects; /* +0x31e78 */
};

/* derived name: FUN_00c23a40 appends a reference to the array (tlg_game_array.h's
 * push; the growth is the header's); the body is FUN_001b59d0's byte for byte.
 * Never inlined (D106): the base's two call sites are calls in FUN_00d2fff0
 * (0xd30033, 0xd3009e), its only references (xref.py) */
NOINLINE void FUN_00c23a40(Array05943280<Ref00503fb0<Counted00c23a40>> *array,
                           const Ref00503fb0<Counted00c23a40> &value)
{
    array->push(value);
}

/* derived name: a reference to the object appended to the owner's array
 * (the reference a local, passed by address: the null path calls the
 * append on its own). The array's address is formed first, in the entry
 * (`add rdi, 0x31e78` at 0xd30007, before the null test), and the reference
 * lives to the end of the function: its drop's calls are calls, not jumps
 * (0xd30095, 0xd300a8, one epilogue) */
void FUN_00d2fff0(Owner00d2fff0 *self, Counted00c23a40 *object)
{
    Array05943280<Ref00503fb0<Counted00c23a40>> &objects = self->objects;
    Ref00503fb0<Counted00c23a40> reference(object);
    FUN_00c23a40(&objects, reference);
}
