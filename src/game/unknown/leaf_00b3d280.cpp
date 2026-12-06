/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013752a0.h"

/* derived names: slot 4 of the vtables at 0x16cc5b8 and 0x16cc478 and,
 * through the thunk 0xb3d2d0 (this - 0x38, the body inlined), slot 1 of the
 * base at +0x38: the int at +0x48 set to -1 and the three after +0x78
 * cleared, the pool at +0x20 emptied, then the pair at +0x68 cleared when
 * its second is set. */
void Object013752a0::FUN_00b3d280()
{
    unknown48 = -1;
    unknown7c = 0;
    Object016c7d80::unknown80 = 0;
    unknown78 = 0;
    FUN_00952eb0(static_cast<Object00952eb0 *>(unknown20.get()));
    queue50.clear();
}
