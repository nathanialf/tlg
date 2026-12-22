/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00681b50.cpp, leaf_00681d40.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00681b50(void *, const Name &name);
void FUN_00681d40(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of GameCameraVolume */
extern Type00503fb0 *D_58136c0; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5810380 (guard 0x5810378), 0x57cae20 (guard 0x57cae18)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &gameCameraVolumeName() /* derived name */
{
    static Name D_5810380("GameCameraVolume", false);
    return D_5810380;
}

inline const Name &volumeName() /* derived name */
{
    static Name D_57cae20("Volume", false);
    return D_57cae20;
}

/* derived names: the named values of "validFlags", "command", "status": guarded static tables (0x58136d8, guard 0x58136d0, vtable 0x16c7020; 0x5813800, guard 0x58137f8, vtable 0x16c7020; 0x5813928, guard 0x5813920, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &validFlagsNames058136d8() /* derived name */
{
    static Object016c7020 D_58136d8;
    return D_58136d8;
}

inline Object016c7020 &commandNames05813800() /* derived name */
{
    static Object016c7020 D_5813800;
    return D_5813800;
}

inline Object016c7020 &statusNames05813928() /* derived name */
{
    static Object016c7020 D_5813928;
    return D_5813928;
}

/* derived names: the registration of the class "GameCameraVolume" under "Volume" (0x5f0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "id" at +0x580 (kind 0xa); "priority" at +0x584 (kind 0x4); "validFlags" at +0x588 (kind 0x1, on
 * the table validFlagsNames); "command" at +0x58c (kind 0x1, on the table commandNames);
 * "directNarrowWarpObjName" at +0x590 (kind 0xa); "lifetime" at +0x594 (kind 0x4); "approachAngle"
 * at +0x598 (kind 0x4); "enterCt" at +0x59c (kind 0x1); "param" at +0x5a0 (kind 0xa);
 * "enableFuncName" at +0x5a4 (kind 0xa); "enableFuncArg" at +0x5a8 (kind 0xa); "enableFuncResult"
 * at +0x5b0 (kind 0x0); "enableFuncValidTime" at +0x5ac (kind 0x4); "pulseViewRatio" at +0x5b4
 * (kind 0x4); "status" at +0x5b8 (kind 0x1, flags 0x3, on the table statusNames); "relativeAngle"
 * at +0x5bc (kind 0x4, flags 0x3); "ratio" at +0x5c0 (kind 0x4, flags 0x3); "refRatio" at +0x5c8
 * (kind 0x4, flags 0x3); "distance" at +0x5cc (kind 0x4, flags 0x3); "timer" at +0x5d0 (kind 0x4,
 * flags 0x3); "validTimer" at +0x5d4 (kind 0x4, flags 0x2); "ct" at +0x5d8 (kind 0x1, flags 0x2);
 * then the registry's entry (0x6848e5) */
void FUN_00681d50()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58136c0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("id", false), noTypeName(), 0x580);
        fields.push(field);
        field.set(0x4, 0x0, Name("priority", false), noTypeName(), 0x584);
        fields.push(field);
        Object016c7020 &validFlagsTable = validFlagsNames058136d8();
        if (validFlagsTable.size() == 0) {
            validFlagsTable.set(Name("Cancel"), 0, 0, 0);
            validFlagsTable.set(Name("Lifetime"), 1, 0, 0);
            validFlagsTable.set(Name("RefDir"), 2, 0, 0);
            validFlagsTable.set(Name("CutIn"), 3, 0, 0);
            validFlagsTable.set(Name("OnFunc"), 4, 0, 0);
            validFlagsTable.set(Name("Narrow"), 5, 0, 0);
            validFlagsTable.set(Name("PulseView"), 6, 0, 0);
            validFlagsTable.set(Name("CheckTrico"), 7, 0, 0);
        }
        field.setNamed(0x1, 0x0, &validFlagsTable, Name("validFlags", false), 0x588);
        fields.push(field);
        Object016c7020 &commandTable = commandNames05813800();
        if (commandTable.size() == 0) {
            commandTable.set(Name("InvalidPulseView"), 0, 0, 0);
            commandTable.set(Name("DirectNarrowWarp"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &commandTable, Name("command", false), 0x58c);
        fields.push(field);
        field.set(0xa, 0x0, Name("directNarrowWarpObjName", false), noTypeName(), 0x590);
        fields.push(field);
        field.set(0x4, 0x0, Name("lifetime", false), noTypeName(), 0x594);
        fields.push(field);
        field.set(0x4, 0x0, Name("approachAngle", false), noTypeName(), 0x598);
        fields.push(field);
        field.set(0x1, 0x0, Name("enterCt", false), noTypeName(), 0x59c);
        fields.push(field);
        field.set(0xa, 0x0, Name("param", false), noTypeName(), 0x5a0);
        fields.push(field);
        field.set(0xa, 0x0, Name("enableFuncName", false), noTypeName(), 0x5a4);
        fields.push(field);
        field.set(0xa, 0x0, Name("enableFuncArg", false), noTypeName(), 0x5a8);
        fields.push(field);
        field.set(0x0, 0x0, Name("enableFuncResult", false), noTypeName(), 0x5b0);
        fields.push(field);
        field.set(0x4, 0x0, Name("enableFuncValidTime", false), noTypeName(), 0x5ac);
        fields.push(field);
        field.set(0x4, 0x0, Name("pulseViewRatio", false), noTypeName(), 0x5b4);
        fields.push(field);
        Object016c7020 &statusTable = statusNames05813928();
        if (statusTable.size() == 0) {
            statusTable.set(Name("In"), 0, 0, 0);
            statusTable.set(Name("MoveDir"), 1, 0, 0);
            statusTable.set(Name("RodDir"), 2, 0, 0);
            statusTable.set(Name("FuncFalse"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x3, &statusTable, Name("status", false), 0x5b8);
        fields.push(field);
        field.set(0x4, 0x3, Name("relativeAngle", false), noTypeName(), 0x5bc);
        fields.push(field);
        field.set(0x4, 0x3, Name("ratio", false), noTypeName(), 0x5c0);
        fields.push(field);
        field.set(0x4, 0x3, Name("refRatio", false), noTypeName(), 0x5c8);
        fields.push(field);
        field.set(0x4, 0x3, Name("distance", false), noTypeName(), 0x5cc);
        fields.push(field);
        field.set(0x4, 0x3, Name("timer", false), noTypeName(), 0x5d0);
        fields.push(field);
        field.set(0x4, 0x2, Name("validTimer", false), noTypeName(), 0x5d4);
        fields.push(field);
        field.set(0x1, 0x2, Name("ct", false), noTypeName(), 0x5d8);
        fields.push(field);
        fields.lock.unlock();
        D_58136c0 = FUN_00cbb0e0(D_5945a38, gameCameraVolumeName(), volumeName().index, 0x5f0,
                                 &fields, 0x100, FUN_00681b50, FUN_00681d40, 0, 0);
    }
    D_16dc090 = saved;
}
