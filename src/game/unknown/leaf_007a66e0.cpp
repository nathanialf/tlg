/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: an entry of the array FUN_007a2ec0 walks: an object read
 * by pointer (+0x0: counts at +0x30 and +0x48, a block at +0x58) and a
 * counted reference to an object whose bit 0 at +0x24 keeps the entry
 * (+0x8). An entry is assigned its reference first, then its pointer
 * (0x7a6720: the exchange at +0x8 before the copy of +0x0, 0x7a67d6). */
struct Entry007a66e0 { /* derived name */

    Entry007a66e0 &operator=(const Entry007a66e0 &other)
    {
        reference = other.reference;
        object = other.object;
        return *this;
    }

    void *object;                          /* +0x0 */
    Ref00503fb0<Object016b9108> reference; /* +0x8 */
};

/* derived name: takes the entry at an index out of the array, the last one
 * put in its place (FUN_007a2ec0 drops each entry whose object is not kept) */
void FUN_007a66e0(Array05943280<Entry007a66e0> *entries, unsigned index) /* derived name */
{
    const unsigned last = entries->size() - 1;
    if (index < last)
        entries->begin()[index] = entries->begin()[last];
    entries->removeLast(1);
}
