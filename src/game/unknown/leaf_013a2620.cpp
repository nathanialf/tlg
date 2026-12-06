/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: two words and an int before an array of counted
 * references. The referenced class and the words are not traced. */
struct Set013a2620 /* derived name */
{
    void clear(); /* derived name */

    u64 unknown0;                                       /* +0x0 */
    u64 unknown8;                                       /* +0x8 */
    int unknown10;                                      /* +0x10 */
    Array05943280<Ref00503fb0<Object016b9108>> entries; /* +0x18 */
};

/* FUN_013a2620 clears the words (one 16-byte store) and the int, then
 * empties the array and gives its block back (clear(0) in line). */
void Set013a2620::clear()
{
    unknown0 = 0;
    unknown8 = 0;
    unknown10 = 0;
    entries.clear(0);
}
