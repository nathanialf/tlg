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
 * registry when its caller gives none (func_009f43e0.cpp, leaf_009b6a50.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_009b64b0(void *, const Name &name);
void FUN_009b6a50(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of BirdHeadPivotSet */
extern Type00503fb0 *D_5822430; /* derived name */

/* derived names: guarded name statics (0x5823290 (guard 0x5823288), 0x57c9dc8 (guard 0x57c9dc0), 0x5821f20 (guard 0x5821f18)), each registered with Name's destructor 0x1331800 */
inline const Name &birdHeadPivotName() /* derived name */
{
    static Name D_5823290("BirdHeadPivot", false);
    return D_5823290;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &birdHeadPivotSetName() /* derived name */
{
    static Name D_5821f20("BirdHeadPivotSet", false);
    return D_5821f20;
}

/* derived names: the named values of "forceParentCheck": guarded static tables (0x58232a0, guard 0x5823298, vtable 0x16c72e0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c72e0 &forceParentCheckNames058232a0() /* derived name */
{
    static Object016c72e0 D_58232a0;
    return D_58232a0;
}

/* derived names: the registration of the class "BirdHeadPivotSet" under "Object" (0x1d0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "pivots_top" at +0x28 (kind 0xc, flags 0x10000); "pivots_top_center" at +0x40 (kind 0xc, flags
 * 0x10000); "pivots_center" at +0x58 (kind 0xc, flags 0x10000); "pivots_center_bottom" at +0x70
 * (kind 0xc, flags 0x10000); "pivots_bottom" at +0x88 (kind 0xc, flags 0x10000); "pitchBorder" at
 * +0xa0 (kind 0x4, flags 0x10000); "cond" at +0xb8 (kind 0xa, flags 0x10000); "label" at +0xd0
 * (kind 0xa); "limitRange" at +0xd4 (kind 0x5); "limitRatio" at +0xdc (kind 0x4); "ofsPos" at +0xe0
 * (kind 0x7); "ofsRot" at +0xf0 (kind 0x7); "rootInterpPos" at +0x100 (kind 0x7); "rootInterpRot"
 * at +0x110 (kind 0x7); "pivotSlideRadius" at +0x120 (kind 0x4); "escapePivotName" at +0x124 (kind
 * 0xa); "neckSupportAdjust" at +0x128 (kind 0x0); "neckSupportEscape" at +0x12c (kind 0x0);
 * "neckSupportPeep" at +0x130 (kind 0x0); "neckSupportDiversion" at +0x134 (kind 0x0);
 * "neckSupportBHNSInterp" at +0x138 (kind 0x0); "neckSupportTurnSideCheck" at +0x13c (kind 0x0);
 * "neckSupportForbidWalkFast" at +0x140 (kind 0x0); "neckSupportForbidWalk" at +0x144 (kind 0x0);
 * "neckSupportTurnSpeedBiasEnable" at +0x148 (kind 0x0); "neckSupportTurnSpeedBias" at +0x14c (kind
 * 0x4); "neckSupportExcludeRightPivot" at +0x150 (kind 0x0); "neckSupportExcludeLeftPivot" at
 * +0x154 (kind 0x0); "neckSupportPoseLimitAngle" at +0x158 (kind 0x4);
 * "neckSupportPoseLimitAngleMove" at +0x15c (kind 0x4); "neckSupportTargetPivotInterpolationSpeed"
 * at +0x160 (kind 0x4); "neckSupportEscapeHeadDown" at +0x164 (kind 0x0);
 * "neckSupportEscapeHeadDownLimitUp" at +0x168 (kind 0x4); "neckSupportEscapeHeadDownLimitDown" at
 * +0x16c (kind 0x4); "neckSupportNormalEscapePivotOnly" at +0x170 (kind 0x0); "nsCeilHeightCheck"
 * at +0x174 (kind 0x0); "nsNeckSpeedMin" at +0x178 (kind 0x4); "nsNeckSpeeddMax" at +0x17c (kind
 * 0x4); "nsNeckAccelarationTime" at +0x180 (kind 0x4); "nsNeckSpeedMinMove" at +0x184 (kind 0x4);
 * "nsNeckSpeeddMaxMove" at +0x188 (kind 0x4); "nsNeckAccelarationTimeMove" at +0x18c (kind 0x4);
 * "nsHeadSpeed" at +0x190 (kind 0x4); "nsHeadSpeedMove" at +0x194 (kind 0x4); "nsPivotCheckScale"
 * at +0x1a0 (kind 0x7); "nsPivotCheckInterpScale" at +0x1b0 (kind 0x7); "neckBoneLenMin" at +0x1c0
 * (kind 0x4); "neckBoneLenMax" at +0x1c4 (kind 0x4); "forceParentCheck" at +0x1c8 (kind 0x0, on the
 * table forceParentCheckNames); then the registry's entry (0x9bb770) */
void FUN_009b6a60()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5822430) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10000, Name("pivots_top", false), birdHeadPivotName(), 0x28);
        fields.push(field);
        field.set(0xc, 0x10000, Name("pivots_top_center", false), birdHeadPivotName(), 0x40);
        fields.push(field);
        field.set(0xc, 0x10000, Name("pivots_center", false), birdHeadPivotName(), 0x58);
        fields.push(field);
        field.set(0xc, 0x10000, Name("pivots_center_bottom", false), birdHeadPivotName(), 0x70);
        fields.push(field);
        field.set(0xc, 0x10000, Name("pivots_bottom", false), birdHeadPivotName(), 0x88);
        fields.push(field);
        field.set(0x4, 0x10000, Name("pitchBorder", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0xa, 0x10000, Name("cond", false), noTypeName(), 0xb8);
        fields.push(field);
        field.set(0xa, 0x0, Name("label", false), noTypeName(), 0xd0);
        fields.push(field);
        field.set(0x5, 0x0, Name("limitRange", false), noTypeName(), 0xd4);
        fields.push(field);
        field.set(0x4, 0x0, Name("limitRatio", false), noTypeName(), 0xdc);
        fields.push(field);
        field.set(0x7, 0x0, Name("ofsPos", false), noTypeName(), 0xe0);
        fields.push(field);
        field.set(0x7, 0x0, Name("ofsRot", false), noTypeName(), 0xf0);
        fields.push(field);
        field.set(0x7, 0x0, Name("rootInterpPos", false), noTypeName(), 0x100);
        fields.push(field);
        field.set(0x7, 0x0, Name("rootInterpRot", false), noTypeName(), 0x110);
        fields.push(field);
        field.set(0x4, 0x0, Name("pivotSlideRadius", false), noTypeName(), 0x120);
        fields.push(field);
        field.set(0xa, 0x0, Name("escapePivotName", false), noTypeName(), 0x124);
        fields.push(field);
        field.set(0x0, 0x0, Name("neckSupportAdjust", false), noTypeName(), 0x128);
        fields.push(field);
        field.set(0x0, 0x0, Name("neckSupportEscape", false), noTypeName(), 0x12c);
        fields.push(field);
        field.set(0x0, 0x0, Name("neckSupportPeep", false), noTypeName(), 0x130);
        fields.push(field);
        field.set(0x0, 0x0, Name("neckSupportDiversion", false), noTypeName(), 0x134);
        fields.push(field);
        field.set(0x0, 0x0, Name("neckSupportBHNSInterp", false), noTypeName(), 0x138);
        fields.push(field);
        field.set(0x0, 0x0, Name("neckSupportTurnSideCheck", false), noTypeName(), 0x13c);
        fields.push(field);
        field.set(0x0, 0x0, Name("neckSupportForbidWalkFast", false), noTypeName(), 0x140);
        fields.push(field);
        field.set(0x0, 0x0, Name("neckSupportForbidWalk", false), noTypeName(), 0x144);
        fields.push(field);
        field.set(0x0, 0x0, Name("neckSupportTurnSpeedBiasEnable", false), noTypeName(), 0x148);
        fields.push(field);
        field.set(0x4, 0x0, Name("neckSupportTurnSpeedBias", false), noTypeName(), 0x14c);
        fields.push(field);
        field.set(0x0, 0x0, Name("neckSupportExcludeRightPivot", false), noTypeName(), 0x150);
        fields.push(field);
        field.set(0x0, 0x0, Name("neckSupportExcludeLeftPivot", false), noTypeName(), 0x154);
        fields.push(field);
        field.set(0x4, 0x0, Name("neckSupportPoseLimitAngle", false), noTypeName(), 0x158);
        fields.push(field);
        field.set(0x4, 0x0, Name("neckSupportPoseLimitAngleMove", false), noTypeName(), 0x15c);
        fields.push(field);
        field.set(0x4, 0x0, Name("neckSupportTargetPivotInterpolationSpeed", false), noTypeName(),
                  0x160);
        fields.push(field);
        field.set(0x0, 0x0, Name("neckSupportEscapeHeadDown", false), noTypeName(), 0x164);
        fields.push(field);
        field.set(0x4, 0x0, Name("neckSupportEscapeHeadDownLimitUp", false), noTypeName(), 0x168);
        fields.push(field);
        field.set(0x4, 0x0, Name("neckSupportEscapeHeadDownLimitDown", false), noTypeName(), 0x16c);
        fields.push(field);
        field.set(0x0, 0x0, Name("neckSupportNormalEscapePivotOnly", false), noTypeName(), 0x170);
        fields.push(field);
        field.set(0x0, 0x0, Name("nsCeilHeightCheck", false), noTypeName(), 0x174);
        fields.push(field);
        field.set(0x4, 0x0, Name("nsNeckSpeedMin", false), noTypeName(), 0x178);
        fields.push(field);
        field.set(0x4, 0x0, Name("nsNeckSpeeddMax", false), noTypeName(), 0x17c);
        fields.push(field);
        field.set(0x4, 0x0, Name("nsNeckAccelarationTime", false), noTypeName(), 0x180);
        fields.push(field);
        field.set(0x4, 0x0, Name("nsNeckSpeedMinMove", false), noTypeName(), 0x184);
        fields.push(field);
        field.set(0x4, 0x0, Name("nsNeckSpeeddMaxMove", false), noTypeName(), 0x188);
        fields.push(field);
        field.set(0x4, 0x0, Name("nsNeckAccelarationTimeMove", false), noTypeName(), 0x18c);
        fields.push(field);
        field.set(0x4, 0x0, Name("nsHeadSpeed", false), noTypeName(), 0x190);
        fields.push(field);
        field.set(0x4, 0x0, Name("nsHeadSpeedMove", false), noTypeName(), 0x194);
        fields.push(field);
        field.set(0x7, 0x0, Name("nsPivotCheckScale", false), noTypeName(), 0x1a0);
        fields.push(field);
        field.set(0x7, 0x0, Name("nsPivotCheckInterpScale", false), noTypeName(), 0x1b0);
        fields.push(field);
        field.set(0x4, 0x0, Name("neckBoneLenMin", false), noTypeName(), 0x1c0);
        fields.push(field);
        field.set(0x4, 0x0, Name("neckBoneLenMax", false), noTypeName(), 0x1c4);
        fields.push(field);
        Object016c72e0 &forceParentCheckTable = forceParentCheckNames058232a0();
        if (forceParentCheckTable.size() == 0) {
            forceParentCheckTable.add(Name("Disable"), 0);
            forceParentCheckTable.add(Name("Enable"), 1);
        }
        field.setNamed(0x0, 0x0, &forceParentCheckTable, Name("forceParentCheck", false), 0x1c8);
        fields.push(field);
        fields.lock.unlock();
        D_5822430 = FUN_00cbb0e0(D_5945a38, birdHeadPivotSetName(), D_5949950[0].index, 0x1d0,
                                 &fields, 0x100, FUN_009b64b0, FUN_009b6a50, 0, 0);
    }
    D_16dc090 = saved;
}
