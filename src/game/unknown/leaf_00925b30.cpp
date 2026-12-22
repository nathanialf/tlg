/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object016ccc28.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00925b10.cpp, leaf_00925b20.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00925b10(void *, const Name &name);
void FUN_00925b20(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of TricoParticleEntity */
extern Type00503fb0 *D_58208d8; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x581dea0 (guard 0x581de98), 0x57ca868 (guard 0x57ca860), 0x58208d0 (guard 0x58208c8)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &tricoParticleParameterSetName() /* derived name */
{
    static Name D_581dea0("TricoParticleParameterSet", false);
    return D_581dea0;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &tricoParticleEntityName() /* derived name */
{
    static Name D_58208d0("TricoParticleEntity", false);
    return D_58208d0;
}

/* derived names: the named values of "runtimeFlags", "startFlags", "endFlags", "sortFlags", "sortID", "collisionYType", "caseOfOverspeed2Cmd", "lightingOption", "opState": guarded static tables (0x58208e8, guard 0x58208e0, vtable 0x16c7020; 0x5820a10, guard 0x5820a08, vtable 0x16c7020; 0x5820b38, guard 0x5820b30, vtable 0x16c7020; 0x5820c60, guard 0x5820c58, vtable 0x16c7020; 0x5820d88, guard 0x5820d80, vtable 0x16ccc28; 0x5820e48, guard 0x5820e40, vtable 0x16c73f0; 0x5820e80, guard 0x5820e78, vtable 0x16c73a8; 0x5820ec0, guard 0x5820eb8, vtable 0x16c7020; 0x5820fe8, guard 0x5820fe0, vtable 0x16c73a8; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &runtimeFlagsNames058208e8() /* derived name */
{
    static Object016c7020 D_58208e8;
    return D_58208e8;
}

inline Object016c7020 &startFlagsNames05820a10() /* derived name */
{
    static Object016c7020 D_5820a10;
    return D_5820a10;
}

inline Object016c7020 &endFlagsNames05820b38() /* derived name */
{
    static Object016c7020 D_5820b38;
    return D_5820b38;
}

inline Object016c7020 &sortFlagsNames05820c60() /* derived name */
{
    static Object016c7020 D_5820c60;
    return D_5820c60;
}

inline Object016ccc28 &sortIDNames05820d88() /* derived name */
{
    static Object016ccc28 D_5820d88;
    return D_5820d88;
}

inline Object016c73f0 &collisionYTypeNames05820e48() /* derived name */
{
    static Object016c73f0 D_5820e48;
    return D_5820e48;
}

inline Object016c73a8 &caseOfOverspeed2CmdNames05820e80() /* derived name */
{
    static Object016c73a8 D_5820e80;
    return D_5820e80;
}

inline Object016c7020 &lightingOptionNames05820ec0() /* derived name */
{
    static Object016c7020 D_5820ec0;
    return D_5820ec0;
}

inline Object016c73a8 &opStateNames05820fe8() /* derived name */
{
    static Object016c73a8 D_5820fe8;
    return D_5820fe8;
}

/* derived names: the registration of the class "TricoParticleEntity" under "Entity" (0x4d0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "Version" at +0x238 (kind 0x1, flags 0x1); "Parameters" at +0x260 (kind 0xc, flags 0x14); "Tag"
 * at +0x270 (kind 0xa); "RuntimeFlags" at +0x274 (kind 0x1, flags 0x13, on the table
 * runtimeFlagsNames); "StartFlags" at +0x27c (kind 0x1, third word 48, on the table
 * startFlagsNames); "EndFlags" at +0x280 (kind 0x1, flags 0x12, on the table endFlagsNames);
 * "EventSceenRoot" at +0x290 (kind 0xc, flags 0x16); "targetEntityName" at +0x49c (kind 0xa, third
 * word 48); "targetAssetName" at +0x4a0 (kind 0xa, third word 48); "CheckLightRange" at +0x2cc
 * (kind 0x4, third word 48); "sortFlags" at +0x460 (kind 0x1, flags 0x200, third word 48, on the
 * table sortFlagsNames); "sortID" at +0x464 (kind 0x0, third word 48, on the table sortIDNames);
 * "collisionYType" at +0x468 (kind 0x0, third word 48, on the table collisionYTypeNames);
 * "collisionY" at +0x46c (kind 0x4, third word 48); "collisionYAngle" at +0x470 (kind 0x4, third
 * word 48); "caseOfOverspeed2Cmd" at +0x478 (kind 0x0, third word 48, on the table
 * caseOfOverspeed2CmdNames); "speedLimitter" at +0x47c (kind 0x4, third word 48); "emitterSpeed" at
 * +0x480 (kind 0x4, flags 0x3, third word 48); "cloneFirstTime" at +0x484 (kind 0x4, third word
 * 48); "cloneTime" at +0x488 (kind 0x4, third word 48); "lightingOption" at +0x498 (kind 0x1, third
 * word 48, on the table lightingOptionNames); "pauseDelayTime" at +0x4a8 (kind 0x4, third word 48);
 * "drawSafeLength" at +0x4b0 (kind 0x4, third word 48); "aliveCounter" at +0x4c8 (kind 0x1, flags
 * 0x3, third word 48); "opState" at +0x4bc (kind 0x0, flags 0x3, third word 48, on the table
 * opStateNames); "checkDemoAnimLights" at +0x4c4 (kind 0x0); then the registry's entry (0x929fde)
 * */
void FUN_00925b30()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58208d8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x1, 0x1, Name("Version", false), noTypeName(), 0x238);
        fields.push(field);
        Object016c7020 &runtimeFlagsTable = runtimeFlagsNames058208e8();
        if (runtimeFlagsTable.size() == 0) {
            runtimeFlagsTable.set(Name("Inited"), 0, 0, 0);
            runtimeFlagsTable.set(Name("Active"), 1, 0, 0);
            runtimeFlagsTable.set(Name("DontEmit"), 2, 0, 0);
            runtimeFlagsTable.set(Name("KeepOnIdle"), 3, 0, 0);
        }
        field.set(0xc, 0x14, Name("Parameters", false), tricoParticleParameterSetName(), 0x260);
        fields.push(field);
        field.set(0xa, 0x0, Name("Tag", false), noTypeName(), 0x270);
        fields.push(field);
        field.setNamed(0x1, 0x13, &runtimeFlagsTable, Name("RuntimeFlags", false), 0x274);
        fields.push(field);
        Object016c7020 &startFlagsTable = startFlagsNames05820a10();
        if (startFlagsTable.size() == 0) {
            startFlagsTable.set(Name("StartOnLoad"), 3, 0, 0);
            startFlagsTable.set(Name("NotAcceptCommand"), 10, 0, 0);
        }
        field.setNamed(0x1, 0x0, &startFlagsTable, Name("StartFlags", false), 0x27c, 48);
        fields.push(field);
        Object016c7020 &endFlagsTable = endFlagsNames05820b38();
        if (endFlagsTable.size() == 0) {
            endFlagsTable.set(Name("Disconnect"), 0, 0, 0);
            endFlagsTable.set(Name("Restart"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x12, &endFlagsTable, Name("EndFlags", false), 0x280);
        fields.push(field);
        field.set(0xc, 0x16, Name("EventSceenRoot", false), entityName(), 0x290);
        fields.push(field);
        field.set(0xa, 0x0, Name("targetEntityName", false), noTypeName(), 0x49c, 48);
        fields.push(field);
        field.set(0xa, 0x0, Name("targetAssetName", false), noTypeName(), 0x4a0, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("CheckLightRange", false), noTypeName(), 0x2cc, 48);
        fields.push(field);
        Object016c7020 &sortFlagsTable = sortFlagsNames05820c60();
        if (sortFlagsTable.size() == 0) {
            sortFlagsTable.set(Name("Low"), 0, 0, 0);
            sortFlagsTable.set(Name("Hidh"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x200, &sortFlagsTable, Name("sortFlags", false), 0x460, 48);
        fields.push(field);
        Object016ccc28 &sortIDTable = sortIDNames05820d88();
        if (sortIDTable.size() == 0) {
            sortIDTable.add(Name("Low"), 0);
            sortIDTable.add(Name("Low1"), 1);
            sortIDTable.add(Name("Low2"), 2);
            sortIDTable.add(Name("Low3"), 3);
            sortIDTable.add(Name("Low4"), 4);
            sortIDTable.add(Name("Mid"), 5);
            sortIDTable.add(Name("Mid1"), 6);
            sortIDTable.add(Name("Mid2"), 7);
            sortIDTable.add(Name("Mid3"), 8);
            sortIDTable.add(Name("Mid4"), 9);
            sortIDTable.add(Name("High"), 10);
            sortIDTable.add(Name("High1"), 11);
            sortIDTable.add(Name("High2"), 12);
            sortIDTable.add(Name("High3"), 13);
            sortIDTable.add(Name("High4"), 14);
            sortIDTable.add(Name("VeryHigh"), 15);
            sortIDTable.add(Name("VeryHigh1"), 16);
            sortIDTable.add(Name("VeryHigh2"), 17);
            sortIDTable.add(Name("VeryHigh3"), 18);
            sortIDTable.add(Name("VeryHigh4"), 19);
        }
        field.setNamed(0x0, 0x0, &sortIDTable, Name("sortID", false), 0x464, 48);
        fields.push(field);
        Object016c73f0 &collisionYTypeTable = collisionYTypeNames05820e48();
        if (collisionYTypeTable.size() == 0) {
            collisionYTypeTable.add(Name("Off"), 0);
            collisionYTypeTable.add(Name("On"), 1);
            collisionYTypeTable.add(Name("Fall"), 2);
        }
        field.setNamed(0x0, 0x0, &collisionYTypeTable, Name("collisionYType", false), 0x468, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("collisionY", false), noTypeName(), 0x46c, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("collisionYAngle", false), noTypeName(), 0x470, 48);
        fields.push(field);
        Object016c73a8 &caseOfOverspeed2CmdTable = caseOfOverspeed2CmdNames05820e80();
        if (caseOfOverspeed2CmdTable.size() == 0) {
            caseOfOverspeed2CmdTable.add(Name("Off"), 0);
            caseOfOverspeed2CmdTable.add(Name("Pause"), 1);
            caseOfOverspeed2CmdTable.add(Name("Kill"), 2);
            caseOfOverspeed2CmdTable.add(Name("Start"), 3);
        }
        field.setNamed(0x0, 0x0, &caseOfOverspeed2CmdTable, Name("caseOfOverspeed2Cmd", false),
                       0x478, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("speedLimitter", false), noTypeName(), 0x47c, 48);
        fields.push(field);
        field.set(0x4, 0x3, Name("emitterSpeed", false), noTypeName(), 0x480, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("cloneFirstTime", false), noTypeName(), 0x484, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("cloneTime", false), noTypeName(), 0x488, 48);
        fields.push(field);
        Object016c7020 &lightingOptionTable = lightingOptionNames05820ec0();
        if (lightingOptionTable.size() == 0) {
            lightingOptionTable.set(Name("SimpleShadow"), 0, 0, 0);
            lightingOptionTable.set(Name("SimpleLighting"), 1, 0, 0);
            lightingOptionTable.set(Name("SimpleLightingPlusSH"), 2, 0, 0);
            lightingOptionTable.set(Name("SimpleSHPlusNormalSun"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &lightingOptionTable, Name("lightingOption", false), 0x498, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("pauseDelayTime", false), noTypeName(), 0x4a8, 48);
        fields.push(field);
        field.set(0x4, 0x0, Name("drawSafeLength", false), noTypeName(), 0x4b0, 48);
        fields.push(field);
        field.set(0x1, 0x3, Name("aliveCounter", false), noTypeName(), 0x4c8, 48);
        fields.push(field);
        Object016c73a8 &opStateTable = opStateNames05820fe8();
        if (opStateTable.size() == 0) {
            opStateTable.add(Name("None"), 0);
            opStateTable.add(Name("Fade"), 1);
            opStateTable.add(Name("Kill"), 2);
            opStateTable.add(Name("Restart"), 3);
        }
        field.setNamed(0x0, 0x3, &opStateTable, Name("opState", false), 0x4bc, 48);
        fields.push(field);
        field.set(0x0, 0x0, Name("checkDemoAnimLights", false), noTypeName(), 0x4c4);
        fields.push(field);
        fields.lock.unlock();
        D_58208d8 = FUN_00cbb0e0(D_5945a38, tricoParticleEntityName(), entityName().index, 0x4d0,
                                 &fields, 0x100, FUN_00925b10, FUN_00925b20, 0, 0);
    }
    D_16dc090 = saved;
}
