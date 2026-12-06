/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_record013625c0.h"

/* derived names: an object with two arrays (counted references at +0x10,
 * plain pointers at +0x28) and two of Record013625c0 at +0x220 and +0x2c0 */
struct Holder013678f0 { /* derived name */
    u8 unknown0[0x10];
    Array05943280<Ref00503fb0<Counted00c14bc0>> references; /* +0x10 */
    Array05943280<void *> pointers;                         /* +0x28 */
    u8 unknown40[0x1e0];
    Record013625c0 record220; /* +0x220 */
    Record013625c0 record2c0; /* +0x2c0 */

    void reset(); /* derived name */
};

/* derived name: both records reset, then both arrays emptied and their
 * blocks given back */
void Holder013678f0::reset()
{
    record220.reset();
    record2c0.reset();
    references.clear();
    pointers.clear();
}
