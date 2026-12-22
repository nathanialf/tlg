/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_charactercontrollerext.h"

/* slot 10: the requested commands emptied, each name released (its index
 * cleared), then the count set to 0; the block is kept */
void CharacterControllerExt::FUN_0069bb10()
{
    requestControlCommands.removeAll();
}
