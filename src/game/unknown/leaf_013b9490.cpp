/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_vector.h"

/* derived names: a count and four arrays (FUN_00d4a7a0's); the 24 bytes at
 * +0x50 and what the values mean are not traced */
struct Lists013b9490 {                /* derived name */
    unsigned count;                   /* +0x0 */
    Array05943280<u32> unknown8;      /* +0x8 */
    Array05943280<u32> unknown20;     /* +0x20 */
    Array05943280<Vector4> unknown38; /* +0x38 */
    u8 unknown50[0x18];
    Array05943280<u32> unknown68; /* +0x68 */
};

/* derived name: the count cleared and each array emptied to no block */
void FUN_013b9490(Lists013b9490 *self) /* derived name */
{
    self->count = 0;
    self->unknown8.clear(0);
    self->unknown20.clear(0);
    self->unknown38.clear(0);
    self->unknown68.clear(0);
}
