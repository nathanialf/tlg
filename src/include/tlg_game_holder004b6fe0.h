/* src/include/tlg_game_holder004b6fe0.h: the soldiers' targets (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_HOLDER004B6FE0_H
#define TLG_GAME_HOLDER004B6FE0_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016a96d0.h"
#include "tlg_game_object016aa0d0.h"

typedef Array05943280<Ref00503fb0<SoldierTarget>> Array004b7b20; /* derived name */

/* FUN_004b7170 (leaf_004b7170.cpp): a reference to the target appended to
 * the array */
void FUN_004b7170(Array004b7b20 *targets, SoldierTarget *target); /* derived name */

/* derived names: what the record at +0x900 (tlg_game_target004ad600.h) holds
 * at +0x50: the soldiers' targets, of the class registered as SoldierTarget
 * and the ones over it, the array's lock word at +0x14 taken by every
 * function that changes them, and the two made for the player and for the
 * condor. The rest is not traced. */
struct Holder004b6fe0 /* derived name */
{
    /* FUN_004b6fe0 (leaf_004b6fe0.cpp): the target's reference taken out of
     * the array */
    void remove(SoldierTarget *target); /* derived name */

    /* FUN_004b6d00 and FUN_004b7270 (leaf_004b6d00.cpp): the target made for
     * the player, or for the condor; null for none */
    SoldierTarget *takePlayer(Object016a96d0 *player); /* derived name */
    SoldierTarget *takeCondor(Object016a8430 *condor); /* derived name */

    Array01343a80<Ref00503fb0<SoldierTarget>> targets; /* +0x0 */
    AtomicRef0045c470<SoldierTarget> playerTarget;     /* +0x18 */
    AtomicRef0045c470<SoldierTarget> condorTarget;     /* +0x20 */
};

#endif
