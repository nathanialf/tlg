/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_list00bed900.h"

/* derived names: passes a counted reference to its argument, held for the
 * call, to FUN_00bed710 with the list at +0xb8 of the object the pointer at
 * 0x5938c40 holds. */
struct Object05938c40 { /* derived name */
    u8 unknown0[0xb8];
    List00bed900 *unknownb8; /* +0xb8 */
};

extern Object05938c40 *D_5938c40;

void FUN_00bed710(List00bed900 *list,
                  const AtomicRef0045c470<Object016c8000> &object); /* derived name */

/* equal in a module with leaf_00bed710.cpp, whose body shows the callee does
 * not write the reference: the argument is kept in r15 across the call and
 * the null argument given a call of its own, as FUN_00cf8120 does */
void FUN_00be7e10(Object016b9108 *node) /* derived name */
{
    FUN_00bed710(D_5938c40->unknownb8,
                 AtomicRef0045c470<Object016c8000>(static_cast<Object016c8000 *>(node)));
}
