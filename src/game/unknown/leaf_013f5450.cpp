/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object013cf780.h"

/* derived names: the object whose lists FUN_013f5450 adds to: an array of
 * lists at +0x108 (the count at +0x110, the capacity at +0x114, the owner's
 * index at +0x118; 40-byte elements); its callers FUN_01039fe0 and
 * FUN_012964f0 are not written, the rest is not traced */
struct Lists013f5450 {                                   /* derived name */
    int addList(int size, int unknown14, int unknown20); /* FUN_013f5450 */

    u8 unknown0[0x108];
    Array05943280<Object013cf780> lists108; /* +0x108 */
};

/* FUN_013f5450: a list made (Object013cf780's constructor), its members
 * from an array new (Member013455b0 has a destructor: the size's multiply
 * checked for overflow, then the 16-byte cookie added, 0x13f5478), the
 * count and capacity that size, the ints set as Object013f7ea0's
 * constructor sets them; the list copied into the array (its reference
 * raised; the block grown through the owner its header names, the tag
 * tested: `cmp edx, 0xa` at 0x13f5579) and the local one's reference
 * dropped; the new list's index returned */
int Lists013f5450::addList(int size, int unknown14, int unknown20)
{
    Object013cf780 list;
    list.items = new Member013455b0[size];
    list.count = size;
    list.capacity = size;
    list.unknown10 = -1;
    list.unknown14 = unknown14;
    list.unknown20 = unknown20;
    int index = lists108.size();
    lists108.pushOwned(list);
    return index;
}
