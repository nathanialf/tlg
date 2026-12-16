/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016cb078.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_0096f0d0.cpp, leaf_0096f220.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_0096f0d0(void *, const Name &name);
void FUN_0096f220(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PACondorNeckSupport */
extern Type00503fb0 *D_5821ec0; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5821f20 (guard 0x5821f18), 0x57dbe10 (guard 0x57dbe08)), each registered with Name's destructor 0x1331800 */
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

inline const Name &pACondorNeckSupportName() /* derived name */
{
    static Name D_57dbe10("PACondorNeckSupport", false);
    return D_57dbe10;
}

/* derived names: the named values of "aiStatus": guarded static tables (0x5821ed0, guard 0x5821ec8, vtable 0x16cb078; each registered
 * with its destructor through __cxa_atexit) */
inline Object016cb078 &aiStatusNames05821ed0() /* derived name */
{
    static Object016cb078 D_5821ed0;
    return D_5821ed0;
}

/* derived names: the registration of the class "PACondorNeckSupport" under "Object" (0x9f0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "forwardPathLengthMin" at +0x60 (kind 0x4); "forwardPathLength" at +0x64 (kind 0x4);
 * "safeDistance" at +0x90 (kind 0x4); "escapePositionBlendRate" at +0xb4 (kind 0x4);
 * "escapeRotationBlendRate" at +0xb8 (kind 0x4); "aiStatus" at +0x1d0 (kind 0x0, on the table
 * aiStatusNames); "isTargetVisible" at +0x270 (kind 0x0); "pivotSetReference" at +0x280 (kind 0xc,
 * flags 0x20004); "pivotSetName" at +0x288 (kind 0xa); "narrowUpHillPivotSetName" at +0x308 (kind
 * 0xa); "narrowDownHillPivotSetName" at +0x30c (kind 0xa); "narrowHillPitch" at +0x310 (kind 0x4);
 * "narrowHillCeilHeight" at +0x314 (kind 0x4); "isClose" at +0x94 (kind 0x0);
 * "pivotVerticesFrontReductionMax" at +0x510 (kind 0x4); "sensorUpdateDistanceMove" at +0x98 (kind
 * 0x4); "sensorUpdateAngleMove" at +0x9c (kind 0x4); "sensorUpdateDistanceStop" at +0xa0 (kind
 * 0x4); "sensorUpdateAngleStop" at +0xa4 (kind 0x4); "peepEulerBirdHeadUpdateAngle" at +0x560 (kind
 * 0x4); "pivotCheckYawIndexRange" at +0x5b0 (kind 0x1); "pivotCheckYawIndexRangeMoving" at +0x5b4
 * (kind 0x1); "routeInterpolationInterval" at +0x718 (kind 0x4); "neckSpeedMin" at +0x7bc (kind
 * 0x4); "neckSpeedMax" at +0x7c0 (kind 0x4); "headSpeed" at +0x7c4 (kind 0x4);
 * "sensorDistanceMovingBias" at +0x8f0 (kind 0x4); "moveMinDistance" at +0x8f4 (kind 0x4);
 * "moveMaxDistance" at +0x8f8 (kind 0x4); "moveCoefficient" at +0x8fc (kind 0x4);
 * "deductionAngleStep" at +0x900 (kind 0x4); "stoopCeilHeight" at +0x90c (kind 0x4); "headLength"
 * at +0x7b0 (kind 0x4); "resetPivotBasePose" at +0x3e0 (kind 0x0); "baseDirectionSafeDistance" at
 * +0x978 (kind 0x4); "isPathWalk" at +0x980 (kind 0x0); "peepDistance" at +0x9a4 (kind 0x4);
 * "peepYawRange" at +0x9a8 (kind 0x4); "peepYawAngle" at +0x9ac (kind 0x4); "adjustNeckTime" at
 * +0x5b8 (kind 0x4); "adjustNeckCurrentTime" at +0x5bc (kind 0x4); "headRouteMin" at +0x920 (kind
 * 0x4); then the registry's entry (0x9736aa) */
// NONMATCHING: module only: 3677/3680 in the wide mini with leaf_00d0c810.cpp and
// leaf_013586b0.cpp, 17954 bytes as the base: the family's post-RA residual (the record's names
// zero store after `mov r13d, 1`)
void FUN_0096f230()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5821ec0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("forwardPathLengthMin", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("forwardPathLength", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0x4, 0x0, Name("safeDistance", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x4, 0x0, Name("escapePositionBlendRate", false), noTypeName(), 0xb4);
        fields.push(field);
        field.set(0x4, 0x0, Name("escapeRotationBlendRate", false), noTypeName(), 0xb8);
        fields.push(field);
        Object016cb078 &aiStatusTable = aiStatusNames05821ed0();
        if (aiStatusTable.size() == 0) {
            aiStatusTable.add(Name("FORWARD"), 0);
            aiStatusTable.add(Name("BACKWARD"), 1);
            aiStatusTable.add(Name("SLIDE"), 2);
            aiStatusTable.add(Name("TURN"), 3);
            aiStatusTable.add(Name("STOP"), 4);
            aiStatusTable.add(Name("SUSPEND"), 5);
        }
        field.setNamed(0x0, 0x0, &aiStatusTable, Name("aiStatus", false), 0x1d0);
        fields.push(field);
        field.set(0x0, 0x0, Name("isTargetVisible", false), noTypeName(), 0x270);
        fields.push(field);
        field.set(0xc, 0x20004, Name("pivotSetReference", false), birdHeadPivotSetName(), 0x280);
        fields.push(field);
        field.set(0xa, 0x0, Name("pivotSetName", false), noTypeName(), 0x288);
        fields.push(field);
        field.set(0xa, 0x0, Name("narrowUpHillPivotSetName", false), noTypeName(), 0x308);
        fields.push(field);
        field.set(0xa, 0x0, Name("narrowDownHillPivotSetName", false), noTypeName(), 0x30c);
        fields.push(field);
        field.set(0x4, 0x0, Name("narrowHillPitch", false), noTypeName(), 0x310);
        fields.push(field);
        field.set(0x4, 0x0, Name("narrowHillCeilHeight", false), noTypeName(), 0x314);
        fields.push(field);
        field.set(0x0, 0x0, Name("isClose", false), noTypeName(), 0x94);
        fields.push(field);
        field.set(0x4, 0x0, Name("pivotVerticesFrontReductionMax", false), noTypeName(), 0x510);
        fields.push(field);
        field.set(0x4, 0x0, Name("sensorUpdateDistanceMove", false), noTypeName(), 0x98);
        fields.push(field);
        field.set(0x4, 0x0, Name("sensorUpdateAngleMove", false), noTypeName(), 0x9c);
        fields.push(field);
        field.set(0x4, 0x0, Name("sensorUpdateDistanceStop", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x4, 0x0, Name("sensorUpdateAngleStop", false), noTypeName(), 0xa4);
        fields.push(field);
        field.set(0x4, 0x0, Name("peepEulerBirdHeadUpdateAngle", false), noTypeName(), 0x560);
        fields.push(field);
        field.set(0x1, 0x0, Name("pivotCheckYawIndexRange", false), noTypeName(), 0x5b0);
        fields.push(field);
        field.set(0x1, 0x0, Name("pivotCheckYawIndexRangeMoving", false), noTypeName(), 0x5b4);
        fields.push(field);
        field.set(0x4, 0x0, Name("routeInterpolationInterval", false), noTypeName(), 0x718);
        fields.push(field);
        field.set(0x4, 0x0, Name("neckSpeedMin", false), noTypeName(), 0x7bc);
        fields.push(field);
        field.set(0x4, 0x0, Name("neckSpeedMax", false), noTypeName(), 0x7c0);
        fields.push(field);
        field.set(0x4, 0x0, Name("headSpeed", false), noTypeName(), 0x7c4);
        fields.push(field);
        field.set(0x4, 0x0, Name("sensorDistanceMovingBias", false), noTypeName(), 0x8f0);
        fields.push(field);
        field.set(0x4, 0x0, Name("moveMinDistance", false), noTypeName(), 0x8f4);
        fields.push(field);
        field.set(0x4, 0x0, Name("moveMaxDistance", false), noTypeName(), 0x8f8);
        fields.push(field);
        field.set(0x4, 0x0, Name("moveCoefficient", false), noTypeName(), 0x8fc);
        fields.push(field);
        field.set(0x4, 0x0, Name("deductionAngleStep", false), noTypeName(), 0x900);
        fields.push(field);
        field.set(0x4, 0x0, Name("stoopCeilHeight", false), noTypeName(), 0x90c);
        fields.push(field);
        field.set(0x4, 0x0, Name("headLength", false), noTypeName(), 0x7b0);
        fields.push(field);
        field.set(0x0, 0x0, Name("resetPivotBasePose", false), noTypeName(), 0x3e0);
        fields.push(field);
        field.set(0x4, 0x0, Name("baseDirectionSafeDistance", false), noTypeName(), 0x978);
        fields.push(field);
        field.set(0x0, 0x0, Name("isPathWalk", false), noTypeName(), 0x980);
        fields.push(field);
        field.set(0x4, 0x0, Name("peepDistance", false), noTypeName(), 0x9a4);
        fields.push(field);
        field.set(0x4, 0x0, Name("peepYawRange", false), noTypeName(), 0x9a8);
        fields.push(field);
        field.set(0x4, 0x0, Name("peepYawAngle", false), noTypeName(), 0x9ac);
        fields.push(field);
        field.set(0x4, 0x0, Name("adjustNeckTime", false), noTypeName(), 0x5b8);
        fields.push(field);
        field.set(0x4, 0x0, Name("adjustNeckCurrentTime", false), noTypeName(), 0x5bc);
        fields.push(field);
        field.set(0x4, 0x0, Name("headRouteMin", false), noTypeName(), 0x920);
        fields.push(field);
        fields.lock.unlock();
        D_5821ec0 = FUN_00cbb0e0(D_5945a38, pACondorNeckSupportName(), D_5949950[0].index, 0x9f0,
                                 &fields, 0x100, FUN_0096f0d0, FUN_0096f220, 0, 0);
    }
    D_16dc090 = saved;
}
