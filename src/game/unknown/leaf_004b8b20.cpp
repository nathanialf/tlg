/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aa320.h"

/* FUN_004b8b20 (tlg_game_object016aa320.h) */
void SoldierTargetPlayer::setPlayer(Object016a96d0 *player)
{
    reference4e0.set(player);
    setNode(player->node);
    const Object016a96d0 *held = static_cast<Object016a96d0 *>(reference4e0.get());
    unknowna0 = held->pos;
    unknown60 = held->pos;
    upper = held->pos;
    lower = held->pos;
    unknown90 = held->pos;
    unknowne0 = held->pos;
    unknownf0 = held->dirXZ;
}
