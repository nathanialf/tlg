/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d1c38.h"

/* derived names: a record of the ledges' buffer, 40 bytes: three points and a word (the four members
 * FUN_00cd5ca0 names), and the array's block of them */
struct Entry013af260 { /* derived name */
    u8 unknown0[0x28];
};

struct Array013af260 { /* derived name */
    Entry013af260 *unknown0;
};

/* slot 3 of the vtable at 0x16d1c38 (its pointer at 0x16d1c60), a tail call; FUN_00d0cc60 is reached
 * the same way by FUN_01354940 and FUN_0139ecf0 with other record sizes. The class's key function: its
 * destructor's three forms (0x13af250, 0x13af5c0, 0x13af6b0) are made here with the vtable */
void Object016d1c38::print(const void *records, int index, String01331840 *text)
{
    FUN_00d0cc60(this, &static_cast<const Array013af260 *>(records)->unknown0[index], text);
}
