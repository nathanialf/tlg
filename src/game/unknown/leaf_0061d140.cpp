/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_0061cee0.cpp, leaf_0061d130.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_0061cee0(void *, const Name &name);
void FUN_0061d130(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of GameCameraCommonParam */
extern Type00503fb0 *D_580f6a8; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x580f918 (guard 0x580f910)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &gameCameraCommonParamName() /* derived name */
{
    static Name D_580f918("GameCameraCommonParam", false);
    return D_580f918;
}

/* derived names: the named bits of "flags", "invalidFlags": guarded static slot tables (0x580f6c8, guard 0x580f6c0; 0x580f7f0, guard 0x580f7e8; vtable 0x16c7020, the
 * destructor 0x1331ee0 registered with __cxa_atexit) */
inline Object016c7020 &flagsNames0580f6c8() /* derived name */
{
    static Object016c7020 D_580f6c8;
    return D_580f6c8;
}

inline Object016c7020 &invalidFlagsNames0580f7f0() /* derived name */
{
    static Object016c7020 D_580f7f0;
    return D_580f7f0;
}

/* derived names: the registration of the class "GameCameraCommonParam" under "Object" (0x138 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "flags" at +0x24 (kind 0x1, on the table flagsNames); "invalidFlags" at +0x28 (kind 0x1, on the
 * table invalidFlagsNames); "keyMaxAngleDeg" at +0x2c (kind 0x4); "keyMinAngleDeg" at +0x30 (kind
 * 0x4); "keyLimitMarginDeg" at +0x34 (kind 0x4); "keyRotateInterp" at +0x38 (kind 0x4);
 * "keyRotateInertiaInterp" at +0x3c (kind 0x4); "keyRotateBorderPitchDeg" at +0x40 (kind 0x4);
 * "keyRotateLimitPitchDeg" at +0x44 (kind 0x4); "keyNeutralRange" at +0x48 (kind 0x4);
 * "keyNeutralTime" at +0x4c (kind 0x4); "keyNeutralToActiveTime" at +0x50 (kind 0x4);
 * "rodPitchUpAgainstCamBaseDeg" at +0x54 (kind 0x4); "rodPitchUpAgainstCamRangeDeg" at +0x58 (kind
 * 0x4); "rodPitchUpAgainstCamStr" at +0x5c (kind 0x4); "rodLengthExtendRestartTime" at +0x60 (kind
 * 0x4); "rodLengthScale" at +0x64 (kind 0x4); "rodYawFadeRangeDeg" at +0x68 (kind 0x4);
 * "rodApproachHeadRange" at +0x6c (kind 0x5); "gazeOfsBorderDeg" at +0x74 (kind 0x4);
 * "gazeAngleLimitDeg" at +0x78 (kind 0x4); "trackingSpaceRayNum" at +0x7c (kind 0x1);
 * "trackingSpaceRadius" at +0x80 (kind 0x4); "trackingSpaceRotCycle" at +0x84 (kind 0x5);
 * "trackingSpaceAngleRange" at +0x8c (kind 0x5); "trackingSpaceDangerTime" at +0x94 (kind 0x4);
 * "cdiWarpThreshold" at +0x98 (kind 0x4); "cdiPosOmega" at +0x9c (kind 0x4); "cdiRotOmega" at +0xa0
 * (kind 0x4); "cdiRotTargetDist" at +0xa4 (kind 0x4); "backNarrowSphereRadius" at +0xa8 (kind 0x4);
 * "backNarrowSphereDist" at +0xac (kind 0x4); "backNarrowInputDeniedTimer" at +0xb0 (kind 0x4);
 * "camGapWidth" at +0xb4 (kind 0x4); "camDistBorder" at +0xb8 (kind 0x4); "camSideRangeDeg" at
 * +0xbc (kind 0x4); "camSphereRadius" at +0xc0 (kind 0x4); "camCondorSphereRadius" at +0xc4 (kind
 * 0x4); "camCondorSphereAddSpace" at +0xc8 (kind 0x4); "camSoldierSphereRadius" at +0xcc (kind
 * 0x4); "camRagdollSphereRadius" at +0xd0 (kind 0x4); "camNarrowJudgeDepth" at +0xd4 (kind 0x4);
 * "camNarrowWaitTime" at +0xd8 (kind 0x4); "autoAvoidSphereRadius" at +0xdc (kind 0x4);
 * "autoAvoidCondorSphereRadius" at +0xe0 (kind 0x4); "moveVecValidLength" at +0xe4 (kind 0x4);
 * "warpFadeTime" at +0xe8 (kind 0x4); "warpFadeMinDist" at +0xec (kind 0x4); "shakeMinRodLength" at
 * +0xf0 (kind 0x4); "shakeMaxRodLength" at +0xf4 (kind 0x4); "frontSwitchBorderDeg" at +0xf8 (kind
 * 0x4); "heightAboveWater" at +0xfc (kind 0x4); "sensorAvoidBoyRadius" at +0x100 (kind 0x4);
 * "sensorAvoidBoyCheckScale" at +0x104 (kind 0x4); "sensorAvoidChkPosRatio" at +0x108 (kind 0x4);
 * "fallLongTime" at +0x10c (kind 0x4); "cdiResetDist" at +0x110 (kind 0x4); "penetrateDelta" at
 * +0x114 (kind 0x4); "tricoVisibleJoint" at +0x118 (kind 0xa, flags 0x10000);
 * "tricoVisibleNearDist" at +0x130 (kind 0x4); then the registry's entry (0x622f63) */
// NONMATCHING: module only: 5011/5014 in the wide mini with leaf_00d0c810.cpp, 24514 bytes as the base: the
// family's post-RA residual (the record's names zero store after `mov r13d, 1`)
void FUN_0061d140()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_580f6a8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames0580f6c8();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("CalcHeadOfsY"), 0, 0, 0);
            flagsTable.set(Name("UseOutputCDI"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x24);
        fields.push(field);
        Object016c7020 &invalidFlagsTable = invalidFlagsNames0580f7f0();
        if (invalidFlagsTable.size() == 0)
            invalidFlagsTable.set(Name("Fade"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &invalidFlagsTable, Name("invalidFlags", false), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("keyMaxAngleDeg", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("keyMinAngleDeg", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("keyLimitMarginDeg", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("keyRotateInterp", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("keyRotateInertiaInterp", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x4, 0x0, Name("keyRotateBorderPitchDeg", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("keyRotateLimitPitchDeg", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x4, 0x0, Name("keyNeutralRange", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x4, 0x0, Name("keyNeutralTime", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x4, 0x0, Name("keyNeutralToActiveTime", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x4, 0x0, Name("rodPitchUpAgainstCamBaseDeg", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x4, 0x0, Name("rodPitchUpAgainstCamRangeDeg", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x4, 0x0, Name("rodPitchUpAgainstCamStr", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0x4, 0x0, Name("rodLengthExtendRestartTime", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("rodLengthScale", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0x4, 0x0, Name("rodYawFadeRangeDeg", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x5, 0x0, Name("rodApproachHeadRange", false), noTypeName(), 0x6c);
        fields.push(field);
        field.set(0x4, 0x0, Name("gazeOfsBorderDeg", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x4, 0x0, Name("gazeAngleLimitDeg", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x1, 0x0, Name("trackingSpaceRayNum", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x4, 0x0, Name("trackingSpaceRadius", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x5, 0x0, Name("trackingSpaceRotCycle", false), noTypeName(), 0x84);
        fields.push(field);
        field.set(0x5, 0x0, Name("trackingSpaceAngleRange", false), noTypeName(), 0x8c);
        fields.push(field);
        field.set(0x4, 0x0, Name("trackingSpaceDangerTime", false), noTypeName(), 0x94);
        fields.push(field);
        field.set(0x4, 0x0, Name("cdiWarpThreshold", false), noTypeName(), 0x98);
        fields.push(field);
        field.set(0x4, 0x0, Name("cdiPosOmega", false), noTypeName(), 0x9c);
        fields.push(field);
        field.set(0x4, 0x0, Name("cdiRotOmega", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x4, 0x0, Name("cdiRotTargetDist", false), noTypeName(), 0xa4);
        fields.push(field);
        field.set(0x4, 0x0, Name("backNarrowSphereRadius", false), noTypeName(), 0xa8);
        fields.push(field);
        field.set(0x4, 0x0, Name("backNarrowSphereDist", false), noTypeName(), 0xac);
        fields.push(field);
        field.set(0x4, 0x0, Name("backNarrowInputDeniedTimer", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x4, 0x0, Name("camGapWidth", false), noTypeName(), 0xb4);
        fields.push(field);
        field.set(0x4, 0x0, Name("camDistBorder", false), noTypeName(), 0xb8);
        fields.push(field);
        field.set(0x4, 0x0, Name("camSideRangeDeg", false), noTypeName(), 0xbc);
        fields.push(field);
        field.set(0x4, 0x0, Name("camSphereRadius", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0x4, 0x0, Name("camCondorSphereRadius", false), noTypeName(), 0xc4);
        fields.push(field);
        field.set(0x4, 0x0, Name("camCondorSphereAddSpace", false), noTypeName(), 0xc8);
        fields.push(field);
        field.set(0x4, 0x0, Name("camSoldierSphereRadius", false), noTypeName(), 0xcc);
        fields.push(field);
        field.set(0x4, 0x0, Name("camRagdollSphereRadius", false), noTypeName(), 0xd0);
        fields.push(field);
        field.set(0x4, 0x0, Name("camNarrowJudgeDepth", false), noTypeName(), 0xd4);
        fields.push(field);
        field.set(0x4, 0x0, Name("camNarrowWaitTime", false), noTypeName(), 0xd8);
        fields.push(field);
        field.set(0x4, 0x0, Name("autoAvoidSphereRadius", false), noTypeName(), 0xdc);
        fields.push(field);
        field.set(0x4, 0x0, Name("autoAvoidCondorSphereRadius", false), noTypeName(), 0xe0);
        fields.push(field);
        field.set(0x4, 0x0, Name("moveVecValidLength", false), noTypeName(), 0xe4);
        fields.push(field);
        field.set(0x4, 0x0, Name("warpFadeTime", false), noTypeName(), 0xe8);
        fields.push(field);
        field.set(0x4, 0x0, Name("warpFadeMinDist", false), noTypeName(), 0xec);
        fields.push(field);
        field.set(0x4, 0x0, Name("shakeMinRodLength", false), noTypeName(), 0xf0);
        fields.push(field);
        field.set(0x4, 0x0, Name("shakeMaxRodLength", false), noTypeName(), 0xf4);
        fields.push(field);
        field.set(0x4, 0x0, Name("frontSwitchBorderDeg", false), noTypeName(), 0xf8);
        fields.push(field);
        field.set(0x4, 0x0, Name("heightAboveWater", false), noTypeName(), 0xfc);
        fields.push(field);
        field.set(0x4, 0x0, Name("sensorAvoidBoyRadius", false), noTypeName(), 0x100);
        fields.push(field);
        field.set(0x4, 0x0, Name("sensorAvoidBoyCheckScale", false), noTypeName(), 0x104);
        fields.push(field);
        field.set(0x4, 0x0, Name("sensorAvoidChkPosRatio", false), noTypeName(), 0x108);
        fields.push(field);
        field.set(0x4, 0x0, Name("fallLongTime", false), noTypeName(), 0x10c);
        fields.push(field);
        field.set(0x4, 0x0, Name("cdiResetDist", false), noTypeName(), 0x110);
        fields.push(field);
        field.set(0x4, 0x0, Name("penetrateDelta", false), noTypeName(), 0x114);
        fields.push(field);
        field.set(0xa, 0x10000, Name("tricoVisibleJoint", false), noTypeName(), 0x118);
        fields.push(field);
        field.set(0x4, 0x0, Name("tricoVisibleNearDist", false), noTypeName(), 0x130);
        fields.push(field);
        fields.lock.unlock();
        D_580f6a8 = FUN_00cbb0e0(D_5945a38, gameCameraCommonParamName(), D_5949950[0].index, 0x138,
                                 &fields, 0x100, FUN_0061cee0, FUN_0061d130, 0, 0);
    }
    D_16dc090 = saved;
}
