/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object016cac28.h"
#include "tlg_game_object016cac70.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00407f70.cpp, leaf_004080c0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00407f70(void *, const Name &name);
void FUN_004080c0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PlayerAi2Instruction */
extern Type00503fb0 *D_57d3a88; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57ca868 (guard 0x57ca860), 0x57d35b8 (guard 0x57d35b0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &playerAi2InstructionName() /* derived name */
{
    static Name D_57d35b8("PlayerAi2Instruction", false);
    return D_57d35b8;
}

/* derived names: the named values of "flags", "status", "statusInstSearch", "statusCondorInst", "statusGesture", "dbgFlags": guarded static tables (0x57d3cd0, guard 0x57d3cc8, vtable 0x16c7020; 0x57d3aa0, guard 0x57d3a98, vtable 0x16c7020; 0x57d3c60, guard 0x57d3c58, vtable 0x16cac70; 0x57d3bc8, guard 0x57d3bc0, vtable 0x16c73f0; 0x57d3c00, guard 0x57d3bf8, vtable 0x16cac28; 0x57d3df8, guard 0x57d3df0, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &flagsNames057d3cd0() /* derived name */
{
    static Object016c7020 D_57d3cd0;
    return D_57d3cd0;
}

inline Object016c7020 &statusNames057d3aa0() /* derived name */
{
    static Object016c7020 D_57d3aa0;
    return D_57d3aa0;
}

inline Object016cac70 &statusInstSearchNames057d3c60() /* derived name */
{
    static Object016cac70 D_57d3c60;
    return D_57d3c60;
}

inline Object016c73f0 &statusCondorInstNames057d3bc8() /* derived name */
{
    static Object016c73f0 D_57d3bc8;
    return D_57d3bc8;
}

inline Object016cac28 &statusGestureNames057d3c00() /* derived name */
{
    static Object016cac28 D_57d3c00;
    return D_57d3c00;
}

inline Object016c7020 &dbgFlagsNames057d3df8() /* derived name */
{
    static Object016c7020 D_57d3df8;
    return D_57d3df8;
}

/* derived names: the registration of the class "PlayerAi2Instruction" under "Object" (0x800 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "flags" at +0x294 (kind 0x1, on the table flagsNames); "isReset" at +0x298 (kind 0x0); "basePos"
 * at +0x60 (kind 0x7); "baseOfsTrigger" at +0x80 (kind 0x7); "basePosInterp" at +0x90 (kind 0x4);
 * "euler" at +0xa0 (kind 0x7); "pointingPos" at +0xb0 (kind 0x7); "pointingNormal" at +0xe0 (kind
 * 0x7); "pointingDistLimit" at +0xf0 (kind 0x4); "targetForce" at +0x240 (kind 0x4); "yaw" at
 * +0x244 (kind 0x4); "directionYaw" at +0x250 (kind 0x4); "rotVelDeg" at +0x254 (kind 0x4);
 * "rotVelMinDeg" at +0x258 (kind 0x4); "rotVelRange" at +0x25c (kind 0x5); "rotVelInterp" at +0x264
 * (kind 0x4); "pitchRangeDeg" at +0x268 (kind 0x4); "yawRangeDeg" at +0x26c (kind 0x4);
 * "pitchRangeDefaultDeg" at +0x270 (kind 0x4, flags 0x1); "yawRangeDefaultDeg" at +0x274 (kind 0x4,
 * flags 0x1); "fadeRangeDeg" at +0x278 (kind 0x4); "status" at +0x28c (kind 0x1, on the table
 * statusNames); "eyeCtGazeTargetTime" at +0x38c (kind 0x4); "eyeCtNoticeTricoTime" at +0x390 (kind
 * 0x4); "instProxyObj" at +0x2a8 (kind 0xc); "instProxyDist" at +0x2b0 (kind 0x4); "emblemObj" at
 * +0x2b8 (kind 0xc); "emblemDist" at +0x2c0 (kind 0x4); "emblemRange" at +0x2c4 (kind 0x5);
 * "emblemScale" at +0x2cc (kind 0x4); "emblemBasePhi" at +0x2d0 (kind 0x4); "emblemAttenRadius" at
 * +0x2d4 (kind 0x4); "emblemAttenRadiusMin" at +0x2d8 (kind 0x4); "emblemAttenMultiplier" at +0x2dc
 * (kind 0x4); "emblemFocusLodBias" at +0x2e0 (kind 0x4); "emblemFocusScale" at +0x2e4 (kind 0x4);
 * "emblemFocusWaitTime" at +0x2e8 (kind 0x4); "emblemFocusTransTime" at +0x2ec (kind 0x4);
 * "emblemFocusReset" at +0x2fc (kind 0x0); "emblemLight" at +0x340 (kind 0xc); "emblemObjIntensity"
 * at +0x348 (kind 0x4); "emblemLightIntensity" at +0x34c (kind 0x4); "emblemSprayObjIntensity" at
 * +0x350 (kind 0x4); "emblemSprayLightIntensity" at +0x354 (kind 0x4); "emblemFadeoutTime" at
 * +0x358 (kind 0x4); "emblemFadeoutElapsedTime" at +0x35c (kind 0x4, flags 0x1); "rayObj" at +0x360
 * (kind 0xc); "pulseIntrObj" at +0x368 (kind 0xc); "pulseIntrObjDist" at +0x370 (kind 0x4);
 * "pulseIntrObjElapsedTime" at +0x374 (kind 0x4); "boyIntrObj" at +0x378 (kind 0xc);
 * "boyIntrGazeSpeedAccel" at +0x380 (kind 0x4); "boyIntrGazeSpeedMax" at +0x384 (kind 0x4);
 * "triggerObj" at +0x398 (kind 0xc); "triggerName" at +0x3a8 (kind 0xa); "triggerOfs" at +0x3b0
 * (kind 0x7); "triggerAimPos" at +0x3c0 (kind 0x7); "triggerBlendRatio" at +0x3f0 (kind 0x4);
 * "triggerBlendDampingDist" at +0x3f4 (kind 0x4); "triggerIsDirectAim" at +0x3f8 (kind 0x0);
 * "triggerIsDemo" at +0x400 (kind 0x0); "statusInstSearch" at +0x638 (kind 0x0, flags 0x1, on the
 * table statusInstSearchNames); "gestureBasePos" at +0x640 (kind 0x7); "gestureBaseDir" at +0x650
 * (kind 0x7); "instTargetName" at +0x670 (kind 0xa, flags 0x1); "defaultSearchAngleExtent" at
 * +0x6e0 (kind 0x4); "searchAngleExtent" at +0x6e4 (kind 0x4);
 * "param_gestureMove_searchAngleExtent" at +0x6ec (kind 0x4); "param_gesture_sideAngleExtent" at
 * +0x6f0 (kind 0x4); "param_gesture_sideDistExtentXZ" at +0x6f4 (kind 0x4);
 * "param_gesture_spEdgePassDistance" at +0x6f8 (kind 0x4); "param_gesture_searchFrontAngle" at
 * +0x6fc (kind 0x4); "param_gesture_searchAngleMultiplier" at +0x700 (kind 0x4);
 * "param_gesture_searchDistToAngleRatio" at +0x704 (kind 0x5); "param_gestureJump_searchScoreRatio"
 * at +0x714 (kind 0x5); "param_gestureMove_searchScoreRatio" at +0x70c (kind 0x5);
 * "param_gesture_upperCameraPitch" at +0x71c (kind 0x4); "param_pathDistributionFrame" at +0x720
 * (kind 0x1); "param_rayDistributionFrame" at +0x724 (kind 0x1); "statusCondorInst" at +0x728 (kind
 * 0x0, on the table statusCondorInstNames); "isAcceptInstruction" at +0x72c (kind 0x0);
 * "acceptTimer" at +0x730 (kind 0x4, flags 0x1); "statusGesture" at +0x734 (kind 0x0, on the table
 * statusGestureNames); "paintObj" at +0x738 (kind 0xc); "paintWindObj" at +0x740 (kind 0xc);
 * "colorSprayName" at +0x750 (kind 0xa); "dbgFlags" at +0x778 (kind 0x1, on the table
 * dbgFlagsNames); "param_sprayMax" at +0x77c (kind 0x4); "param_sprayMin" at +0x780 (kind 0x4);
 * "param_sprayDistMax" at +0x784 (kind 0x4); "param_sprayPowerDist" at +0x788 (kind 0x4);
 * "param_sprayBloodScale" at +0x78c (kind 0x4); "emblemSprayObj" at +0x760 (kind 0xc);
 * "emblemSprayLight" at +0x770 (kind 0xc); "raySprayObj" at +0x758 (kind 0xc); then the registry's
 * entry (0x4128d0) */
void FUN_004080d0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d3a88) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &statusTable = statusNames057d3aa0();
        if (statusTable.size() == 0) {
            statusTable.set(Name("Point"), 0, 0, 0);
            statusTable.set(Name("Trigger"), 1, 0, 0);
            statusTable.set(Name("TargetIn"), 2, 0, 0);
            statusTable.set(Name("PointLocked"), 3, 0, 0);
            statusTable.set(Name("TriggerLocked"), 4, 0, 0);
            statusTable.set(Name("Zoom"), 5, 0, 0);
            statusTable.set(Name("Painting"), 6, 0, 0);
        }
        Object016c73f0 &statusCondorInstTable = statusCondorInstNames057d3bc8();
        if (statusCondorInstTable.size() == 0) {
            statusCondorInstTable.add(Name("Idle"), 0);
            statusCondorInstTable.add(Name("Instruction"), 1);
            statusCondorInstTable.add(Name("End"), 2);
        }
        Object016cac28 &statusGestureTable = statusGestureNames057d3c00();
        if (statusGestureTable.size() == 0) {
            statusGestureTable.add(Name("Idle"), 0);
            statusGestureTable.add(Name("GestureCall"), 1);
            statusGestureTable.add(Name("GestureMove"), 2);
            statusGestureTable.add(Name("GestureJump"), 3);
            statusGestureTable.add(Name("GestureAction"), 4);
            statusGestureTable.add(Name("GestureAttack"), 5);
            statusGestureTable.add(Name("GestureRise"), 6);
            statusGestureTable.add(Name("GestureCancel"), 7);
        }
        Object016cac70 &statusInstSearchTable = statusInstSearchNames057d3c60();
        if (statusInstSearchTable.size() == 0) {
            statusInstSearchTable.add(Name("Idle"), 0);
            statusInstSearchTable.add(Name("CalcCandidate"), 1);
            statusInstSearchTable.add(Name("CalcCandidateFinished"), 2);
            statusInstSearchTable.add(Name("SpPathFinding"), 3);
            statusInstSearchTable.add(Name("SpPathFindingFinished"), 4);
            statusInstSearchTable.add(Name("BoyRaycast"), 5);
            statusInstSearchTable.add(Name("BoyRaycastFinished"), 6);
            statusInstSearchTable.add(Name("CondorRaycast"), 7);
            statusInstSearchTable.add(Name("CondorRaycastFinished"), 8);
            statusInstSearchTable.add(Name("Conclusion"), 9);
        }
        Object016c7020 &flagsTable = flagsNames057d3cd0();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("FitTarget"), 0, 0, 0);
            flagsTable.set(Name("GazeTrico"), 1, 0, 0);
            flagsTable.set(Name("ChasePulse"), 2, 0, 0);
            flagsTable.set(Name("LockPoint"), 3, 0, 0);
            flagsTable.set(Name("LockTrigger"), 4, 0, 0);
            flagsTable.set(Name("EyeContact"), 5, 0, 0);
            flagsTable.set(Name("CondorViewCheck"), 6, 0, 0);
            flagsTable.set(Name("SpeedByDistance"), 7, 0, 0);
            flagsTable.set(Name("PulseView"), 8, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x294);
        fields.push(field);
        field.set(0x0, 0x0, Name("isReset", false), noTypeName(), 0x298);
        fields.push(field);
        field.set(0x7, 0x0, Name("basePos", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x7, 0x0, Name("baseOfsTrigger", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x4, 0x0, Name("basePosInterp", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x7, 0x0, Name("euler", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x7, 0x0, Name("pointingPos", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x7, 0x0, Name("pointingNormal", false), noTypeName(), 0xe0);
        fields.push(field);
        field.set(0x4, 0x0, Name("pointingDistLimit", false), noTypeName(), 0xf0);
        fields.push(field);
        field.set(0x4, 0x0, Name("targetForce", false), noTypeName(), 0x240);
        fields.push(field);
        field.set(0x4, 0x0, Name("yaw", false), noTypeName(), 0x244);
        fields.push(field);
        field.set(0x4, 0x0, Name("directionYaw", false), noTypeName(), 0x250);
        fields.push(field);
        field.set(0x4, 0x0, Name("rotVelDeg", false), noTypeName(), 0x254);
        fields.push(field);
        field.set(0x4, 0x0, Name("rotVelMinDeg", false), noTypeName(), 0x258);
        fields.push(field);
        field.set(0x5, 0x0, Name("rotVelRange", false), noTypeName(), 0x25c);
        fields.push(field);
        field.set(0x4, 0x0, Name("rotVelInterp", false), noTypeName(), 0x264);
        fields.push(field);
        field.set(0x4, 0x0, Name("pitchRangeDeg", false), noTypeName(), 0x268);
        fields.push(field);
        field.set(0x4, 0x0, Name("yawRangeDeg", false), noTypeName(), 0x26c);
        fields.push(field);
        field.set(0x4, 0x1, Name("pitchRangeDefaultDeg", false), noTypeName(), 0x270);
        fields.push(field);
        field.set(0x4, 0x1, Name("yawRangeDefaultDeg", false), noTypeName(), 0x274);
        fields.push(field);
        field.set(0x4, 0x0, Name("fadeRangeDeg", false), noTypeName(), 0x278);
        fields.push(field);
        field.setNamed(0x1, 0x0, &statusTable, Name("status", false), 0x28c);
        fields.push(field);
        field.set(0x4, 0x0, Name("eyeCtGazeTargetTime", false), noTypeName(), 0x38c);
        fields.push(field);
        field.set(0x4, 0x0, Name("eyeCtNoticeTricoTime", false), noTypeName(), 0x390);
        fields.push(field);
        field.set(0xc, 0x0, Name("instProxyObj", false), entityName(), 0x2a8);
        fields.push(field);
        field.set(0x4, 0x0, Name("instProxyDist", false), noTypeName(), 0x2b0);
        fields.push(field);
        field.set(0xc, 0x0, Name("emblemObj", false), entityName(), 0x2b8);
        fields.push(field);
        field.set(0x4, 0x0, Name("emblemDist", false), noTypeName(), 0x2c0);
        fields.push(field);
        field.set(0x5, 0x0, Name("emblemRange", false), noTypeName(), 0x2c4);
        fields.push(field);
        field.set(0x4, 0x0, Name("emblemScale", false), noTypeName(), 0x2cc);
        fields.push(field);
        field.set(0x4, 0x0, Name("emblemBasePhi", false), noTypeName(), 0x2d0);
        fields.push(field);
        field.set(0x4, 0x0, Name("emblemAttenRadius", false), noTypeName(), 0x2d4);
        fields.push(field);
        field.set(0x4, 0x0, Name("emblemAttenRadiusMin", false), noTypeName(), 0x2d8);
        fields.push(field);
        field.set(0x4, 0x0, Name("emblemAttenMultiplier", false), noTypeName(), 0x2dc);
        fields.push(field);
        field.set(0x4, 0x0, Name("emblemFocusLodBias", false), noTypeName(), 0x2e0);
        fields.push(field);
        field.set(0x4, 0x0, Name("emblemFocusScale", false), noTypeName(), 0x2e4);
        fields.push(field);
        field.set(0x4, 0x0, Name("emblemFocusWaitTime", false), noTypeName(), 0x2e8);
        fields.push(field);
        field.set(0x4, 0x0, Name("emblemFocusTransTime", false), noTypeName(), 0x2ec);
        fields.push(field);
        field.set(0x0, 0x0, Name("emblemFocusReset", false), noTypeName(), 0x2fc);
        fields.push(field);
        field.set(0xc, 0x0, Name("emblemLight", false), entityName(), 0x340);
        fields.push(field);
        field.set(0x4, 0x0, Name("emblemObjIntensity", false), noTypeName(), 0x348);
        fields.push(field);
        field.set(0x4, 0x0, Name("emblemLightIntensity", false), noTypeName(), 0x34c);
        fields.push(field);
        field.set(0x4, 0x0, Name("emblemSprayObjIntensity", false), noTypeName(), 0x350);
        fields.push(field);
        field.set(0x4, 0x0, Name("emblemSprayLightIntensity", false), noTypeName(), 0x354);
        fields.push(field);
        field.set(0x4, 0x0, Name("emblemFadeoutTime", false), noTypeName(), 0x358);
        fields.push(field);
        field.set(0x4, 0x1, Name("emblemFadeoutElapsedTime", false), noTypeName(), 0x35c);
        fields.push(field);
        field.set(0xc, 0x0, Name("rayObj", false), entityName(), 0x360);
        fields.push(field);
        field.set(0xc, 0x0, Name("pulseIntrObj", false), entityName(), 0x368);
        fields.push(field);
        field.set(0x4, 0x0, Name("pulseIntrObjDist", false), noTypeName(), 0x370);
        fields.push(field);
        field.set(0x4, 0x0, Name("pulseIntrObjElapsedTime", false), noTypeName(), 0x374);
        fields.push(field);
        field.set(0xc, 0x0, Name("boyIntrObj", false), entityName(), 0x378);
        fields.push(field);
        field.set(0x4, 0x0, Name("boyIntrGazeSpeedAccel", false), noTypeName(), 0x380);
        fields.push(field);
        field.set(0x4, 0x0, Name("boyIntrGazeSpeedMax", false), noTypeName(), 0x384);
        fields.push(field);
        field.set(0xc, 0x0, Name("triggerObj", false), entityName(), 0x398);
        fields.push(field);
        field.set(0xa, 0x0, Name("triggerName", false), noTypeName(), 0x3a8);
        fields.push(field);
        field.set(0x7, 0x0, Name("triggerOfs", false), noTypeName(), 0x3b0);
        fields.push(field);
        field.set(0x7, 0x0, Name("triggerAimPos", false), noTypeName(), 0x3c0);
        fields.push(field);
        field.set(0x4, 0x0, Name("triggerBlendRatio", false), noTypeName(), 0x3f0);
        fields.push(field);
        field.set(0x4, 0x0, Name("triggerBlendDampingDist", false), noTypeName(), 0x3f4);
        fields.push(field);
        field.set(0x0, 0x0, Name("triggerIsDirectAim", false), noTypeName(), 0x3f8);
        fields.push(field);
        field.set(0x0, 0x0, Name("triggerIsDemo", false), noTypeName(), 0x400);
        fields.push(field);
        field.setNamed(0x0, 0x1, &statusInstSearchTable, Name("statusInstSearch", false), 0x638);
        fields.push(field);
        field.set(0x7, 0x0, Name("gestureBasePos", false), noTypeName(), 0x640);
        fields.push(field);
        field.set(0x7, 0x0, Name("gestureBaseDir", false), noTypeName(), 0x650);
        fields.push(field);
        field.set(0xa, 0x1, Name("instTargetName", false), noTypeName(), 0x670);
        fields.push(field);
        field.set(0x4, 0x0, Name("defaultSearchAngleExtent", false), noTypeName(), 0x6e0);
        fields.push(field);
        field.set(0x4, 0x0, Name("searchAngleExtent", false), noTypeName(), 0x6e4);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_gestureMove_searchAngleExtent", false), noTypeName(),
                  0x6ec);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_gesture_sideAngleExtent", false), noTypeName(), 0x6f0);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_gesture_sideDistExtentXZ", false), noTypeName(), 0x6f4);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_gesture_spEdgePassDistance", false), noTypeName(), 0x6f8);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_gesture_searchFrontAngle", false), noTypeName(), 0x6fc);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_gesture_searchAngleMultiplier", false), noTypeName(),
                  0x700);
        fields.push(field);
        field.set(0x5, 0x0, Name("param_gesture_searchDistToAngleRatio", false), noTypeName(),
                  0x704);
        fields.push(field);
        field.set(0x5, 0x0, Name("param_gestureJump_searchScoreRatio", false), noTypeName(), 0x714);
        fields.push(field);
        field.set(0x5, 0x0, Name("param_gestureMove_searchScoreRatio", false), noTypeName(), 0x70c);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_gesture_upperCameraPitch", false), noTypeName(), 0x71c);
        fields.push(field);
        field.set(0x1, 0x0, Name("param_pathDistributionFrame", false), noTypeName(), 0x720);
        fields.push(field);
        field.set(0x1, 0x0, Name("param_rayDistributionFrame", false), noTypeName(), 0x724);
        fields.push(field);
        field.setNamed(0x0, 0x0, &statusCondorInstTable, Name("statusCondorInst", false), 0x728);
        fields.push(field);
        field.set(0x0, 0x0, Name("isAcceptInstruction", false), noTypeName(), 0x72c);
        fields.push(field);
        field.set(0x4, 0x1, Name("acceptTimer", false), noTypeName(), 0x730);
        fields.push(field);
        field.setNamed(0x0, 0x0, &statusGestureTable, Name("statusGesture", false), 0x734);
        fields.push(field);
        field.set(0xc, 0x0, Name("paintObj", false), entityName(), 0x738);
        fields.push(field);
        field.set(0xc, 0x0, Name("paintWindObj", false), entityName(), 0x740);
        fields.push(field);
        field.set(0xa, 0x0, Name("colorSprayName", false), noTypeName(), 0x750);
        fields.push(field);
        Object016c7020 &dbgFlagsTable = dbgFlagsNames057d3df8();
        if (dbgFlagsTable.size() == 0) {
            dbgFlagsTable.set(Name("Disp"), 0, 0, 0);
            dbgFlagsTable.set(Name("ForcePainting"), 1, 0, 0);
            dbgFlagsTable.set(Name("ForceLaserPointer"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dbgFlagsTable, Name("dbgFlags", false), 0x778);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_sprayMax", false), noTypeName(), 0x77c);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_sprayMin", false), noTypeName(), 0x780);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_sprayDistMax", false), noTypeName(), 0x784);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_sprayPowerDist", false), noTypeName(), 0x788);
        fields.push(field);
        field.set(0x4, 0x0, Name("param_sprayBloodScale", false), noTypeName(), 0x78c);
        fields.push(field);
        field.set(0xc, 0x0, Name("emblemSprayObj", false), entityName(), 0x760);
        fields.push(field);
        field.set(0xc, 0x0, Name("emblemSprayLight", false), entityName(), 0x770);
        fields.push(field);
        field.set(0xc, 0x0, Name("raySprayObj", false), entityName(), 0x758);
        fields.push(field);
        fields.lock.unlock();
        D_57d3a88 = FUN_00cbb0e0(D_5945a38, playerAi2InstructionName(), D_5949950[0].index, 0x800,
                                 &fields, 0x100, FUN_00407f70, FUN_004080c0, 0, 0);
    }
    D_16dc090 = saved;
}
