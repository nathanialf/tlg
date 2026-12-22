/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8650.h"

/* derived name: the object's state put back: the ints cleared, the two
 * vectors zeroed, the array at +0x2618 emptied (its count only), -1 and
 * the member at +0x2640 reset (its reference at +0x26d8 emptied by
 * compare-and-swap). Called by FUN_00301810, FUN_003073c0 and
 * FUN_0032f430 (a jump at its end). */
void Object016a8650::reset()
{
    state = 0;
    mode2 = 0;
    shotWaitElapesedTime = 0;
    afterShotLoopElapesedTime = 0;
    isStartEffect = 0;
    repeatCount = 0;
    motionType = 0;
    isAfterStandby = 0;
    requestFatigue = 0;
    fatigueElapsedTime = 0;
    tailSrcPos = FieldVector(0.0f, 0.0f, 0.0f, 0.0f);
    tailDstId = -1;
    secondRaysNum = 0;
    points2618.removeAll();
    isPenetrationBasePoint = 0;
    isTailDstSwitching = 0;
    isTailDstLock = 0;
    isCheck2ndRayWithRagdoll = 0;
    aimSearchRemainingTime = 0.0f;
    tailDstFailureTime = 0.0f;
    rayCastState = 0;
    member2640.reset();
}
