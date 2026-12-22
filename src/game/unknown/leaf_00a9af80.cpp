/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry (leaf_00a9adc0.cpp, leaf_00a9af70.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00a9adc0(void *, const Name &name);
void FUN_00a9af70(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of Ai2InterestObject */
extern Type00503fb0 *D_582a300;

/* derived names: guarded name statics (0x57ca868 (guard 0x57ca860), 0x57c9dc8 (guard 0x57c9dc0), 0x57ca878 (guard 0x57ca870), 0x5829b18 (guard 0x5829b10), 0x582a5b0 (guard 0x582a5a8)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &gameObjectExtName() /* derived name */
{
    static Name D_57ca878("GameObjectExt", false);
    return D_57ca878;
}

inline const Name &ai2InstabilityEvaluatorName() /* derived name */
{
    static Name D_5829b18("Ai2InstabilityEvaluator", false);
    return D_5829b18;
}

inline const Name &ai2InterestObjectName() /* derived name */
{
    static Name D_582a5b0("Ai2InterestObject", false);
    return D_582a5b0;
}

/* derived names: the named values of "levelState", "recognitionFlags", "recognitionCauseFlags": guarded static tables (0x582a328, guard 0x582a320, vtable 0x16c73f0; 0x582a360, guard 0x582a358, vtable 0x16c7020; 0x582a488, guard 0x582a480, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c73f0 &levelStateNames0582a328() /* derived name */
{
    static Object016c73f0 D_582a328;
    return D_582a328;
}

inline Object016c7020 &recognitionFlagsNames0582a360() /* derived name */
{
    static Object016c7020 D_582a360;
    return D_582a360;
}

inline Object016c7020 &recognitionCauseFlagsNames0582a488() /* derived name */
{
    static Object016c7020 D_582a488;
    return D_582a488;
}

/* derived names: the registration of the class "Ai2InterestObject" under "Object", the first of the names at 0x5949950 (0xd0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "sensorEntity" at +0x28 (kind 0xc, flags 0x0); "sensorEntityName" at +0x38 (kind 0xa, flags 0x0); "gameObject" at +0x30 (kind 0xc, flags 0x0); "gameObjectName" at +0x3c (kind 0xa, flags 0x0); "type" at +0x40 (kind 0xa, flags 0x0); "instEntityName" at +0x44 (kind 0xa, flags 0x0); "pos" at +0x50 (kind 0x7, flags 0x0); "rotation" at +0x60 (kind 0x7, flags 0x20); "distance" at +0x70 (kind 0x4, flags 0x0); "levelParam" at +0x74 (kind 0xa, flags 0x0); "level" at +0x78 (kind 0x4, flags 0x0); "baseLevel" at +0x7c (kind 0x4, flags 0x0); "eventLevel" at +0x80 (kind 0x4, flags 0x0); "distanceLevel" at +0x84 (kind 0x4, flags 0x0); "inflateLevel" at +0x88 (kind 0x4, flags 0x0); "levelState" at +0x8c (kind 0x0, flags 0x0, on the table levelStateNames); "stateElapsedTime" at +0x90 (kind 0x4, flags 0x0); "instabilityEvaluator" at +0x98 (kind 0xc, flags 0x0); "gazeLevel" at +0xa0 (kind 0x4, flags 0x0); "gazeEventLevel" at +0xa4 (kind 0x4, flags 0x0); "gazeInflateLevel" at +0xa8 (kind 0x4, flags 0x0); "recognitionFlags" at +0xac (kind 0x1, flags 0x0, on the table recognitionFlagsNames); "recognitionCauseFlags" at +0xb0 (kind 0x1, flags 0x0, on the table recognitionCauseFlagsNames); "unsenseElapsedTime" at +0xb4 (kind 0x4, flags 0x0); "lostStateElapsedTime" at +0xb8 (kind 0x4, flags 0x0); "requestRemove" at +0xbc (kind 0x0, flags 0x0); "debugLevel" at +0xc0 (kind 0x4, flags 0x0); "debugGazeLevel" at +0xc4 (kind 0x4, flags 0x0); then the registry's entry (0xa9e818) */
void FUN_00a9af80()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_582a300) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c73f0 &levelStateTable = levelStateNames0582a328();
        if (levelStateTable.size() == 0) {
            levelStateTable.add(Name("Normal"), 0);
            levelStateTable.add(Name("Restore"), 1);
            levelStateTable.add(Name("KeepNormal"), 2);
        }
        Object016c7020 &recognitionFlagsTable = recognitionFlagsNames0582a360();
        if (recognitionFlagsTable.size() == 0) {
            recognitionFlagsTable.set(Name("Recognized"), 0, 0, 0);
            recognitionFlagsTable.set(Name("KeepUnrecognized"), 1, 0, 0);
            recognitionFlagsTable.set(Name("Viewable"), 2, 0, 0);
            recognitionFlagsTable.set(Name("Feelable"), 3, 0, 0);
            recognitionFlagsTable.set(Name("ViewVolume"), 4, 0, 0);
            recognitionFlagsTable.set(Name("FeelVolume"), 5, 0, 0);
            recognitionFlagsTable.set(Name("VisibleVolume"), 6, 0, 0);
            recognitionFlagsTable.set(Name("ForceVisibleVolume"), 7, 0, 0);
            recognitionFlagsTable.set(Name("RayPass"), 8, 0, 0);
            recognitionFlagsTable.set(Name("Lost"), 9, 0, 0);
            recognitionFlagsTable.set(Name("Exclusion"), 10, 0, 0);
            recognitionFlagsTable.set(Name("GazeExcl"), 11, 0, 0);
            recognitionFlagsTable.set(Name("Minus"), 12, 0, 0);
            recognitionFlagsTable.set(Name("Chara"), 13, 0, 0);
            recognitionFlagsTable.set(Name("AlwaysViewRaycast"), 14, 0, 0);
        }
        Object016c7020 &recognitionCauseFlagsTable = recognitionCauseFlagsNames0582a488();
        if (recognitionCauseFlagsTable.size() == 0) {
            recognitionCauseFlagsTable.set(Name("ViewVolume"), 0, 0, 0);
            recognitionCauseFlagsTable.set(Name("FeelVolume"), 1, 0, 0);
            recognitionCauseFlagsTable.set(Name("VisibleVolume"), 2, 0, 0);
            recognitionCauseFlagsTable.set(Name("RayPass"), 3, 0, 0);
            recognitionCauseFlagsTable.set(Name("Forcing"), 4, 0, 0);
        }
        field.set(0xc, 0x0, Name("sensorEntity", false), entityName(), 0x28);
        fields.push(field);
        field.set(0xa, 0x0, Name("sensorEntityName", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0xc, 0x0, Name("gameObject", false), gameObjectExtName(), 0x30);
        fields.push(field);
        field.set(0xa, 0x0, Name("gameObjectName", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0xa, 0x0, Name("type", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0xa, 0x0, Name("instEntityName", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x7, 0x0, Name("pos", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x7, 0x20, Name("rotation", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("distance", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0xa, 0x0, Name("levelParam", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x4, 0x0, Name("level", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0x4, 0x0, Name("baseLevel", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x4, 0x0, Name("eventLevel", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x4, 0x0, Name("distanceLevel", false), noTypeName(), 0x84);
        fields.push(field);
        field.set(0x4, 0x0, Name("inflateLevel", false), noTypeName(), 0x88);
        fields.push(field);
        field.setNamed(0x0, 0x0, &levelStateTable, Name("levelState", false), 0x8c);
        fields.push(field);
        field.set(0x4, 0x0, Name("stateElapsedTime", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0xc, 0x0, Name("instabilityEvaluator", false), ai2InstabilityEvaluatorName(),
                  0x98);
        fields.push(field);
        field.set(0x4, 0x0, Name("gazeLevel", false), noTypeName(), 0xa0);
        fields.push(field);
        field.set(0x4, 0x0, Name("gazeEventLevel", false), noTypeName(), 0xa4);
        fields.push(field);
        field.set(0x4, 0x0, Name("gazeInflateLevel", false), noTypeName(), 0xa8);
        fields.push(field);
        field.setNamed(0x1, 0x0, &recognitionFlagsTable, Name("recognitionFlags", false), 0xac);
        fields.push(field);
        field.setNamed(0x1, 0x0, &recognitionCauseFlagsTable, Name("recognitionCauseFlags", false),
                       0xb0);
        fields.push(field);
        field.set(0x4, 0x0, Name("unsenseElapsedTime", false), noTypeName(), 0xb4);
        fields.push(field);
        field.set(0x4, 0x0, Name("lostStateElapsedTime", false), noTypeName(), 0xb8);
        fields.push(field);
        field.set(0x0, 0x0, Name("requestRemove", false), noTypeName(), 0xbc);
        fields.push(field);
        field.set(0x4, 0x0, Name("debugLevel", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0x4, 0x0, Name("debugGazeLevel", false), noTypeName(), 0xc4);
        fields.push(field);
        fields.lock.unlock();
        D_582a300 = FUN_00cbb0e0(D_5945a38, ai2InterestObjectName(), D_5949950[0].index, 0xd0,
                                 &fields, 0x100, FUN_00a9adc0, FUN_00a9af70, 0, 0);
    }
    D_16dc090 = saved;
}
