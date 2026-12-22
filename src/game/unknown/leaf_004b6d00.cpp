/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_holder004b6fe0.h"
#include "tlg_game_object016aa1b0.h"
#include "tlg_game_object016aa320.h"
#include "tlg_game_object05945a38.h"

extern Type00503fb0 *D_57d7b20; /* derived name: SoldierTargetCondor's type (regs) */
extern Type00503fb0 *D_57d84e0; /* derived name: SoldierTargetPlayer's type (regs) */

/* FUN_004b6d00 (tlg_game_holder004b6fe0.h): under the array's lock, the
 * player's target kept when its node is the player's; else the old one taken
 * out of the array and let go, and for a player one made, given the player
 * and appended. Returns the target now held. */
SoldierTarget *Holder004b6fe0::takePlayer(Object016a96d0 *player)
{
    targets.lock.lock();
    const Object016b85e0 *node = player ? player->node : 0;
    SoldierTarget *target = playerTarget.get();
    if (!target || target->entity.get() != node) {
        if (target) {
            remove(target);
            playerTarget.clear();
        }
        if (player) {
            SoldierTargetPlayer *made =
                static_cast<SoldierTargetPlayer *>(FUN_00cbc5a0(D_5945a38, D_57d84e0, Name(), 1));
            made->setPlayer(player);
            FUN_004b7170(&targets, made);
            playerTarget.set(made);
        }
        target = playerTarget.get();
    }
    targets.lock.unlock();
    return target;
}

/* FUN_004b7270 (tlg_game_holder004b6fe0.h): the same for the condor */
SoldierTarget *Holder004b6fe0::takeCondor(Object016a8430 *condor)
{
    targets.lock.lock();
    const Object016b85e0 *node = condor ? condor->node : 0;
    SoldierTarget *target = condorTarget.get();
    if (!target || target->entity.get() != node) {
        if (target) {
            remove(target);
            condorTarget.clear();
        }
        if (condor) {
            SoldierTargetCondor *made =
                static_cast<SoldierTargetCondor *>(FUN_00cbc5a0(D_5945a38, D_57d7b20, Name(), 1));
            made->setCondor(condor);
            FUN_004b7170(&targets, made);
            condorTarget.set(made);
        }
        target = condorTarget.get();
    }
    targets.lock.unlock();
    return target;
}
