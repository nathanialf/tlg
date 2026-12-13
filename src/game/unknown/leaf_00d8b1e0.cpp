/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bae90.h"

/* derived name: the scene node made live (493 bytes, not written; it
 * calls itself on the node's children); this class's constructor calls it
 * last but one */
void FUN_00c56590(Object016b85e0 *node);

/* derived name: the constructor: the base built from the name, the members
 * made empty, then the pointer at +0x248 and the int at +0x240 cleared,
 * bit 0 of the flags set, the node made live (FUN_00c56590) and the int at
 * +0x8350 cleared */
Object016bae90::Object016bae90(const Name &name)
    : Object016b85e0(name), unknown238(0), unknown23c(0)
{
    unknown248 = 0;
    unknown240 = 0;
    flags16 |= 1;
    FUN_00c56590(this);
    unknown8350 = 0;
}

/* derived name: the complete destructor: the body is empty; the members
 * are torn down, last first, then the base's destructor FUN_00c55550 runs
 * as a tail call. FUN_00d8ba10, slot 1, is the deleting one. The destructor
 * is the class's key function, so this file emits the vtable. */
Object016bae90::~Object016bae90() {}
