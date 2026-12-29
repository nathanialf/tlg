/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016a7c38.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"

extern Type00503fb0 *D_57cb0a8; /* derived name: Object016a7c38's type (leaf_002a2300.cpp) */
extern Type00503fb0 *D_5939080; /* derived name: the node's type */

/* derived name: Object016a7c38 started (1,816 bytes, not traced) */
void FUN_002a2db0(Object016a7c38 *object); /* derived name */

/* derived name: the script function's work, as FUN_00314a60 is that of
 * FUN_00314820 and FUN_003150d0: for a target that is a node, the condor's
 * node's component of Object016a7c38's type, made and added under the
 * world's write lock when it has none, takes it, 2.5 at +0x70 and 1 at
 * +0xd4, and is started. Whether the target was a node */
static bool startCatchEat(Object016a8430 *condor, Object016b9108 *target) /* derived name */
{
    if (!target || !target->isKindOf(D_5939080))
        return false;
    Object016b85e0 *goal = static_cast<Object016b85e0 *>(target);
    Ref00503fb0<Object016b85e0> node(condor->node);
    Ref00503fb0<Object016a7c38> catcher(static_cast<Object016a7c38 *>(
        static_cast<Object016b9108 *>(node.get()->component(D_57cb0a8))));
    if (!catcher.get()) {
        catcher.set(static_cast<Object016a7c38 *>(FUN_00cbc5a0(D_5945a38, D_57cb0a8, Name(), 0)));
        Object016a7c38 *made = catcher.get();
        D_5938c40->world->lockWrite();
        node.get()->addChild(made);
        D_5938c40->world->unlockWrite();
    }
    catcher.get()->held38.set(goal);
    catcher.get()->unknown70 = 2.5f;
    catcher.get()->unknownd4 = 1;
    FUN_002a2db0(catcher.get());
    return true;
}

/* the script C function "CondorCatchEatStart" (its address taken at
 * 0x222a22): for a condor whose state is not 0 (first argument) and a node
 * (second), the condor's node's component of Object016a7c38's type, made and
 * added under the world's write lock when it has none, takes the second node
 * as its target, 2.5 at +0x70 and 1 at +0xd4, and is started
 * (FUN_002a2db0), as FUN_00314a60 does for the player. No result without
 * them, else 1. */
int FUN_00314310(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_57cc6c8)) {
        Object016a8430 *condor = static_cast<Object016a8430 *>(object);
        if (condor->unknown30 != 0) {
            Object016b9108 *target = 0;
            ArgumentReader00c8c290 second(state, 1);
            FUN_00c8c290(&second, &target);
            if (startCatchEat(condor, target))
                return 1;
        }
    }
    return 0;
}
