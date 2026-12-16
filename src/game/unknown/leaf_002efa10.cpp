/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_002ef8b0.cpp, leaf_002efa00.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_002ef8b0(void *, const Name &name);
void FUN_002efa00(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of CondorAi2Ext */
extern Type00503fb0 *D_57cc6c8; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57cc6e8 (guard 0x57cc6e0), 0x57cc6f8 (guard 0x57cc6f0), 0x57cc708 (guard 0x57cc700), 0x57cc718 (guard 0x57cc710), 0x57cc728 (guard 0x57cc720), 0x57cc738 (guard 0x57cc730), 0x57cc748 (guard 0x57cc740), 0x57cc758 (guard 0x57cc750), 0x57cc768 (guard 0x57cc760), 0x57cc778 (guard 0x57cc770), 0x57cc788 (guard 0x57cc780), 0x57cbde8 (guard 0x57cbde0), 0x57ccd60 (guard 0x57ccd58), 0x57ccd70 (guard 0x57ccd68), 0x57cc580 (guard 0x57cc578), 0x57ccd80 (guard 0x57ccd78), 0x57ccd90 (guard 0x57ccd88), 0x57ccda0 (guard 0x57ccd98), 0x57ccf08 (guard 0x57ccf00), 0x57cd040 (guard 0x57cd038), 0x57cd050 (guard 0x57cd048), 0x57cd060 (guard 0x57cd058)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &detailPathName() /* derived name */
{
    static Name D_57cc6e8("DetailPath", false);
    return D_57cc6e8;
}

inline const Name &condorAi2ControllerName() /* derived name */
{
    static Name D_57cc6f8("CondorAi2Controller", false);
    return D_57cc6f8;
}

inline const Name &condorAi2SlideControllerName() /* derived name */
{
    static Name D_57cc708("CondorAi2SlideController", false);
    return D_57cc708;
}

inline const Name &condorAi2TurnControllerName() /* derived name */
{
    static Name D_57cc718("CondorAi2TurnController", false);
    return D_57cc718;
}

inline const Name &condorPathGenName() /* derived name */
{
    static Name D_57cc728("CondorPathGen", false);
    return D_57cc728;
}

inline const Name &condorAi2TailPulseName() /* derived name */
{
    static Name D_57cc738("CondorAi2TailPulse", false);
    return D_57cc738;
}

inline const Name &condorAi2TailSupportName() /* derived name */
{
    static Name D_57cc748("CondorAi2TailSupport", false);
    return D_57cc748;
}

inline const Name &condorAi2TailHangdownName() /* derived name */
{
    static Name D_57cc758("CondorAi2TailHangdown", false);
    return D_57cc758;
}

inline const Name &condorAi2AssumedGazeName() /* derived name */
{
    static Name D_57cc768("CondorAi2AssumedGaze", false);
    return D_57cc768;
}

inline const Name &condorAi2SpEdgeName() /* derived name */
{
    static Name D_57cc778("CondorAi2SpEdge", false);
    return D_57cc778;
}

inline const Name &condorAi2SmallAnimalRecognizerName() /* derived name */
{
    static Name D_57cc788("CondorAi2SmallAnimalRecognizer", false);
    return D_57cc788;
}

inline const Name &condorAi2ActiveMoveName() /* derived name */
{
    static Name D_57cbde8("CondorAi2ActiveMove", false);
    return D_57cbde8;
}

inline const Name &ai2AreaInformationName() /* derived name */
{
    static Name D_57ccd60("Ai2AreaInformation", false);
    return D_57ccd60;
}

inline const Name &condorAreaSearchName() /* derived name */
{
    static Name D_57ccd70("CondorAreaSearch", false);
    return D_57ccd70;
}

inline const Name &condorAi2ControlModeName() /* derived name */
{
    static Name D_57cc580("CondorAi2ControlMode", false);
    return D_57cc580;
}

inline const Name &condorEyeControlName() /* derived name */
{
    static Name D_57ccd80("CondorEyeControl", false);
    return D_57ccd80;
}

inline const Name &condorBeakColorAnimName() /* derived name */
{
    static Name D_57ccd90("CondorBeakColorAnim", false);
    return D_57ccd90;
}

inline const Name &condorTailLightControlName() /* derived name */
{
    static Name D_57ccda0("CondorTailLightControl", false);
    return D_57ccda0;
}

inline const Name &condorStateName() /* derived name */
{
    static Name D_57ccf08("CondorState", false);
    return D_57ccf08;
}

inline const Name &proxyInfoName() /* derived name */
{
    static Name D_57cd040("ProxyInfo", false);
    return D_57cd040;
}

inline const Name &condorAi2ExtName() /* derived name */
{
    static Name D_57cd050("CondorAi2Ext", false);
    return D_57cd050;
}

inline const Name &ai2ExtName() /* derived name */
{
    static Name D_57cd060("Ai2Ext", false);
    return D_57cd060;
}

/* derived names: the named values of "debugDispApr", "debugDispCondor", "debugMode", "debugExcludeMove", "debugStayFlags", "approachFlags", "performLevel", "debugFlags": guarded static tables (0x57cc798, guard 0x57cc790, vtable 0x16c7020; 0x57cc8c0, guard 0x57cc8b8, vtable 0x16c7020; 0x57cc9e8, guard 0x57cc9e0, vtable 0x16c7020; 0x57ccb10, guard 0x57ccb08, vtable 0x16c7020; 0x57ccc38, guard 0x57ccc30, vtable 0x16c7020; 0x57ccdb0, guard 0x57ccda8, vtable 0x16c7020; 0x57cced8, guard 0x57cced0, vtable 0x16c72e0; 0x57ccf18, guard 0x57ccf10, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &debugDispAprNames057cc798() /* derived name */
{
    static Object016c7020 D_57cc798;
    return D_57cc798;
}

inline Object016c7020 &debugDispCondorNames057cc8c0() /* derived name */
{
    static Object016c7020 D_57cc8c0;
    return D_57cc8c0;
}

inline Object016c7020 &debugModeNames057cc9e8() /* derived name */
{
    static Object016c7020 D_57cc9e8;
    return D_57cc9e8;
}

inline Object016c7020 &debugExcludeMoveNames057ccb10() /* derived name */
{
    static Object016c7020 D_57ccb10;
    return D_57ccb10;
}

inline Object016c7020 &debugStayFlagsNames057ccc38() /* derived name */
{
    static Object016c7020 D_57ccc38;
    return D_57ccc38;
}

inline Object016c7020 &approachFlagsNames057ccdb0() /* derived name */
{
    static Object016c7020 D_57ccdb0;
    return D_57ccdb0;
}

inline Object016c72e0 &performLevelNames057cced8() /* derived name */
{
    static Object016c72e0 D_57cced8;
    return D_57cced8;
}

inline Object016c7020 &debugFlagsNames057ccf18() /* derived name */
{
    static Object016c7020 D_57ccf18;
    return D_57ccf18;
}

/* derived names: the registration of the class "CondorAi2Ext" under "Ai2Ext" (0x1a90 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "rootBonePos" at +0x520 (kind 0x7); "animPath" at +0x560 (kind 0xc); "processPath" at +0x568
 * (kind 0xc); "behaviorPath" at +0x570 (kind 0xc); "discretePath" at +0x578 (kind 0xc);
 * "walkBackPath" at +0x5f0 (kind 0xc); "actionPath" at +0x5c8 (kind 0xc); "turnPath" at +0x5d8
 * (kind 0xc); "reversePath" at +0x5e0 (kind 0xc); "nearSlidePath" at +0x608 (kind 0xc);
 * "nextSlidePath" at +0x610 (kind 0xc); "chkSlidePath" at +0x620 (kind 0xc); "interpolateSrcPath"
 * at +0x648 (kind 0xc); "interpolateDstPath" at +0x650 (kind 0xc); "freeMoveGoalPath" at +0x588
 * (kind 0xc); "guidePath" at +0x688 (kind 0x7, flags 0x10000); "bodyBoneNames" at +0x6a0 (kind 0xa,
 * flags 0x10000); "controller" at +0x6b8 (kind 0xc); "slideController" at +0x6c0 (kind 0xc);
 * "turnController" at +0x6c8 (kind 0xc); "pathGen" at +0x6d0 (kind 0xc); "tailPulse" at +0x738
 * (kind 0xc); "tailSupport" at +0x740 (kind 0xc); "tailHangdown" at +0x748 (kind 0xc);
 * "assumedGaze" at +0x768 (kind 0xc); "spEdge" at +0x770 (kind 0xc); "smallAnimalRecognizer" at
 * +0x778 (kind 0xc); "activeMove" at +0x780 (kind 0xc); "motionChannel" at +0x788 (kind 0x0);
 * "stopChannel" at +0x78c (kind 0x0); "animWork" at +0x790 (kind 0xc); "recoverLogDstPos" at
 * +0x1920 (kind 0x7, flags 0x10000); "recoverLogDstDir" at +0x1938 (kind 0x7, flags 0x10000);
 * "recoverGoalPos" at +0x1910 (kind 0x7); "discretePathMode" at +0x6d8 (kind 0x0); "forwardMode" at
 * +0x6dc (kind 0x0); "isIdlingTurnEnable" at +0x798 (kind 0x0); "isAutoGearChangeEnable" at +0x17e8
 * (kind 0x0); "debugDispApr" at +0x18fc (kind 0x1, on the table debugDispAprNames);
 * "debugDispCondor" at +0x1900 (kind 0x1, on the table debugDispCondorNames); "validDebugLog" at
 * +0x1950 (kind 0x0); "debugMode" at +0x1954 (kind 0x1, on the table debugModeNames);
 * "debugExcludeMove" at +0x1958 (kind 0x1, on the table debugExcludeMoveNames); "debugStayFlags" at
 * +0x195c (kind 0x1, on the table debugStayFlagsNames); "debugCutPathFrontLen" at +0x1960 (kind
 * 0x4); "debugCutPathBackLen" at +0x1964 (kind 0x4); "unsafeProxyYThr" at +0x1968 (kind 0x4);
 * "isUnsafeProxyPos" at +0x196c (kind 0x0); "availableLocatorIsNotFound" at +0x1978 (kind 0x0);
 * "pathUpdateTime" at +0x6e0 (kind 0x4); "animChangePathUpdate" at +0x6e4 (kind 0x0); "pathReady"
 * at +0x6e8 (kind 0x0); "isRespawn" at +0x6ec (kind 0x0); "isPartsChanged" at +0x6f0 (kind 0x0);
 * "isOnNavMesh" at +0x1974 (kind 0x0); "interestObjectAreaInfo" at +0x6f8 (kind 0xc);
 * "isAreaInfoEnable" at +0x700 (kind 0x0); "condorAreaSearch" at +0x708 (kind 0xc); "controlModes"
 * at +0x710 (kind 0xc, flags 0x10000); "aiModeName" at +0x72c (kind 0xa); "movementModeName" at
 * +0x730 (kind 0xa); "eyeControl" at +0x750 (kind 0xc); "beakAnim" at +0x758 (kind 0xc);
 * "tailLightControl" at +0x760 (kind 0xc); "approachFlags" at +0x17ec (kind 0x1, on the table
 * approachFlagsNames); "performLevel" at +0x7c4 (kind 0x0, on the table performLevelNames);
 * "saveData" at +0x17f0 (kind 0xc, flags 0x12); "debugDPSmoothWidth" at +0x1a00 (kind 0x4, flags
 * 0x12); "debugDPSmoothDiv" at +0x1a04 (kind 0x0, flags 0x12); "debugEnableDiscretePath" at +0x19f8
 * (kind 0x0, flags 0x12); "debugAreaSearch" at +0x19fc (kind 0x0, flags 0x12); "debugSwimPrm" at
 * +0x1a08 (kind 0x0, flags 0x12); "debugSwimTrsMax" at +0x1a10 (kind 0x7, flags 0x12);
 * "debugSwimAccelRate" at +0x1a20 (kind 0x7, flags 0x12); "debugSwimBrakeRate" at +0x1a30 (kind
 * 0x7, flags 0x12); "debugFlags" at +0x19f4 (kind 0x1, flags 0x12, on the table debugFlagsNames);
 * "proxyPositionHistory" at +0x1980 (kind 0xc, flags 0x10012); "enableRegulationCheck" at +0x19f0
 * (kind 0x0); "req_slide_rot_angle" at +0x1a84 (kind 0x4); "do_st_suspend" at +0x1a40 (kind 0x0);
 * then the registry's entry (0x2f96b0) */
// NONMATCHING: module only: 8462/8465 in the wide mini with leaf_00d0c810.cpp and
// leaf_0134a310.cpp, 40514 bytes as the base: the family's post-RA residual (the record's names
// zero store after `mov r13d, 1`)
void FUN_002efa10()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_57cc6c8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x7, 0x0, Name("rootBonePos", false), noTypeName(), 0x520);
        fields.push(field);
        field.set(0xc, 0x0, Name("animPath", false), detailPathName(), 0x560);
        fields.push(field);
        field.set(0xc, 0x0, Name("processPath", false), detailPathName(), 0x568);
        fields.push(field);
        field.set(0xc, 0x0, Name("behaviorPath", false), detailPathName(), 0x570);
        fields.push(field);
        field.set(0xc, 0x0, Name("discretePath", false), detailPathName(), 0x578);
        fields.push(field);
        field.set(0xc, 0x0, Name("walkBackPath", false), detailPathName(), 0x5f0);
        fields.push(field);
        field.set(0xc, 0x0, Name("actionPath", false), detailPathName(), 0x5c8);
        fields.push(field);
        field.set(0xc, 0x0, Name("turnPath", false), detailPathName(), 0x5d8);
        fields.push(field);
        field.set(0xc, 0x0, Name("reversePath", false), detailPathName(), 0x5e0);
        fields.push(field);
        field.set(0xc, 0x0, Name("nearSlidePath", false), detailPathName(), 0x608);
        fields.push(field);
        field.set(0xc, 0x0, Name("nextSlidePath", false), detailPathName(), 0x610);
        fields.push(field);
        field.set(0xc, 0x0, Name("chkSlidePath", false), detailPathName(), 0x620);
        fields.push(field);
        field.set(0xc, 0x0, Name("interpolateSrcPath", false), detailPathName(), 0x648);
        fields.push(field);
        field.set(0xc, 0x0, Name("interpolateDstPath", false), detailPathName(), 0x650);
        fields.push(field);
        field.set(0xc, 0x0, Name("freeMoveGoalPath", false), detailPathName(), 0x588);
        fields.push(field);
        field.set(0x7, 0x10000, Name("guidePath", false), noTypeName(), 0x688);
        fields.push(field);
        field.set(0xa, 0x10000, Name("bodyBoneNames", false), noTypeName(), 0x6a0);
        fields.push(field);
        field.set(0xc, 0x0, Name("controller", false), condorAi2ControllerName(), 0x6b8);
        fields.push(field);
        field.set(0xc, 0x0, Name("slideController", false), condorAi2SlideControllerName(), 0x6c0);
        fields.push(field);
        field.set(0xc, 0x0, Name("turnController", false), condorAi2TurnControllerName(), 0x6c8);
        fields.push(field);
        field.set(0xc, 0x0, Name("pathGen", false), condorPathGenName(), 0x6d0);
        fields.push(field);
        field.set(0xc, 0x0, Name("tailPulse", false), condorAi2TailPulseName(), 0x738);
        fields.push(field);
        field.set(0xc, 0x0, Name("tailSupport", false), condorAi2TailSupportName(), 0x740);
        fields.push(field);
        field.set(0xc, 0x0, Name("tailHangdown", false), condorAi2TailHangdownName(), 0x748);
        fields.push(field);
        field.set(0xc, 0x0, Name("assumedGaze", false), condorAi2AssumedGazeName(), 0x768);
        fields.push(field);
        field.set(0xc, 0x0, Name("spEdge", false), condorAi2SpEdgeName(), 0x770);
        fields.push(field);
        field.set(0xc, 0x0, Name("smallAnimalRecognizer", false),
                  condorAi2SmallAnimalRecognizerName(), 0x778);
        fields.push(field);
        field.set(0xc, 0x0, Name("activeMove", false), condorAi2ActiveMoveName(), 0x780);
        fields.push(field);
        field.set(0x0, 0x0, Name("motionChannel", false), noTypeName(), 0x788);
        fields.push(field);
        field.set(0x0, 0x0, Name("stopChannel", false), noTypeName(), 0x78c);
        fields.push(field);
        field.set(0xc, 0x0, Name("animWork", false), D_5949950[0], 0x790);
        fields.push(field);
        field.set(0x7, 0x10000, Name("recoverLogDstPos", false), noTypeName(), 0x1920);
        fields.push(field);
        field.set(0x7, 0x10000, Name("recoverLogDstDir", false), noTypeName(), 0x1938);
        fields.push(field);
        field.set(0x7, 0x0, Name("recoverGoalPos", false), noTypeName(), 0x1910);
        fields.push(field);
        field.set(0x0, 0x0, Name("discretePathMode", false), noTypeName(), 0x6d8);
        fields.push(field);
        field.set(0x0, 0x0, Name("forwardMode", false), noTypeName(), 0x6dc);
        fields.push(field);
        field.set(0x0, 0x0, Name("isIdlingTurnEnable", false), noTypeName(), 0x798);
        fields.push(field);
        field.set(0x0, 0x0, Name("isAutoGearChangeEnable", false), noTypeName(), 0x17e8);
        fields.push(field);
        Object016c7020 &debugDispAprTable = debugDispAprNames057cc798();
        if (debugDispAprTable.size() == 0) {
            debugDispAprTable.set(Name("MainPath"), 0, 0, 0);
            debugDispAprTable.set(Name("ProcessPath"), 1, 0, 0);
            debugDispAprTable.set(Name("BehaviorPath"), 2, 0, 0);
            debugDispAprTable.set(Name("WalkBackPath"), 3, 0, 0);
            debugDispAprTable.set(Name("PathVbs"), 4, 0, 0);
            debugDispAprTable.set(Name("PathCurvature"), 5, 0, 0);
            debugDispAprTable.set(Name("Guide"), 6, 0, 0);
            debugDispAprTable.set(Name("Turn"), 7, 0, 0);
            debugDispAprTable.set(Name("Slide"), 8, 0, 0);
            debugDispAprTable.set(Name("SlideVbs"), 9, 0, 0);
            debugDispAprTable.set(Name("ActionMove"), 10, 0, 0);
            debugDispAprTable.set(Name("Recover"), 11, 0, 0);
            debugDispAprTable.set(Name("FreeMove"), 12, 0, 0);
            debugDispAprTable.set(Name("AprCalcScore"), 13, 0, 0);
        }
        field.setNamed(0x1, 0x0, &debugDispAprTable, Name("debugDispApr", false), 0x18fc);
        fields.push(field);
        Object016c7020 &debugDispCondorTable = debugDispCondorNames057cc8c0();
        if (debugDispCondorTable.size() == 0) {
            debugDispCondorTable.set(Name("ProxyHistory"), 0, 0, 0);
            debugDispCondorTable.set(Name("TailPulse"), 1, 0, 0);
            debugDispCondorTable.set(Name("AssumedGaze"), 2, 0, 0);
            debugDispCondorTable.set(Name("PoseHistory"), 3, 0, 0);
            debugDispCondorTable.set(Name("ActiveMove"), 4, 0, 0);
        }
        field.setNamed(0x1, 0x0, &debugDispCondorTable, Name("debugDispCondor", false), 0x1900);
        fields.push(field);
        field.set(0x0, 0x0, Name("validDebugLog", false), noTypeName(), 0x1950);
        fields.push(field);
        Object016c7020 &debugModeTable = debugModeNames057cc9e8();
        if (debugModeTable.size() == 0) {
            debugModeTable.set(Name("SlideOnly"), 0, 0, 0);
            debugModeTable.set(Name("TurnOnly"), 1, 0, 0);
            debugModeTable.set(Name("StepBackOnly"), 2, 0, 0);
            debugModeTable.set(Name("AfraidMoveOnly"), 3, 0, 0);
            debugModeTable.set(Name("NoSlide"), 4, 0, 0);
            debugModeTable.set(Name("NoTurn"), 5, 0, 0);
            debugModeTable.set(Name("DiscretePath"), 6, 0, 0);
            debugModeTable.set(Name("CurvSpeedDown"), 7, 0, 0);
            debugModeTable.set(Name("ActionMove"), 8, 0, 0);
            debugModeTable.set(Name("FreeMoveEnable"), 9, 0, 0);
            debugModeTable.set(Name("FreeMoveOnly"), 10, 0, 0);
        }
        field.setNamed(0x1, 0x0, &debugModeTable, Name("debugMode", false), 0x1954);
        fields.push(field);
        Object016c7020 &debugExcludeMoveTable = debugExcludeMoveNames057ccb10();
        if (debugExcludeMoveTable.size() == 0) {
            debugExcludeMoveTable.set(Name("MV_C_WALKSLOW"), 0, 0, 0);
            debugExcludeMoveTable.set(Name("MV_C_WALK"), 1, 0, 0);
            debugExcludeMoveTable.set(Name("MV_C_WALKFAST"), 2, 0, 0);
            debugExcludeMoveTable.set(Name("MV_C_GALLOPSLOW"), 3, 0, 0);
            debugExcludeMoveTable.set(Name("MV_C_GALLOPFAST"), 4, 0, 0);
        }
        field.setNamed(0x1, 0x0, &debugExcludeMoveTable, Name("debugExcludeMove", false), 0x1958);
        fields.push(field);
        Object016c7020 &debugStayFlagsTable = debugStayFlagsNames057ccc38();
        if (debugStayFlagsTable.size() == 0) {
            debugStayFlagsTable.set(Name("EnableSpaceCheck"), 0, 0, 0);
            debugStayFlagsTable.set(Name("EnableErrorTurn"), 1, 0, 0);
            debugStayFlagsTable.set(Name("DispStandard"), 2, 0, 0);
            debugStayFlagsTable.set(Name("DispLeftSpChkVol"), 3, 0, 0);
            debugStayFlagsTable.set(Name("DispRightSpChkVol"), 4, 0, 0);
            debugStayFlagsTable.set(Name("DispNarrowLeftSpChkVol"), 5, 0, 0);
            debugStayFlagsTable.set(Name("DispNarrowRightSpChkVol"), 6, 0, 0);
            debugStayFlagsTable.set(Name("DispColumnSpChkVol"), 7, 0, 0);
        }
        field.setNamed(0x1, 0x0, &debugStayFlagsTable, Name("debugStayFlags", false), 0x195c);
        fields.push(field);
        field.set(0x4, 0x0, Name("debugCutPathFrontLen", false), noTypeName(), 0x1960);
        fields.push(field);
        field.set(0x4, 0x0, Name("debugCutPathBackLen", false), noTypeName(), 0x1964);
        fields.push(field);
        field.set(0x4, 0x0, Name("unsafeProxyYThr", false), noTypeName(), 0x1968);
        fields.push(field);
        field.set(0x0, 0x0, Name("isUnsafeProxyPos", false), noTypeName(), 0x196c);
        fields.push(field);
        field.set(0x0, 0x0, Name("availableLocatorIsNotFound", false), noTypeName(), 0x1978);
        fields.push(field);
        field.set(0x4, 0x0, Name("pathUpdateTime", false), noTypeName(), 0x6e0);
        fields.push(field);
        field.set(0x0, 0x0, Name("animChangePathUpdate", false), noTypeName(), 0x6e4);
        fields.push(field);
        field.set(0x0, 0x0, Name("pathReady", false), noTypeName(), 0x6e8);
        fields.push(field);
        field.set(0x0, 0x0, Name("isRespawn", false), noTypeName(), 0x6ec);
        fields.push(field);
        field.set(0x0, 0x0, Name("isPartsChanged", false), noTypeName(), 0x6f0);
        fields.push(field);
        field.set(0x0, 0x0, Name("isOnNavMesh", false), noTypeName(), 0x1974);
        fields.push(field);
        field.set(0xc, 0x0, Name("interestObjectAreaInfo", false), ai2AreaInformationName(), 0x6f8);
        fields.push(field);
        field.set(0x0, 0x0, Name("isAreaInfoEnable", false), noTypeName(), 0x700);
        fields.push(field);
        field.set(0xc, 0x0, Name("condorAreaSearch", false), condorAreaSearchName(), 0x708);
        fields.push(field);
        field.set(0xc, 0x10000, Name("controlModes", false), condorAi2ControlModeName(), 0x710);
        fields.push(field);
        field.set(0xa, 0x0, Name("aiModeName", false), noTypeName(), 0x72c);
        fields.push(field);
        field.set(0xa, 0x0, Name("movementModeName", false), noTypeName(), 0x730);
        fields.push(field);
        field.set(0xc, 0x0, Name("eyeControl", false), condorEyeControlName(), 0x750);
        fields.push(field);
        field.set(0xc, 0x0, Name("beakAnim", false), condorBeakColorAnimName(), 0x758);
        fields.push(field);
        field.set(0xc, 0x0, Name("tailLightControl", false), condorTailLightControlName(), 0x760);
        fields.push(field);
        Object016c7020 &approachFlagsTable = approachFlagsNames057ccdb0();
        if (approachFlagsTable.size() == 0) {
            approachFlagsTable.set(Name("IsOnGoalInVolume"), 0, 0, 0);
            approachFlagsTable.set(Name("IsOnGoalOutVolume"), 1, 0, 0);
            approachFlagsTable.set(Name("IsOnSpAP"), 2, 0, 0);
            approachFlagsTable.set(Name("IsInAdjustArea"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &approachFlagsTable, Name("approachFlags", false), 0x17ec);
        fields.push(field);
        Object016c72e0 &performLevelTable = performLevelNames057cced8();
        if (performLevelTable.size() == 0) {
            performLevelTable.add(Name("Full"), 0);
            performLevelTable.add(Name("Light"), 1);
        }
        field.setNamed(0x0, 0x0, &performLevelTable, Name("performLevel", false), 0x7c4);
        fields.push(field);
        field.set(0xc, 0x12, Name("saveData", false), condorStateName(), 0x17f0);
        fields.push(field);
        field.set(0x4, 0x12, Name("debugDPSmoothWidth", false), noTypeName(), 0x1a00);
        fields.push(field);
        field.set(0x0, 0x12, Name("debugDPSmoothDiv", false), noTypeName(), 0x1a04);
        fields.push(field);
        field.set(0x0, 0x12, Name("debugEnableDiscretePath", false), noTypeName(), 0x19f8);
        fields.push(field);
        field.set(0x0, 0x12, Name("debugAreaSearch", false), noTypeName(), 0x19fc);
        fields.push(field);
        field.set(0x0, 0x12, Name("debugSwimPrm", false), noTypeName(), 0x1a08);
        fields.push(field);
        field.set(0x7, 0x12, Name("debugSwimTrsMax", false), noTypeName(), 0x1a10);
        fields.push(field);
        field.set(0x7, 0x12, Name("debugSwimAccelRate", false), noTypeName(), 0x1a20);
        fields.push(field);
        field.set(0x7, 0x12, Name("debugSwimBrakeRate", false), noTypeName(), 0x1a30);
        fields.push(field);
        Object016c7020 &debugFlagsTable = debugFlagsNames057ccf18();
        if (debugFlagsTable.size() == 0) {
            debugFlagsTable.set(Name("HeadSpchk"), 0, 0, 0);
            debugFlagsTable.set(Name("QuickJumpSlide"), 1, 0, 0);
            debugFlagsTable.set(Name("AprReset"), 2, 0, 0);
            debugFlagsTable.set(Name("StuckEscOnly"), 3, 0, 0);
            debugFlagsTable.set(Name("ExtendSpchk"), 4, 0, 0);
            debugFlagsTable.set(Name("AprHeadSpchk"), 5, 0, 0);
            debugFlagsTable.set(Name("AprGaze"), 6, 0, 0);
            debugFlagsTable.set(Name("WallInflActGaze"), 7, 0, 0);
            debugFlagsTable.set(Name("PathAssert"), 8, 0, 0);
        }
        field.setNamed(0x1, 0x12, &debugFlagsTable, Name("debugFlags", false), 0x19f4);
        fields.push(field);
        field.set(0xc, 0x10012, Name("proxyPositionHistory", false), proxyInfoName(), 0x1980);
        fields.push(field);
        field.set(0x0, 0x0, Name("enableRegulationCheck", false), noTypeName(), 0x19f0);
        fields.push(field);
        field.set(0x4, 0x0, Name("req_slide_rot_angle", false), noTypeName(), 0x1a84);
        fields.push(field);
        field.set(0x0, 0x0, Name("do_st_suspend", false), noTypeName(), 0x1a40);
        fields.push(field);
        fields.lock.unlock();
        D_57cc6c8 = FUN_00cbb0e0(D_5945a38, condorAi2ExtName(), ai2ExtName().index, 0x1a90, &fields,
                                 0x100, FUN_002ef8b0, FUN_002efa00, 0, 0);
    }
    D_16dc090 = saved;
}
