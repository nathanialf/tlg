/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8830.h"

/* derived name: slot 11 of the vtable at 0x16c7608: Object016c7948's slot, then
 * the nodes' lists of their edges made again when either sign asks for it.
 * The first member function out of line, so this file emits the vtable. */
void Object016c7608::slot11(float elapsed)
{
    Object016c7948::slot11(elapsed);
    if (unknown298 != 0 || (Object016b9108::flags & 0x10)) {
        FUN_0134d0e0();
        unknown298 = 0;
        Object016b9108::flags &= ~0x10;
    }
}
