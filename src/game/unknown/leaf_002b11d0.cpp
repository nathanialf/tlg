/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_002b1070.cpp, leaf_002b11c0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_002b1070(void *, const Name &name);
void FUN_002b11c0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of Ai2GridVolumeObject */
extern Type00503fb0 *D_57cb398; /* derived name */

/* derived names: tables defined elsewhere (func_00ce2e60.cpp) */
extern Object016c7020 D_59460d0;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57cb3e8 (guard 0x57cb3e0), 0x57ca868 (guard 0x57ca860), 0x57cb3b8 (guard 0x57cb3b0), 0x57cb3c8 (guard 0x57cb3c0), 0x57cb710 (guard 0x57cb708), 0x57cb698 (guard 0x57cb690)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &ai2GridVolumeSampleSetName() /* derived name */
{
    static Name D_57cb3e8("Ai2GridVolumeSampleSet", false);
    return D_57cb3e8;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &ai2GridVolumeSampleName() /* derived name */
{
    static Name D_57cb3b8("Ai2GridVolumeSample", false);
    return D_57cb3b8;
}

inline const Name &ai2GridVolumeTrunkSampleName() /* derived name */
{
    static Name D_57cb3c8("Ai2GridVolumeTrunkSample", false);
    return D_57cb3c8;
}

inline const Name &ai2GridVolumeObjectName() /* derived name */
{
    static Name D_57cb710("Ai2GridVolumeObject", false);
    return D_57cb710;
}

inline const Name &ai2VolumeObjectName() /* derived name */
{
    static Name D_57cb698("Ai2VolumeObject", false);
    return D_57cb698;
}

/* derived names: the registration of the class "Ai2GridVolumeObject" under "Ai2VolumeObject" (0x570 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "gridSizeHalf" at +0x458 (kind 0x4); "gridCountX" at +0x45c (kind 0x1); "gridCountY" at +0x460
 * (kind 0x1); "gridCountZ" at +0x464 (kind 0x1); "reachBoneNames" at +0x420 (kind 0xa, flags
 * 0x10000); "traceBoneNames" at +0x438 (kind 0xa, flags 0x10000); "actionReachDistance" at +0x468
 * (kind 0x4); "limitTerrainAngle" at +0x470 (kind 0x4); "footStepRightLeftHeightDiffLimit" at
 * +0x474 (kind 0x4); "footStepAndParentHeightDiffLimit" at +0x478 (kind 0x4); "trunkFloorGapLimit"
 * at +0x47c (kind 0x4); "sampleSetList" at +0x480 (kind 0xc, flags 0x10000); "trunkProjectionCheck"
 * at +0x4fc (kind 0x0); "trunkProjectionYOffsetLimit" at +0x500 (kind 0x4);
 * "trunkProjectionTrunkYOffset" at +0x504 (kind 0x4); "trunkProjectionPoseCaptureYOffset" at +0x508
 * (kind 0x4); "trunkProjectionTrunkPitchLimit" at +0x50c (kind 0x4); "neckAimCheck" at +0x518 (kind
 * 0x0); "doNotUse" at +0x530 (kind 0x0); "forNeckSupport" at +0x534 (kind 0x0);
 * "targetIsThrownObject" at +0x510 (kind 0x0); "footStepExtent" at +0x520 (kind 0x7);
 * "gapCheckFilter" at +0x568 (kind 0x1, on the table D_59460d0); "gapCheckBelowDistance" at +0x56c
 * (kind 0x4); "gridCenter" at +0x450 (kind 0xc); "nearestPositionOnLocus" at +0x4c0 (kind 0x7,
 * flags 0x12); "isReach" at +0x4d0 (kind 0x0, flags 0x12); "isTerrainAngleOver" at +0x4d4 (kind
 * 0x0, flags 0x12); "isFootStepRayCastFailed" at +0x4d8 (kind 0x0, flags 0x12);
 * "isRightLeftHeightDiffLimitOver" at +0x4dc (kind 0x0, flags 0x12);
 * "isFootStepAndParentHeightDiffLimitOver" at +0x4e0 (kind 0x0, flags 0x12);
 * "isTrunkFloorGapLimitOver" at +0x4e4 (kind 0x0, flags 0x12); "istrunkProjectionCheckFailed" at
 * +0x4e8 (kind 0x0, flags 0x12); "isThrownObjectReady" at +0x514 (kind 0x0, flags 0x12);
 * "resultSample" at +0x498 (kind 0xc, flags 0x12); "resultTrunkSampleList" at +0x4a0 (kind 0xc,
 * flags 0x10012); then the registry's entry (0x2b4a43) */
// NONMATCHING: module only: 3063/3066 in the wide mini with leaf_00d0c810.cpp, 14866 bytes as the base: the
// family's post-RA residual (the record's names zero store after `mov r13d, 1`)
void FUN_002b11d0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_57cb398) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("gridSizeHalf", false), noTypeName(), 0x458);
        fields.push(field);
        field.set(0x1, 0x0, Name("gridCountX", false), noTypeName(), 0x45c);
        fields.push(field);
        field.set(0x1, 0x0, Name("gridCountY", false), noTypeName(), 0x460);
        fields.push(field);
        field.set(0x1, 0x0, Name("gridCountZ", false), noTypeName(), 0x464);
        fields.push(field);
        field.set(0xa, 0x10000, Name("reachBoneNames", false), noTypeName(), 0x420);
        fields.push(field);
        field.set(0xa, 0x10000, Name("traceBoneNames", false), noTypeName(), 0x438);
        fields.push(field);
        field.set(0x4, 0x0, Name("actionReachDistance", false), noTypeName(), 0x468);
        fields.push(field);
        field.set(0x4, 0x0, Name("limitTerrainAngle", false), noTypeName(), 0x470);
        fields.push(field);
        field.set(0x4, 0x0, Name("footStepRightLeftHeightDiffLimit", false), noTypeName(), 0x474);
        fields.push(field);
        field.set(0x4, 0x0, Name("footStepAndParentHeightDiffLimit", false), noTypeName(), 0x478);
        fields.push(field);
        field.set(0x4, 0x0, Name("trunkFloorGapLimit", false), noTypeName(), 0x47c);
        fields.push(field);
        field.set(0xc, 0x10000, Name("sampleSetList", false), ai2GridVolumeSampleSetName(), 0x480);
        fields.push(field);
        field.set(0x0, 0x0, Name("trunkProjectionCheck", false), noTypeName(), 0x4fc);
        fields.push(field);
        field.set(0x4, 0x0, Name("trunkProjectionYOffsetLimit", false), noTypeName(), 0x500);
        fields.push(field);
        field.set(0x4, 0x0, Name("trunkProjectionTrunkYOffset", false), noTypeName(), 0x504);
        fields.push(field);
        field.set(0x4, 0x0, Name("trunkProjectionPoseCaptureYOffset", false), noTypeName(), 0x508);
        fields.push(field);
        field.set(0x4, 0x0, Name("trunkProjectionTrunkPitchLimit", false), noTypeName(), 0x50c);
        fields.push(field);
        field.set(0x0, 0x0, Name("neckAimCheck", false), noTypeName(), 0x518);
        fields.push(field);
        field.set(0x0, 0x0, Name("doNotUse", false), noTypeName(), 0x530);
        fields.push(field);
        field.set(0x0, 0x0, Name("forNeckSupport", false), noTypeName(), 0x534);
        fields.push(field);
        field.set(0x0, 0x0, Name("targetIsThrownObject", false), noTypeName(), 0x510);
        fields.push(field);
        field.set(0x7, 0x0, Name("footStepExtent", false), noTypeName(), 0x520);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("gapCheckFilter", false), 0x568);
        fields.push(field);
        field.set(0x4, 0x0, Name("gapCheckBelowDistance", false), noTypeName(), 0x56c);
        fields.push(field);
        field.set(0xc, 0x0, Name("gridCenter", false), entityName(), 0x450);
        fields.push(field);
        field.set(0x7, 0x12, Name("nearestPositionOnLocus", false), noTypeName(), 0x4c0);
        fields.push(field);
        field.set(0x0, 0x12, Name("isReach", false), noTypeName(), 0x4d0);
        fields.push(field);
        field.set(0x0, 0x12, Name("isTerrainAngleOver", false), noTypeName(), 0x4d4);
        fields.push(field);
        field.set(0x0, 0x12, Name("isFootStepRayCastFailed", false), noTypeName(), 0x4d8);
        fields.push(field);
        field.set(0x0, 0x12, Name("isRightLeftHeightDiffLimitOver", false), noTypeName(), 0x4dc);
        fields.push(field);
        field.set(0x0, 0x12, Name("isFootStepAndParentHeightDiffLimitOver", false), noTypeName(),
                  0x4e0);
        fields.push(field);
        field.set(0x0, 0x12, Name("isTrunkFloorGapLimitOver", false), noTypeName(), 0x4e4);
        fields.push(field);
        field.set(0x0, 0x12, Name("istrunkProjectionCheckFailed", false), noTypeName(), 0x4e8);
        fields.push(field);
        field.set(0x0, 0x12, Name("isThrownObjectReady", false), noTypeName(), 0x514);
        fields.push(field);
        field.set(0xc, 0x12, Name("resultSample", false), ai2GridVolumeSampleName(), 0x498);
        fields.push(field);
        field.set(0xc, 0x10012, Name("resultTrunkSampleList", false),
                  ai2GridVolumeTrunkSampleName(), 0x4a0);
        fields.push(field);
        fields.lock.unlock();
        D_57cb398 = FUN_00cbb0e0(D_5945a38, ai2GridVolumeObjectName(), ai2VolumeObjectName().index,
                                 0x570, &fields, 0x100, FUN_002b1070, FUN_002b11c0, 0, 0);
    }
    D_16dc090 = saved;
}
