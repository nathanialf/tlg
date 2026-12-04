/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00ca2e40: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
#include "tlg_game_array.h"
#include "tlg_game_creation.h"

/* derived names: a 32-byte element whose array at +0x8 gives its block back
 * when it goes; the word at +0x0 and the inner elements are not traced */
struct Element013abee0 {         /* derived name */
    u64 unknown0;                /* +0x0 */
    Array05943280<u32> unknown8; /* +0x8 */
};

/* derived names: a growable array of those elements with its spin lock in
 * the array's tail (+0x14) */
class Array013abee0 : public Array05943280<Element013abee0> /* derived name */
{
  public:
    Lock059458a4 lock; /* +0x14 */
};

/* FUN_013abee0: the emptying of the array to a given capacity
 * (tlg_game_array.h's clear(size)), out of line: each element's inner
 * block given back (the release inlined), the count cleared, the block
 * reallocated to the capacity */
template void Array05943280<Element013abee0>::clear(unsigned);

/* derived names: under the spin lock of the array at +0x288, empties the
 * array to no capacity and clears the byte at +0x2b0. The class is not
 * traced. */
struct Object00ca2e40 { /* derived name */
    u8 unknown0[0x288];
    Array013abee0 array; /* +0x288 */
    u8 unknown2a0[0x10];
    bool unknown2b0; /* +0x2b0 */
};

void FUN_00ca2e40(Object00ca2e40 *self) /* derived name */
{
    self->array.lock.lock();
    self->array.clear(0);
    self->unknown2b0 = false;
    self->array.lock.unlock();
}
