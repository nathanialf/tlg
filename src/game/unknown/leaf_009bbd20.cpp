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
 * registry (leaf_009bbab0.cpp, leaf_009bbd10.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_009bbab0(void *, const Name &name);
void FUN_009bbd10(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of BirdHeadBaseParam */
extern Type00503fb0 *D_5822440;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5823530 (guard 0x5823528)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &birdHeadBaseParamName() /* derived name */
{
    static Name D_5823530("BirdHeadBaseParam", false);
    return D_5823530;
}

/* derived names: the named values of "ctrlFlags", "command": guarded static tables (0x58232e0, guard 0x58232d8, vtable 0x16c7020; 0x5823408, guard 0x5823400, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &ctrlFlagsNames058232e0() /* derived name */
{
    static Object016c7020 D_58232e0;
    return D_58232e0;
}

inline Object016c7020 &commandNames05823408() /* derived name */
{
    static Object016c7020 D_5823408;
    return D_5823408;
}

/* derived names: the registration of the class "BirdHeadBaseParam" under "Object", the first of the names at 0x5949950 (0x1b0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "ctrlFlags" at +0x24 (kind 0x1, flags 0x0, on the table ctrlFlagsNames); "command" at +0x28 (kind 0x1, flags 0x0, on the table commandNames); "neckBoneLenMin" at +0x2c (kind 0x4, flags 0x0); "neckBoneLenMax" at +0x30 (kind 0x4, flags 0x0); "neckBoneLength" at +0x34 (kind 0x4, flags 0x0); "headToNeckAngle" at +0x38 (kind 0x4, flags 0x0); "mngrRootInterpVel" at +0x60 (kind 0x7, flags 0x0); "mngrRootInterpPos" at +0x40 (kind 0x7, flags 0x0); "mngrRootInterpRot" at +0x50 (kind 0x7, flags 0x0); "rootSusMoveBorder" at +0x70 (kind 0x4, flags 0x0); "rootSusByBend" at +0x74 (kind 0x5, flags 0x0); "rootSusByFreeMove" at +0x7c (kind 0x5, flags 0x0); "parentValidTime" at +0x84 (kind 0x4, flags 0x0); "parentValidRatio" at +0x88 (kind 0x4, flags 0x0); "parentRadiusMin" at +0x8c (kind 0x4, flags 0x0); "parentRadiusMax" at +0x90 (kind 0x4, flags 0x0); "parentRadiusNeck" at +0x94 (kind 0x5, flags 0x0); "parentRadiusHead" at +0x9c (kind 0x5, flags 0x0); "parentOfs" at +0xb0 (kind 0x7, flags 0x0); "peepFrontYaw" at +0xc0 (kind 0x4, flags 0x0); "peepUpYaw" at +0xc4 (kind 0x4, flags 0x0); "peepDownYaw" at +0xc8 (kind 0x4, flags 0x0); "peepAddYaw" at +0xcc (kind 0x4, flags 0x0); "peepUpPitch" at +0xd0 (kind 0x4, flags 0x0); "peepDownPitch" at +0xd4 (kind 0x4, flags 0x0); "peepPitchMoveAmp" at +0xd8 (kind 0x4, flags 0x0); "peepPitchMoveFric" at +0xdc (kind 0x4, flags 0x0); "peepPitchMoveMaxVel" at +0xe0 (kind 0x4, flags 0x0); "peepYawMoveAmp" at +0xe4 (kind 0x4, flags 0x0); "peepYawMoveFric" at +0xe8 (kind 0x4, flags 0x0); "peepYawMoveMaxVel" at +0xec (kind 0x4, flags 0x0); "peepTargetDistMin" at +0xf0 (kind 0x4, flags 0x0); "peepHeadRotMaxVel" at +0x100 (kind 0x7, flags 0x0); "peepTargetNearAngle" at +0x110 (kind 0x4, flags 0x0); "peepTargetNearDist" at +0x114 (kind 0x4, flags 0x0); "peepTargetNearMin" at +0x118 (kind 0x4, flags 0x0); "peepTargetNearOfs" at +0x11c (kind 0x4, flags 0x0); "peepTargetNearHeadRotMaxVel" at +0x120 (kind 0x4, flags 0x0); "projValidRange" at +0x124 (kind 0x4, flags 0x0); "projCoeffMax" at +0x128 (kind 0x4, flags 0x0); "projCoeffNeck" at +0x12c (kind 0x6, flags 0x0); "projCoeffNeckPow" at +0x138 (kind 0x6, flags 0x0); "projOfsNeckDistXZ" at +0x144 (kind 0x4, flags 0x0); "projCoeffHead" at +0x148 (kind 0x4, flags 0x0); "projCoeffHeadPow" at +0x14c (kind 0x4, flags 0x0); "pivotNeckLengthRange" at +0x150 (kind 0x5, flags 0x0); "pivotHeadFollowRange" at +0x158 (kind 0x5, flags 0x0); "pivotHeadFollowBrakeAmp" at +0x160 (kind 0x4, flags 0x0); "pivotHeadFollowBrakeMin" at +0x164 (kind 0x4, flags 0x0); "pivotIntensity" at +0x168 (kind 0x4, flags 0x0); "pivotSetInterp" at +0x16c (kind 0x4, flags 0x0); "pivotMoveAmp" at +0x170 (kind 0x4, flags 0x0); "pivotMoveFric" at +0x174 (kind 0x4, flags 0x0); "headOfsCorePitch" at +0x178 (kind 0x4, flags 0x0); "headOfsFadePitch" at +0x17c (kind 0x4, flags 0x0); "blendRatioNeck" at +0x180 (kind 0x4, flags 0x0); "blendRatioHead" at +0x184 (kind 0x4, flags 0x0); "blendBaseRatioAmp" at +0x188 (kind 0x4, flags 0x0); "blendBaseRatioFric" at +0x18c (kind 0x4, flags 0x0); "avoidNeckMoveSpeed" at +0x190 (kind 0x4, flags 0x0); "avoidHeadRotSpeed" at +0x194 (kind 0x4, flags 0x0); "nsTargetInterpolation" at +0x198 (kind 0x0, flags 0x0); "nsTargetInterpolationSpeed" at +0x19c (kind 0x4, flags 0x0); "nsTargetInterpolationSpeedMove" at +0x1a0 (kind 0x4, flags 0x0); "owYawLimit" at +0x1a4 (kind 0x4, flags 0x2); then the registry's entry (0x9c2969) */
void FUN_009bbd20()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5822440) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &ctrlFlagsTable = ctrlFlagsNames058232e0();
        if (ctrlFlagsTable.size() == 0) {
            ctrlFlagsTable.set(Name("Valid"), 0, 0, 0);
            ctrlFlagsTable.set(Name("AvoidNear"), 1, 0, 0);
            ctrlFlagsTable.set(Name("KeepRootStable"), 2, 0, 0);
            ctrlFlagsTable.set(Name("HorizontalRoot"), 3, 0, 0);
            ctrlFlagsTable.set(Name("SlideByDistance"), 4, 0, 0);
            ctrlFlagsTable.set(Name("NeckSupport"), 5, 0, 0);
            ctrlFlagsTable.set(Name("HeadFollow"), 6, 0, 0);
            ctrlFlagsTable.set(Name("NearTargetFrontize"), 7, 0, 0);
            ctrlFlagsTable.set(Name("BirdHeadAvoidWall"), 8, 0, 0);
            ctrlFlagsTable.set(Name("InterpPivotSet"), 9, 0, 0);
            ctrlFlagsTable.set(Name("DivideLimit"), 10, 0, 0);
            ctrlFlagsTable.set(Name("ProjTarget"), 11, 0, 0);
            ctrlFlagsTable.set(Name("ProjSlide"), 12, 0, 0);
            ctrlFlagsTable.set(Name("ProjNeckSupport"), 13, 0, 0);
        }
        field.setNamed(0x1, 0x0, &ctrlFlagsTable, Name("ctrlFlags", false), 0x24);
        fields.push(field);
        Object016c7020 &commandTable = commandNames05823408();
        if (commandTable.size() == 0) {
            commandTable.set(Name("Reset"), 0, 0, 0);
            commandTable.set(Name("LockNeck"), 1, 0, 0);
            commandTable.set(Name("OwYawLimit"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &commandTable, Name("command", false), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("neckBoneLenMin", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("neckBoneLenMax", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("neckBoneLength", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("headToNeckAngle", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x7, 0x0, Name("mngrRootInterpVel", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x7, 0x0, Name("mngrRootInterpPos", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x7, 0x0, Name("mngrRootInterpRot", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x4, 0x0, Name("rootSusMoveBorder", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x5, 0x0, Name("rootSusByBend", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x5, 0x0, Name("rootSusByFreeMove", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x4, 0x0, Name("parentValidTime", false), noTypeName(), 0x84);
        fields.push(field);
        field.set(0x4, 0x0, Name("parentValidRatio", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0x4, 0x0, Name("parentRadiusMin", false), noTypeName(), 0x8c);
        fields.push(field);
        field.set(0x4, 0x0, Name("parentRadiusMax", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x5, 0x0, Name("parentRadiusNeck", false), noTypeName(), 0x94);
        fields.push(field);
        field.set(0x5, 0x0, Name("parentRadiusHead", false), noTypeName(), 0x9c);
        fields.push(field);
        field.set(0x7, 0x0, Name("parentOfs", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x4, 0x0, Name("peepFrontYaw", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0x4, 0x0, Name("peepUpYaw", false), noTypeName(), 0xc4);
        fields.push(field);
        field.set(0x4, 0x0, Name("peepDownYaw", false), noTypeName(), 0xc8);
        fields.push(field);
        field.set(0x4, 0x0, Name("peepAddYaw", false), noTypeName(), 0xcc);
        fields.push(field);
        field.set(0x4, 0x0, Name("peepUpPitch", false), noTypeName(), 0xd0);
        fields.push(field);
        field.set(0x4, 0x0, Name("peepDownPitch", false), noTypeName(), 0xd4);
        fields.push(field);
        field.set(0x4, 0x0, Name("peepPitchMoveAmp", false), noTypeName(), 0xd8);
        fields.push(field);
        field.set(0x4, 0x0, Name("peepPitchMoveFric", false), noTypeName(), 0xdc);
        fields.push(field);
        field.set(0x4, 0x0, Name("peepPitchMoveMaxVel", false), noTypeName(), 0xe0);
        fields.push(field);
        field.set(0x4, 0x0, Name("peepYawMoveAmp", false), noTypeName(), 0xe4);
        fields.push(field);
        field.set(0x4, 0x0, Name("peepYawMoveFric", false), noTypeName(), 0xe8);
        fields.push(field);
        field.set(0x4, 0x0, Name("peepYawMoveMaxVel", false), noTypeName(), 0xec);
        fields.push(field);
        field.set(0x4, 0x0, Name("peepTargetDistMin", false), noTypeName(), 0xf0);
        fields.push(field);
        field.set(0x7, 0x0, Name("peepHeadRotMaxVel", false), noTypeName(), 0x100);
        fields.push(field);
        field.set(0x4, 0x0, Name("peepTargetNearAngle", false), noTypeName(), 0x110);
        fields.push(field);
        field.set(0x4, 0x0, Name("peepTargetNearDist", false), noTypeName(), 0x114);
        fields.push(field);
        field.set(0x4, 0x0, Name("peepTargetNearMin", false), noTypeName(), 0x118);
        fields.push(field);
        field.set(0x4, 0x0, Name("peepTargetNearOfs", false), noTypeName(), 0x11c);
        fields.push(field);
        field.set(0x4, 0x0, Name("peepTargetNearHeadRotMaxVel", false), noTypeName(), 0x120);
        fields.push(field);
        field.set(0x4, 0x0, Name("projValidRange", false), noTypeName(), 0x124);
        fields.push(field);
        field.set(0x4, 0x0, Name("projCoeffMax", false), noTypeName(), 0x128);
        fields.push(field);
        field.set(0x6, 0x0, Name("projCoeffNeck", false), noTypeName(), 0x12c);
        fields.push(field);
        field.set(0x6, 0x0, Name("projCoeffNeckPow", false), noTypeName(), 0x138);
        fields.push(field);
        field.set(0x4, 0x0, Name("projOfsNeckDistXZ", false), noTypeName(), 0x144);
        fields.push(field);
        field.set(0x4, 0x0, Name("projCoeffHead", false), noTypeName(), 0x148);
        fields.push(field);
        field.set(0x4, 0x0, Name("projCoeffHeadPow", false), noTypeName(), 0x14c);
        fields.push(field);
        field.set(0x5, 0x0, Name("pivotNeckLengthRange", false), noTypeName(), 0x150);
        fields.push(field);
        field.set(0x5, 0x0, Name("pivotHeadFollowRange", false), noTypeName(), 0x158);
        fields.push(field);
        field.set(0x4, 0x0, Name("pivotHeadFollowBrakeAmp", false), noTypeName(), 0x160);
        fields.push(field);
        field.set(0x4, 0x0, Name("pivotHeadFollowBrakeMin", false), noTypeName(), 0x164);
        fields.push(field);
        field.set(0x4, 0x0, Name("pivotIntensity", false), noTypeName(), 0x168);
        fields.push(field);
        field.set(0x4, 0x0, Name("pivotSetInterp", false), noTypeName(), 0x16c);
        fields.push(field);
        field.set(0x4, 0x0, Name("pivotMoveAmp", false), noTypeName(), 0x170);
        fields.push(field);
        field.set(0x4, 0x0, Name("pivotMoveFric", false), noTypeName(), 0x174);
        fields.push(field);
        field.set(0x4, 0x0, Name("headOfsCorePitch", false), noTypeName(), 0x178);
        fields.push(field);
        field.set(0x4, 0x0, Name("headOfsFadePitch", false), noTypeName(), 0x17c);
        fields.push(field);
        field.set(0x4, 0x0, Name("blendRatioNeck", false), noTypeName(), 0x180);
        fields.push(field);
        field.set(0x4, 0x0, Name("blendRatioHead", false), noTypeName(), 0x184);
        fields.push(field);
        field.set(0x4, 0x0, Name("blendBaseRatioAmp", false), noTypeName(), 0x188);
        fields.push(field);
        field.set(0x4, 0x0, Name("blendBaseRatioFric", false), noTypeName(), 0x18c);
        fields.push(field);
        field.set(0x4, 0x0, Name("avoidNeckMoveSpeed", false), noTypeName(), 0x190);
        fields.push(field);
        field.set(0x4, 0x0, Name("avoidHeadRotSpeed", false), noTypeName(), 0x194);
        fields.push(field);
        field.set(0x0, 0x0, Name("nsTargetInterpolation", false), noTypeName(), 0x198);
        fields.push(field);
        field.set(0x4, 0x0, Name("nsTargetInterpolationSpeed", false), noTypeName(), 0x19c);
        fields.push(field);
        field.set(0x4, 0x0, Name("nsTargetInterpolationSpeedMove", false), noTypeName(), 0x1a0);
        fields.push(field);
        field.set(0x4, 0x2, Name("owYawLimit", false), noTypeName(), 0x1a4);
        fields.push(field);
        fields.lock.unlock();
        D_5822440 = FUN_00cbb0e0(D_5945a38, birdHeadBaseParamName(), D_5949950[0].index, 0x1b0,
                                 &fields, 0x100, FUN_009bbab0, FUN_009bbd10, 0, 0);
    }
    D_16dc090 = saved;
}
