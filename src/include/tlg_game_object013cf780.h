/* src/include/tlg_game_object013cf780.h: the list FUN_013cf780 builds
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT013CF780_H
#define TLG_GAME_OBJECT013CF780_H

#include "tlg_game_part0134af20.h"
#include "tlg_game_object016cae70.h"

struct Object013544e0;
void FUN_013544e0(Object013544e0 *self); /* derived name */

/* derived names: the list FUN_013cf780 builds (its stores: a pointer and two
 * counts at +0x0, +0x8 and +0xc, two ints of -1 at +0x10 and +0x14, a
 * counted object at +0x18 and an int at +0x20). The constructor makes the
 * holder of three arrays (Object016cae70, `mov edi, 0x70` and its vptr
 * stored in line) and puts it in by compare-and-swap, then runs clear(). */
class Object013cf780 /* derived name */
{
  public:
    Object013cf780(); /* FUN_013cf780 */

    /* the list emptied: the block, the count and the capacity cleared (one
     * 16-byte store), the holder's arrays emptied (FUN_013544e0, the
     * holder modelled there as Object013544e0), the two ints put back to
     * -1 (one 8-byte store) and the int at +0x20 cleared (0x13cf914) */
    void clear() /* derived name */
    {
        items = 0;
        count = 0;
        capacity = 0;
        FUN_013544e0(reinterpret_cast<Object013544e0 *>(unknown18.get()));
        unknown10 = -1;
        unknown14 = -1;
        unknown20 = 0;
    }

    /* public: FUN_013f5450 fills a local list's fields before it copies
     * the list into its owner's array */
    Member013455b0 *items; /* +0x0 */ /* derived name */
    int count; /* +0x8 */             /* derived name */
    int capacity; /* +0xc */          /* derived name */

    int unknown10;                         /* +0x10 */
    int unknown14;                         /* +0x14 */
    Ref00503fb0<Object016cae70> unknown18; /* +0x18: released by 0x13f7ea0 */
    int unknown20;                         /* +0x20 */
};

#endif
