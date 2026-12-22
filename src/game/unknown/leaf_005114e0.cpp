/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016caee0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00511380.cpp, leaf_005114d0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00511380(void *, const Name &name);
void FUN_005114d0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of DetailPath */
extern Type00503fb0 *D_57dad78; /* derived name */

/* derived names: the object the registration hands the registry as its ninth argument (lea at
 * 0x5152c5): D_179f7b8, its vptr 0x16caf78 (read at 0x179f7b8), an 8-byte object: the next word,
 * 0x179f7c0, is another such object's (lea at 0x5320ee); no other reference in the text; its class
 * is not modelled here, so it is declared and its address passed */
class Object016caf68;
extern Object016caf68 D_179f7b8;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57d4a78 (guard 0x57d4a70), 0x57cc6e8 (guard 0x57cc6e0), 0x57ca868 (guard 0x57ca860)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &navmeshName() /* derived name */
{
    static Name D_57d4a78("Navmesh", false);
    return D_57d4a78;
}

inline const Name &detailPathName() /* derived name */
{
    static Name D_57cc6e8("DetailPath", false);
    return D_57cc6e8;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

/* derived names: the named values of "behaviorFlag", "debugDraw", "pointsSerialize": guarded static tables (0x57dad88, guard 0x57dad80, vtable 0x16c7020; 0x57daeb0, guard 0x57daea8, vtable 0x16c7020; 0x57dafd8, guard 0x57dafd0, vtable 0x16caee0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &behaviorFlagNames057dad88() /* derived name */
{
    static Object016c7020 D_57dad88;
    return D_57dad88;
}

inline Object016c7020 &debugDrawNames057daeb0() /* derived name */
{
    static Object016c7020 D_57daeb0;
    return D_57daeb0;
}

inline Object016caee0 &pointsSerializeNames057dafd8() /* derived name */
{
    static Object016caee0 D_57dafd8;
    return D_57dafd8;
}

/* derived names: the registration of the class "DetailPath" under "Entity" (0x430 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "BehaviorFlag" at +0x2a8 (kind 0x1, on the table behaviorFlagNames); "DebugDraw" at +0x2ac (kind
 * 0x1, on the table debugDrawNames); "BasePos" at +0x2b0 (kind 0x7); "BaseDir" at +0x2c0 (kind
 * 0x7); "FrontGoal" at +0x2d0 (kind 0x7); "BackGoal" at +0x2e0 (kind 0x7); "FrontGoalTransitOffset"
 * at +0x2f0 (kind 0x7); "BackGoalTransitOffset" at +0x300 (kind 0x7); "PathQuerySExtents" at +0x310
 * (kind 0x7); "PathQueryGExtents" at +0x320 (kind 0x7); "FrontLen" at +0x330 (kind 0x4); "BackLen"
 * at +0x334 (kind 0x4); "Interval" at +0x338 (kind 0x4); "TurnRadius" at +0x33c (kind 0x4);
 * "HeadLength" at +0x340 (kind 0x4); "BodySize" at +0x344 (kind 0x4); "ClimbHeight" at +0x250 (kind
 * 0x4); "FrontRest" at +0x348 (kind 0x4, flags 0x3); "BackRest" at +0x34c (kind 0x4, flags 0x3);
 * "LastFrontPath" at +0x350 (kind 0x7, flags 0x10000); "LastBackPath" at +0x368 (kind 0x7, flags
 * 0x10000); "RestLineDistanceToFrontGoal" at +0x380 (kind 0x4, flags 0x3);
 * "RestLineDistanceToBackGoal" at +0x384 (kind 0x4, flags 0x3); "NextTarget" at +0x390 (kind 0x7,
 * flags 0x3); "WallSensorRadiusMul" at +0x3a0 (kind 0x4); "WallSensorOffsetMul" at +0x3a4 (kind
 * 0x4); "WallSensorDivision" at +0x3a8 (kind 0x0); "WallSeparationForce" at +0x3ac (kind 0x4);
 * "WallBreakThreshold" at +0x3b0 (kind 0x4); "YParam" at +0x3e0 (kind 0x7); "FlatMode" at +0x3f4
 * (kind 0x0); "TestMoveSpeed" at +0x3f8 (kind 0x4); "TestReset" at +0x3fc (kind 0x0); "Navmesh" at
 * +0x400 (kind 0xc, flags 0x4); "PointsSerializeBaseIndex" at +0x420 (kind 0x0, flags 0x201);
 * "PointsSerialize" at +0x408 (kind 0xe, flags 0x10201, on the table pointsSerializeNames); then
 * the registry's entry (0x51530c) */
void FUN_005114e0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57dad78) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &behaviorFlagTable = behaviorFlagNames057dad88();
        if (behaviorFlagTable.size() == 0)
            behaviorFlagTable.set(Name("ImproveApproachToFold"), 0, 0, 0);
        Object016c7020 &debugDrawTable = debugDrawNames057daeb0();
        if (debugDrawTable.size() == 0) {
            debugDrawTable.set(Name("PathAndGoal"), 0, 0, 0);
            debugDrawTable.set(Name("NavmeshQuery"), 1, 0, 0);
            debugDrawTable.set(Name("WallForce"), 2, 0, 0);
            debugDrawTable.set(Name("CalcNextDetail"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &behaviorFlagTable, Name("BehaviorFlag", false), 0x2a8);
        fields.push(field);
        field.setNamed(0x1, 0x0, &debugDrawTable, Name("DebugDraw", false), 0x2ac);
        fields.push(field);
        field.set(0x7, 0x0, Name("BasePos", false), noTypeName(), 0x2b0);
        fields.push(field);
        field.set(0x7, 0x0, Name("BaseDir", false), noTypeName(), 0x2c0);
        fields.push(field);
        field.set(0x7, 0x0, Name("FrontGoal", false), noTypeName(), 0x2d0);
        fields.push(field);
        field.set(0x7, 0x0, Name("BackGoal", false), noTypeName(), 0x2e0);
        fields.push(field);
        field.set(0x7, 0x0, Name("FrontGoalTransitOffset", false), noTypeName(), 0x2f0);
        fields.push(field);
        field.set(0x7, 0x0, Name("BackGoalTransitOffset", false), noTypeName(), 0x300);
        fields.push(field);
        field.set(0x7, 0x0, Name("PathQuerySExtents", false), noTypeName(), 0x310);
        fields.push(field);
        field.set(0x7, 0x0, Name("PathQueryGExtents", false), noTypeName(), 0x320);
        fields.push(field);
        field.set(0x4, 0x0, Name("FrontLen", false), noTypeName(), 0x330);
        fields.push(field);
        field.set(0x4, 0x0, Name("BackLen", false), noTypeName(), 0x334);
        fields.push(field);
        field.set(0x4, 0x0, Name("Interval", false), noTypeName(), 0x338);
        fields.push(field);
        field.set(0x4, 0x0, Name("TurnRadius", false), noTypeName(), 0x33c);
        fields.push(field);
        field.set(0x4, 0x0, Name("HeadLength", false), noTypeName(), 0x340);
        fields.push(field);
        field.set(0x4, 0x0, Name("BodySize", false), noTypeName(), 0x344);
        fields.push(field);
        field.set(0x4, 0x0, Name("ClimbHeight", false), noTypeName(), 0x250);
        fields.push(field);
        field.set(0x4, 0x3, Name("FrontRest", false), noTypeName(), 0x348);
        fields.push(field);
        field.set(0x4, 0x3, Name("BackRest", false), noTypeName(), 0x34c);
        fields.push(field);
        field.set(0x7, 0x10000, Name("LastFrontPath", false), noTypeName(), 0x350);
        fields.push(field);
        field.set(0x7, 0x10000, Name("LastBackPath", false), noTypeName(), 0x368);
        fields.push(field);
        field.set(0x4, 0x3, Name("RestLineDistanceToFrontGoal", false), noTypeName(), 0x380);
        fields.push(field);
        field.set(0x4, 0x3, Name("RestLineDistanceToBackGoal", false), noTypeName(), 0x384);
        fields.push(field);
        field.set(0x7, 0x3, Name("NextTarget", false), noTypeName(), 0x390);
        fields.push(field);
        field.set(0x4, 0x0, Name("WallSensorRadiusMul", false), noTypeName(), 0x3a0);
        fields.push(field);
        field.set(0x4, 0x0, Name("WallSensorOffsetMul", false), noTypeName(), 0x3a4);
        fields.push(field);
        field.set(0x0, 0x0, Name("WallSensorDivision", false), noTypeName(), 0x3a8);
        fields.push(field);
        field.set(0x4, 0x0, Name("WallSeparationForce", false), noTypeName(), 0x3ac);
        fields.push(field);
        field.set(0x4, 0x0, Name("WallBreakThreshold", false), noTypeName(), 0x3b0);
        fields.push(field);
        field.set(0x7, 0x0, Name("YParam", false), noTypeName(), 0x3e0);
        fields.push(field);
        field.set(0x0, 0x0, Name("FlatMode", false), noTypeName(), 0x3f4);
        fields.push(field);
        field.set(0x4, 0x0, Name("TestMoveSpeed", false), noTypeName(), 0x3f8);
        fields.push(field);
        field.set(0x0, 0x0, Name("TestReset", false), noTypeName(), 0x3fc);
        fields.push(field);
        field.set(0xc, 0x4, Name("Navmesh", false), navmeshName(), 0x400);
        fields.push(field);
        field.set(0x0, 0x201, Name("PointsSerializeBaseIndex", false), noTypeName(), 0x420);
        fields.push(field);
        Object016caee0 &pointsSerializeTable = pointsSerializeNames057dafd8();
        if (pointsSerializeTable.size() == 0) {
            pointsSerializeTable.add(Name("pos", false), 10, 1, 12, 0);
            pointsSerializeTable.add(Name("dir", false), 10, 1, 12, 12);
            pointsSerializeTable.add(Name("interval", false), 8, 1, 4, 24);
        }
        field.setNamed(0xe, 0x10201, &pointsSerializeTable, Name("PointsSerialize", false), 0x408);
        fields.push(field);
        fields.lock.unlock();
        D_57dad78 = FUN_00cbb0e0(D_5945a38, detailPathName(), entityName().index, 0x430, &fields,
                                 0x100, FUN_00511380, FUN_005114d0, &D_179f7b8, 0);
    }
    D_16dc090 = saved;
}
