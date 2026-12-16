/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_charactercontrollerext.h"

/* derived name: the destructor has no body of its own: the members
 * released from the last, then ControllerExt's destructor as a tail jump.
 * The complete destructor 0x69b740 is aliased to the base-object one; the
 * deleting one 0x69bae0 calls it. */
CharacterControllerExt::~CharacterControllerExt() {}
