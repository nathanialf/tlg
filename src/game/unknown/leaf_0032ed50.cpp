/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8650.h"

/* FUN_0032e7e0: the fields set in declaration order, the members made (the
 * 54 by FUN_013455b0, the array, the member at +0x2640), the constants
 * from +0x2740; then the array emptied with a capacity of 27 and the
 * member at +0x2640 reset again */
// NONMATCHING: 238 of 239: with both names Name(), +0x2740's run is not cut where the base cuts it (the
// first 16 stores end at +0x2758, 0x32ebad): two more single stores before it are wanted, which the two
// names give when their zero is not known to this unit (equal so in round 2170F with both made from the
// name of an empty C string, that function out of line in a unit of its own); no byte of the base
// shows how the two names were written.
Object016a8650::Object016a8650(const Name &name)
    : Object016b9108(name), state(0), mode(0), mode2(0), reqFreeMode(0), reqBattleMode(0),
      shotWaitElapesedTime(0.0f), afterShotLoopElapesedTime(0.0f), finishedElapsedTime(-1.0f),
      isStartEffect(0), repeatCount(0), isPlayingPulseAnim(0), isPlayingPulseAllowAnim(0),
      isPlayingPulseStandbyLoopAnim(0), isPlayingPulseAfterShotLoopAnim(0), isPlayingStopAnim(0),
      liftTailElapsedTime(0.0f), isAimComplete(0), aimCompleteRatio(0.0f), aimElapesedTime(0.0f),
      motionType(0), isAfterStandby(0), requestFatigue(0), suspendFatigue(0),
      fatigueElapsedTime(0.0f), overwriteBaseStartCmd(), tailDstSearchExtent(4.0f),
      tailDstPos(0.0f, 0.0f, 0.0f, 0.0f), tailSrcPos(0.0f, 0.0f, 0.0f, 0.0f), tailDstId(-1),
      overwriteTailDstPos(0.0f, 0.0f, 0.0f, 0.0f), isTailDstSwitching(0), isTailDstLock(0),
      isCheck2ndRayWithRagdoll(0), aimSearchRemainingTime(0.0f), tailDstFailureTime(0.0f),
      rayCastState(0), secondRaysNum(0), isPenetrationBasePoint(0),
      targetPos(0.0f, 0.0f, 0.0f, 0.0f), targetEntName(), lastTargetPos(0.0f, 0.0f, 0.0f, 0.0f),
      targetPosAtCancel(0.0f, 0.0f, 0.0f, 0.0f), aiPosAtCancel(0.0f, 0.0f, 0.0f, 0.0f),
      param_afterShotLoopTime(4.0f), param_fatigueTime(15.0f), param_fatigueShotNum(4.0f),
      param_selectFrontMotionAngle(90.0f), param_selectSideMotionAngle(90.0f),
      param_selectColumnMotionAngle(270.0f), param_navmeshSpChkExtent(4.0f),
      param_navmeshAllowingFrontSpace(1.2f), param_navmeshAllowingRearSpace(2.0f),
      param_aimLimitTime(10.0f), param_srcOriginOffsetY(3.5f), param_searchExtentShort(3.0f),
      param_searchExtentMiddle(3.5f), param_searchExtentLong(4.0f), param_tailSrcZOffsetShort(1.0f),
      param_tailSrcZOffsetMiddle(0.5f), param_tailSrcZOffsetLong(0.0f),
      param_raycastTgtOffset(0.5f), param_aimCancelTime(2.5f), param_aimCalcintervalTime(2.0f),
      param_marginOfWall(0.5f), param_marginOfCondor(2.0f), param_marginOfTarget(2.5f),
      param_effectDispDelayTime(0.8f), param_furBristleTime(1.8f),
      param_repeatShotReserveTime(5.0f), param_isEnableChkPlayerIntersect(0),
      param_freePulseIntervalTime(3.0f)
{
    points2618.clear(27);
    member2640.reset();
}

/* derived name: the complete destructor: the body is empty; the members
 * are released, last first, then the base. FUN_0032f090, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016a8650::~Object016a8650() {}
