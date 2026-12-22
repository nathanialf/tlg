/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aa1b0.h"

/* FUN_004b2190 (tlg_game_object016aa1b0.h): the reference at +0x60 replaced
 * by the condor (exchanged, the new one raised and the old one dropped where
 * they differ), then the condor's node handed to setNode() (a tail call;
 * `mov rsi, [r15+0x28]` with no null test) */
void SoldierTargetCondor::setCondor(Object016a8430 *condor)
{
    held60.set(condor);
    setNode(condor->node);
}
