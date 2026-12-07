/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c71d0.h"

/* derived name: the complete destructor of the class whose vtable is at
 * 0x16c7208 (tlg_game_object016c71d0.h): the body is empty and the names
 * are released from the last entry down. FUN_01346c10, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016c7208::~Object016c7208() {}

/* derived name: FUN_0021c020, the constructor: the root's, then the arrays,
 * the name and the list made empty, the words at +0x44 and +0x48 cleared
 * (the list's vptr, its words and count and first name in one 16-byte
 * store, then the other 63 names) */
Object016c71d0::Object016c71d0(const Name &name) : Object016b9108(name), unknown44(0), unknown48(0)
{
}

/* derived name: FUN_01346cc0, the base-object destructor (D2) of the class
 * that holds one at +0x68, whose vtable is at 0x16c71d0: the body is empty;
 * the list's destructor above is in line (both vptrs stored first), which
 * is why the two are one unit's, then the array of references, the name,
 * the array of names and the root's names. FUN_01346ca0, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits its vtable too. */
Object016c71d0::~Object016c71d0() {}
