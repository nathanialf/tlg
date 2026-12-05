/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_object016a87b8.h"

/* derived names: the complete destructor of Object016a87b8
 * (tlg_game_object016a87b8.h): it stores the vtable, the array at +0x260
 * gives its block back (tlg_game_block.h), then it tail-calls its base's destructor
 * (0x822440). FUN_0134d4b0, slot 1, is the deleting one. The destructor is
 * the class's key function, so this file emits the vtable. */
Object016a87b8::~Object016a87b8() {}

/* derived names: the constructor (0x344670, called by its creator
 * FUN_00344510): Object016aeab0's with the -1 at +0x258, the array made
 * empty, the fields from +0x280 set in order, the two FLT_MAX values after
 * them (`mov dword [rbx+0x278], 0x7f7fffff` after +0x290's store), then the
 * array emptied with room for 0x80 values. */
Object016a87b8::Object016a87b8(const Name &name)
    : Object016aeab0(name, -1), aiFlags(0), unknown284(0), pathWalkDoorPos(-1.0f), isFocus(0),
      isStrong(0)
{
    unknown278 = FLT_MAX;
    unknown27c = FLT_MAX;
    spaceInfo.clear(0x80);
}
