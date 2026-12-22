/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_member01367690.h"
#include "tlg_game_node.h"

/* derived names: the member at +0x1c0 reset (FUN_013618c0), the count at
 * +0x2b8 cleared, then the counted reference of each 16-byte element of
 * the array at +0x298 dropped (the block and the count read again at each
 * one) and its count at +0x2a0 cleared; the block is kept. The owner
 * and the elements' first eight bytes are not traced. */
struct Element01367690 { /* derived name */
    u8 unknown0[0x8];
    Ref00503fb0<Object016b9108> reference; /* +0x8 */
};

struct Object01367690 { /* derived name */
    u8 unknown0[0x1c0];
    Member01367690 member1c0; /* +0x1c0 */
    u8 unknown280[0x18];
    Array05943280<Element01367690> elements; /* +0x298 */
    u8 unknown2b0[0x8];
    unsigned unknown2b8; /* +0x2b8 */
};

void FUN_01367690(Object01367690 *self) /* derived name */
{
    self->member1c0.reset();
    self->unknown2b8 = 0;
    self->elements.removeAll();
}
