/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted00c23a40.h"

/* derived name: the object whose array at +0x31e78 FUN_00c23a40 appends to
 * (its caller FUN_00d48920); the rest is not traced */
struct Owner00d2fff0 /* derived name */
{
    u8 unknown0[0x31e78];
    Array05943280<Ref00503fb0<Counted00c23a40>> objects; /* +0x31e78 */
};

/* derived name: a reference to the object appended to the owner's array
 * (the reference a temporary, passed by address: the null path calls the
 * append on its own) */
// NONMATCHING: 56/61 in the whole module (round 617C): after the call the drop's first test reads
// the count at the object (`cmp dword [r15+8], 0xdeadc0de`) where the base reads it through the
// count's address the raise formed (`cmp dword [rbx], ...`, rbx = r15 + 8); every other
// instruction equal. The element class over Object016b9108 instead of the counted base: no change.
void FUN_00d2fff0(Owner00d2fff0 *self, Counted00c23a40 *object)
{
    FUN_00c23a40(&self->objects, Ref00503fb0<Counted00c23a40>(object));
}
