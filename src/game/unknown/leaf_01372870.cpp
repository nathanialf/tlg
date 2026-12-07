/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cc308.h"

void Object016cc308::reset()
{
    menuScene.release();
    sc2LayoutEntityName.release();
    entityName.release();
    keyName.release();
    resFlag = 0;
    initPos.x = 0;
    initPos.y = 0;
    aligment = 0;
    pivotPos.x = 0;
    pivotPos.y = 0;
    initPrioZ = 0;
}
