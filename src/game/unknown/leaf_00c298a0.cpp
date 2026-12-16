/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_decal.h"

/* derived names: slot 0 of the vtable at 0x16b8450; the derived classes'
 * destructors tail-call it */
Decal::~Decal()
{
    held28.clear();
}
