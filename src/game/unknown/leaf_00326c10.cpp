/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object016c7498.h"
#include "tlg_game_object016c74e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00326ab0.cpp, leaf_00326c00.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00326ab0(void *, const Name &name);
void FUN_00326c00(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of CondorAi2TailPulse */
extern Type00503fb0 *D_57cdb30; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57cc738 (guard 0x57cc730)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &condorAi2TailPulseName() /* derived name */
{
    static Name D_57cc738("CondorAi2TailPulse", false);
    return D_57cc738;
}

/* derived names: the named values of "state", "mode", "mode2", "motionType", "rayCastState": guarded static tables (0x57cdb40, guard 0x57cdb38, vtable 0x16c74e0; 0x57cdb88, guard 0x57cdb80, vtable 0x16c72e0; 0x57cdbb8, guard 0x57cdbb0, vtable 0x16c73f0; 0x57cdbf0, guard 0x57cdbe8, vtable 0x16c7498; 0x57cdc58, guard 0x57cdc50, vtable 0x16c74e0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c74e0 &stateNames057cdb40() /* derived name */
{
    static Object016c74e0 D_57cdb40;
    return D_57cdb40;
}

inline Object016c72e0 &modeNames057cdb88() /* derived name */
{
    static Object016c72e0 D_57cdb88;
    return D_57cdb88;
}

inline Object016c73f0 &mode2Names057cdbb8() /* derived name */
{
    static Object016c73f0 D_57cdbb8;
    return D_57cdbb8;
}

inline Object016c7498 &motionTypeNames057cdbf0() /* derived name */
{
    static Object016c7498 D_57cdbf0;
    return D_57cdbf0;
}

inline Object016c74e0 &rayCastStateNames057cdc58() /* derived name */
{
    static Object016c74e0 D_57cdc58;
    return D_57cdc58;
}

/* derived names: the registration of the class "CondorAi2TailPulse" under "Object" (0x27b0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "state" at +0x24 (kind 0x0, on the table stateNames); "mode" at +0x28 (kind 0x0, on the table
 * modeNames); "mode2" at +0x2c (kind 0x0, on the table mode2Names); "reqFreeMode" at +0x30 (kind
 * 0x0); "reqBattleMode" at +0x34 (kind 0x0); "shotWaitElapesedTime" at +0x38 (kind 0x4);
 * "afterShotLoopElapesedTime" at +0x3c (kind 0x4); "finishedElapsedTime" at +0x40 (kind 0x4);
 * "isStartEffect" at +0x44 (kind 0x0); "repeatCount" at +0x48 (kind 0x0); "isPlayingPulseAnim" at
 * +0x4c (kind 0x0); "isPlayingPulseAllowAnim" at +0x50 (kind 0x0); "isPlayingPulseStandbyLoopAnim"
 * at +0x54 (kind 0x0); "isPlayingPulseAfterShotLoopAnim" at +0x58 (kind 0x0); "isPlayingStopAnim"
 * at +0x5c (kind 0x0); "liftTailElapsedTime" at +0x60 (kind 0x4); "isAimComplete" at +0x64 (kind
 * 0x0); "aimCompleteRatio" at +0x68 (kind 0x4); "aimElapesedTime" at +0x6c (kind 0x4); "motionType"
 * at +0x70 (kind 0x0, on the table motionTypeNames); "isAfterStandby" at +0x74 (kind 0x0);
 * "requestFatigue" at +0x78 (kind 0x0); "suspendFatigue" at +0x7c (kind 0x0); "fatigueElapsedTime"
 * at +0x80 (kind 0x4); "overwriteBaseStartCmd" at +0x84 (kind 0xa); "tailDstSearchExtent" at +0x88
 * (kind 0x4); "tailDstPos" at +0x90 (kind 0x7); "tailSrcPos" at +0xa0 (kind 0x7); "tailDstId" at
 * +0xb0 (kind 0x0); "overwriteTailDstPos" at +0xc0 (kind 0x7); "isTailDstSwitching" at +0xd0 (kind
 * 0x0); "isTailDstLock" at +0xd4 (kind 0x0); "isCheck2ndRayWithRagdoll" at +0xd8 (kind 0x0);
 * "aimSearchRemainingTime" at +0xdc (kind 0x4); "tailDstFailureTime" at +0xe0 (kind 0x4);
 * "rayCastState" at +0xe4 (kind 0x0, on the table rayCastStateNames); "2ndRaysNum" at +0x2610 (kind
 * 0x1); "isPenetrationBasePoint" at +0x2630 (kind 0x0); "targetPos" at +0x26f0 (kind 0x7);
 * "targetEntName" at +0x2700 (kind 0xa); "lastTargetPos" at +0x2710 (kind 0x7); "targetPosAtCancel"
 * at +0x2720 (kind 0x7); "aiPosAtCancel" at +0x2730 (kind 0x7); "param_afterShotLoopTime" at
 * +0x2740 (kind 0x4); "param_fatigueTime" at +0x2744 (kind 0x4); "param_fatigueShotNum" at +0x2748
 * (kind 0x4); "param_selectFrontMotionAngle" at +0x274c (kind 0x4); "param_selectSideMotionAngle"
 * at +0x2750 (kind 0x4); "param_selectColumnMotionAngle" at +0x2754 (kind 0x4);
 * "param_navmeshSpChkExtent" at +0x2758 (kind 0x4); "param_navmeshAllowingFrontSpace" at +0x275c
 * (kind 0x4); "param_navmeshAllowingRearSpace" at +0x2760 (kind 0x4); "param_aimLimitTime" at
 * +0x2764 (kind 0x4); "param_srcOriginOffsetY" at +0x2768 (kind 0x4); "param_searchExtentShort" at
 * +0x276c (kind 0x4); "param_searchExtentMiddle" at +0x2770 (kind 0x4); "param_searchExtentLong" at
 * +0x2774 (kind 0x4); "param_tailSrcZOffsetShort" at +0x2778 (kind 0x4);
 * "param_tailSrcZOffsetMiddle" at +0x277c (kind 0x4); "param_tailSrcZOffsetLong" at +0x2780 (kind
 * 0x4); "param_raycastTgtOffset" at +0x2784 (kind 0x4); "param_aimCancelTime" at +0x2788 (kind
 * 0x4); "param_aimCalcintervalTime" at +0x278c (kind 0x4); "param_marginOfWall" at +0x2790 (kind
 * 0x4); "param_marginOfCondor" at +0x2794 (kind 0x4); "param_marginOfTarget" at +0x2798 (kind 0x4);
 * "param_effectDispDelayTime" at +0x279c (kind 0x4); "param_furBristleTime" at +0x27a0 (kind 0x4);
 * "param_repeatShotReserveTime" at +0x27a4 (kind 0x4); "param_isEnableChkPlayerIntersect" at
 * +0x27a8 (kind 0x0); "param_freePulseIntervalTime" at +0x27ac (kind 0x4); then the registry's
 * entry (0x32e630) */
// NONMATCHING: module only: 6461/6464 in the wide mini with leaf_00326ab0.cpp, leaf_00326c00.cpp,
// leaf_0134c7d0.cpp, leaf_0134c9e0.cpp, leaf_0134a310.cpp and leaf_0134b170.cpp, 31682 bytes as the
// base: the family's post-RA residual only (leaf_007b1760.cpp)
void FUN_00326c10()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_57cdb30) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c74e0 &stateTable = stateNames057cdb40();
        if (stateTable.size() == 0) {
            stateTable.add(Name("Idle"), 0);
            stateTable.add(Name("Search"), 1);
            stateTable.add(Name("Aim"), 2);
            stateTable.add(Name("Shot"), 3);
            stateTable.add(Name("Finalize"), 4);
        }
        field.setNamed(0x0, 0x0, &stateTable, Name("state", false), 0x24);
        fields.push(field);
        Object016c72e0 &modeTable = modeNames057cdb88();
        if (modeTable.size() == 0) {
            modeTable.add(Name("Electricity"), 0);
            modeTable.add(Name("Bullet"), 1);
        }
        field.setNamed(0x0, 0x0, &modeTable, Name("mode", false), 0x28);
        fields.push(field);
        Object016c73f0 &mode2Table = mode2Names057cdbb8();
        if (mode2Table.size() == 0) {
            mode2Table.add(Name("Normal"), 0);
            mode2Table.add(Name("Free"), 1);
            mode2Table.add(Name("Battle"), 2);
        }
        field.setNamed(0x0, 0x0, &mode2Table, Name("mode2", false), 0x2c);
        fields.push(field);
        field.set(0x0, 0x0, Name("reqFreeMode", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x0, 0x0, Name("reqBattleMode", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("shotWaitElapesedTime", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("afterShotLoopElapesedTime", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x4, 0x0, Name("finishedElapsedTime", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x0, 0x0, Name("isStartEffect", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x0, 0x0, Name("repeatCount", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x0, 0x0, Name("isPlayingPulseAnim", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x0, 0x0, Name("isPlayingPulseAllowAnim", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x0, 0x0, Name("isPlayingPulseStandbyLoopAnim", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x0, 0x0, Name("isPlayingPulseAfterShotLoopAnim", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x0, 0x0, Name("isPlayingStopAnim", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0x4, 0x0, Name("liftTailElapsedTime", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x0, 0x0, Name("isAimComplete", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0x4, 0x0, Name("aimCompleteRatio", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x4, 0x0, Name("aimElapesedTime", false), noTypeName(), 0x6c);
        fields.push(field);
        Object016c7498 &motionTypeTable = motionTypeNames057cdbf0();
        if (motionTypeTable.size() == 0) {
            motionTypeTable.add(Name("None"), 0);
            motionTypeTable.add(Name("LeftFront"), 1);
            motionTypeTable.add(Name("RightFront"), 2);
            motionTypeTable.add(Name("Left"), 3);
            motionTypeTable.add(Name("Right"), 4);
            motionTypeTable.add(Name("LeftForce"), 5);
            motionTypeTable.add(Name("RightForce"), 6);
            motionTypeTable.add(Name("Column"), 7);
            motionTypeTable.add(Name("Other"), 8);
        }
        field.setNamed(0x0, 0x0, &motionTypeTable, Name("motionType", false), 0x70);
        fields.push(field);
        field.set(0x0, 0x0, Name("isAfterStandby", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x0, 0x0, Name("requestFatigue", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x0, 0x0, Name("suspendFatigue", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x4, 0x0, Name("fatigueElapsedTime", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0xa, 0x0, Name("overwriteBaseStartCmd", false), noTypeName(), 0x84);
        fields.push(field);
        field.set(0x4, 0x0, Name("tailDstSearchExtent", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0x7, 0x0, Name("tailDstPos", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x7, 0x0, Name("tailSrcPos", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x0, 0x0, Name("tailDstId", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x7, 0x0, Name("overwriteTailDstPos", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0x0, 0x0, Name("isTailDstSwitching", false), noTypeName(), 0xd0);
        fields.push(field);
        field.set(0x0, 0x0, Name("isTailDstLock", false), noTypeName(), 0xd4);
        fields.push(field);
        field.set(0x0, 0x0, Name("isCheck2ndRayWithRagdoll", false), noTypeName(), 0xd8);
        fields.push(field);
        field.set(0x4, 0x0, Name("aimSearchRemainingTime", false), noTypeName(), 0xdc);
        fields.push(field);
        field.set(0x4, 0x0, Name("tailDstFailureTime", false), noTypeName(), 0xe0);
        fields.push(field);
        Object016c74e0 &rayCastStateTable = rayCastStateNames057cdc58();
        if (rayCastStateTable.size() == 0) {
            rayCastStateTable.add(Name("Zero"), 0);
            rayCastStateTable.add(Name("1st"), 1);
            rayCastStateTable.add(Name("2nd"), 2);
            rayCastStateTable.add(Name("Final"), 3);
            rayCastStateTable.add(Name("Overwrite"), 4);
        }
        field.setNamed(0x0, 0x0, &rayCastStateTable, Name("rayCastState", false), 0xe4);
        fields.push(field);
        field.set(0x1, 0x0, Name("2ndRaysNum", false), noTypeName(), 0x2610);
        fields.push(field);
        field.set(0x0, 0x0, Name("isPenetrationBasePoint", false), noTypeName(), 0x2630);
        fields.push(field);
        field.set(0x7, 0x0, Name("targetPos", false), noTypeName(), 0x26f0);
        fields.push(field);
        field.set(0xa, 0x0, Name("targetEntName", false), noTypeName(), 0x2700);
        fields.push(field);
        field.set(0x7, 0x0, Name("lastTargetPos", false), noTypeName(), 0x2710);
        fields.push(field);
        field.set(0x7, 0x0, Name("targetPosAtCancel", false), noTypeName(), 0x2720);
        fields.push(field);
        field.set(0x7, 0x0, Name("aiPosAtCancel", false), noTypeName(), 0x2730);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_afterShotLoopTime", false), noTypeName(), 0x2740);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_fatigueTime", false), noTypeName(), 0x2744);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_fatigueShotNum", false), noTypeName(), 0x2748);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_selectFrontMotionAngle", false), noTypeName(), 0x274c);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_selectSideMotionAngle", false), noTypeName(), 0x2750);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_selectColumnMotionAngle", false), noTypeName(), 0x2754);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_navmeshSpChkExtent", false), noTypeName(), 0x2758);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_navmeshAllowingFrontSpace", false), noTypeName(), 0x275c);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_navmeshAllowingRearSpace", false), noTypeName(), 0x2760);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_aimLimitTime", false), noTypeName(), 0x2764);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_srcOriginOffsetY", false), noTypeName(), 0x2768);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_searchExtentShort", false), noTypeName(), 0x276c);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_searchExtentMiddle", false), noTypeName(), 0x2770);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_searchExtentLong", false), noTypeName(), 0x2774);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_tailSrcZOffsetShort", false), noTypeName(), 0x2778);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_tailSrcZOffsetMiddle", false), noTypeName(), 0x277c);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_tailSrcZOffsetLong", false), noTypeName(), 0x2780);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_raycastTgtOffset", false), noTypeName(), 0x2784);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_aimCancelTime", false), noTypeName(), 0x2788);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_aimCalcintervalTime", false), noTypeName(), 0x278c);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_marginOfWall", false), noTypeName(), 0x2790);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_marginOfCondor", false), noTypeName(), 0x2794);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_marginOfTarget", false), noTypeName(), 0x2798);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_effectDispDelayTime", false), noTypeName(), 0x279c);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_furBristleTime", false), noTypeName(), 0x27a0);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_repeatShotReserveTime", false), noTypeName(), 0x27a4);
        fields.push(field);
        field.set(0x0, 0x0, Name("param_isEnableChkPlayerIntersect", false), noTypeName(), 0x27a8);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_freePulseIntervalTime", false), noTypeName(), 0x27ac);
        fields.push(field);
        fields.lock.unlock();
        D_57cdb30 = FUN_00cbb0e0(D_5945a38, condorAi2TailPulseName(), D_5949950[0].index, 0x27b0,
                                 &fields, 0x100, FUN_00326ab0, FUN_00326c00, 0, 0);
    }
    D_16dc090 = saved;
}
