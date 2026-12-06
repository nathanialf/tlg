/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: an array of counted references that is always four long.
 * The referenced class is not traced. */
struct Table00c81810 /* derived name */
{
    void reset(); /* derived name */

    Array05943280<Ref00503fb0<Object016b9108>> entries; /* +0x0 */
};

/* FUN_00c81810 empties the array and makes it four null references
 * (tlg_game_array.h's setSize() with 4: `cmp dword [r14+0xc], 4`, the block
 * asked for with `mov edx, 0x20`, then the count stored and each slot
 * cleared with the block and the count read again). */
void Table00c81810::reset()
{
    entries.setSize(4);
}
