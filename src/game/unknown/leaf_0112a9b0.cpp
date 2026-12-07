/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016c1640.h"

/* derived name: FUN_0112a9b0, the complete destructor: the script function
 * "BirdHead_Command" taken out of the registry, the owner's reference
 * emptied, then the members released, last first */
Command016c1640::~Command016c1640()
{
    FUN_00c89a10(D_5938c40->functions, "BirdHead_Command");
    owner->holder->ref1e0.clear();
}
