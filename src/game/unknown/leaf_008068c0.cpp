/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object016cb0c0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00806650.cpp, leaf_008068b0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00806650(void *, const Name &name);
void FUN_008068b0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of DemoState */
extern Type00503fb0 *D_581a3b8; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x581a520 (guard 0x581a518), 0x5819fd0 (guard 0x5819fc8), 0x581a6a0 (guard 0x581a698), 0x581a6b0 (guard 0x581a6a8), 0x5819d38 (guard 0x5819d30)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &demoObjAnimName() /* derived name */
{
    static Name D_581a520("DemoObjAnim", false);
    return D_581a520;
}

inline const Name &demoCharaAnimName() /* derived name */
{
    static Name D_5819fd0("DemoCharaAnim", false);
    return D_5819fd0;
}

inline const Name &demoCamAnimName() /* derived name */
{
    static Name D_581a6a0("DemoCamAnim", false);
    return D_581a6a0;
}

inline const Name &demoLightAnimName() /* derived name */
{
    static Name D_581a6b0("DemoLightAnim", false);
    return D_581a6b0;
}

inline const Name &demoStateName() /* derived name */
{
    static Name D_5819d38("DemoState", false);
    return D_5819d38;
}

/* derived names: the named values of "transCond", "caminterpType", "camflags", "camcancelFlags", "ctrlFlags": guarded static tables (0x581a6c0, guard 0x581a6b8, vtable 0x16cb0c0; 0x581a840, guard 0x581a838, vtable 0x16c73f0; 0x581a718, guard 0x581a710, vtable 0x16c7020; 0x581a878, guard 0x581a870, vtable 0x16c7020; 0x581a9a0, guard 0x581a998, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016cb0c0 &transCondNames0581a6c0() /* derived name */
{
    static Object016cb0c0 D_581a6c0;
    return D_581a6c0;
}

inline Object016c73f0 &caminterpTypeNames0581a840() /* derived name */
{
    static Object016c73f0 D_581a840;
    return D_581a840;
}

inline Object016c7020 &camflagsNames0581a718() /* derived name */
{
    static Object016c7020 D_581a718;
    return D_581a718;
}

inline Object016c7020 &camcancelFlagsNames0581a878() /* derived name */
{
    static Object016c7020 D_581a878;
    return D_581a878;
}

inline Object016c7020 &ctrlFlagsNames0581a9a0() /* derived name */
{
    static Object016c7020 D_581a9a0;
    return D_581a9a0;
}

/* derived names: the registration of the class "DemoState" under "Object" (0xf8 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "stateName" at +0x24 (kind 0xa); "nextStateName" at +0x28 (kind 0xa); "regionName" at +0x2c (kind
 * 0xa); "prevFunc" at +0x30 (kind 0xa); "postFunc" at +0x34 (kind 0xa); "transFunc" at +0x38 (kind
 * 0xa); "transCond" at +0x3c (kind 0x0, on the table transCondNames); "timer" at +0x40 (kind 0x4);
 * "startFrame" at +0x44 (kind 0x1); "endFrame" at +0x48 (kind 0x1); "objAnimList" at +0x50 (kind
 * 0xc, flags 0x10000); "charaAnimList" at +0x68 (kind 0xc, flags 0x10000); "camAnimList" at +0x80
 * (kind 0xc, flags 0x10000); "lightAnimList" at +0x98 (kind 0xc, flags 0x10000); "cam_interpIn" at
 * +0xb0 (kind 0x4); "cam_interpOut" at +0xb4 (kind 0x4); "cam_interpCam" at +0xb8 (kind 0x4);
 * "cam_interpType" at +0xbc (kind 0x0, on the table caminterpTypeNames); "cam_rodPitch" at +0xc0
 * (kind 0x4); "cam_rodYaw" at +0xc4 (kind 0x4); "cam_flags" at +0xc8 (kind 0x1, on the table
 * camflagsNames); "cam_parentName" at +0xcc (kind 0xa); "cam_callbackFunc" at +0xd0 (kind 0xa);
 * "cam_cancelFlags" at +0xd4 (kind 0x1, on the table camcancelFlagsNames); "cam_cancelFunc" at
 * +0xd8 (kind 0xa); "ctrlFlags" at +0xe4 (kind 0x1, on the table ctrlFlagsNames); "wholeFrame" at
 * +0xe8 (kind 0x0, flags 0x2); "dbgStateName" at +0xf0 (kind 0xa, flags 0x2); then the registry's
 * entry (0x80a1bb) */
void FUN_008068c0()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581a3b8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016cb0c0 &transCondTable = transCondNames0581a6c0();
        if (transCondTable.size() == 0) {
            transCondTable.add(Name("Manual"), 0);
            transCondTable.add(Name("Camera"), 1);
            transCondTable.add(Name("Chara"), 2);
            transCondTable.add(Name("Obj"), 3);
            transCondTable.add(Name("Longest"), 4);
            transCondTable.add(Name("Func"), 5);
            transCondTable.add(Name("Timer"), 6);
        }
        field.set(0xa, 0x0, Name("stateName", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0xa, 0x0, Name("nextStateName", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0xa, 0x0, Name("regionName", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0xa, 0x0, Name("prevFunc", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0xa, 0x0, Name("postFunc", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0xa, 0x0, Name("transFunc", false), noTypeName(), 0x38);
        fields.push(field);
        field.setNamed(0x0, 0x0, &transCondTable, Name("transCond", false), 0x3c);
        fields.push(field);
        field.set(0x4, 0x0, Name("timer", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x1, 0x0, Name("startFrame", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x1, 0x0, Name("endFrame", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0xc, 0x10000, Name("objAnimList", false), demoObjAnimName(), 0x50);
        fields.push(field);
        field.set(0xc, 0x10000, Name("charaAnimList", false), demoCharaAnimName(), 0x68);
        fields.push(field);
        field.set(0xc, 0x10000, Name("camAnimList", false), demoCamAnimName(), 0x80);
        fields.push(field);
        field.set(0xc, 0x10000, Name("lightAnimList", false), demoLightAnimName(), 0x98);
        fields.push(field);
        Object016c7020 &camflagsTable = camflagsNames0581a718();
        if (camflagsTable.size() == 0) {
            camflagsTable.set(Name("CutIn"), 0, 0, 0);
            camflagsTable.set(Name("CutOut"), 1, 0, 0);
            camflagsTable.set(Name("RodLocal"), 2, 0, 0);
            camflagsTable.set(Name("Loop"), 3, 0, 0);
            camflagsTable.set(Name("JointNext"), 4, 0, 0);
        }
        Object016c73f0 &caminterpTypeTable = caminterpTypeNames0581a840();
        if (caminterpTypeTable.size() == 0) {
            caminterpTypeTable.add(Name("SlowIn-SlowOut"), 0);
            caminterpTypeTable.add(Name("FastIn-SlowOut"), 1);
            caminterpTypeTable.add(Name("SlowIn-FastOut"), 2);
        }
        Object016c7020 &camcancelFlagsTable = camcancelFlagsNames0581a878();
        if (camcancelFlagsTable.size() == 0) {
            camcancelFlagsTable.set(Name("OutOfVolume"), 0, 0, 0);
            camcancelFlagsTable.set(Name("Func"), 1, 0, 0);
        }
        field.set(0x4, 0x0, Name("cam_interpIn", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x4, 0x0, Name("cam_interpOut", false), noTypeName(), 0xb4);
        fields.push(field);
        field.set(0x4, 0x0, Name("cam_interpCam", false), noTypeName(), 0xb8);
        fields.push(field);
        field.setNamed(0x0, 0x0, &caminterpTypeTable, Name("cam_interpType", false), 0xbc);
        fields.push(field);
        field.set(0x4, 0x0, Name("cam_rodPitch", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0x4, 0x0, Name("cam_rodYaw", false), noTypeName(), 0xc4);
        fields.push(field);
        field.setNamed(0x1, 0x0, &camflagsTable, Name("cam_flags", false), 0xc8);
        fields.push(field);
        field.set(0xa, 0x0, Name("cam_parentName", false), noTypeName(), 0xcc);
        fields.push(field);
        field.set(0xa, 0x0, Name("cam_callbackFunc", false), noTypeName(), 0xd0);
        fields.push(field);
        field.setNamed(0x1, 0x0, &camcancelFlagsTable, Name("cam_cancelFlags", false), 0xd4);
        fields.push(field);
        field.set(0xa, 0x0, Name("cam_cancelFunc", false), noTypeName(), 0xd8);
        fields.push(field);
        Object016c7020 &ctrlFlagsTable = ctrlFlagsNames0581a9a0();
        if (ctrlFlagsTable.size() == 0) {
            ctrlFlagsTable.set(Name("Playable"), 0, 0, 0);
            ctrlFlagsTable.set(Name("ValidCondorAI"), 1, 0, 0);
            ctrlFlagsTable.set(Name("NoRegionBack"), 2, 0, 0);
            ctrlFlagsTable.set(Name("Trimming"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &ctrlFlagsTable, Name("ctrlFlags", false), 0xe4);
        fields.push(field);
        field.set(0x0, 0x2, Name("wholeFrame", false), noTypeName(), 0xe8);
        fields.push(field);
        field.set(0xa, 0x2, Name("dbgStateName", false), noTypeName(), 0xf0);
        fields.push(field);
        fields.lock.unlock();
        D_581a3b8 = FUN_00cbb0e0(D_5945a38, demoStateName(), D_5949950[0].index, 0xf8, &fields,
                                 0x100, FUN_00806650, FUN_008068b0, 0, 0);
    }
    D_16dc090 = saved;
}
