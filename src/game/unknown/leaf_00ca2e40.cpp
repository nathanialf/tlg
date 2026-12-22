/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_creation.h"
#include "tlg_game_element013abee0.h"

/* derived names: a growable array of those elements with its spin lock in
 * the array's tail (+0x14) */
class Array013abee0 : public Array05943280<Element013abee0> /* derived name */
{
  public:
    Lock059458a4 lock; /* +0x14 */
};

/* FUN_013abee0 (leaf_013abee0.cpp) */
extern template void Array05943280<Element013abee0>::clear(unsigned);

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
