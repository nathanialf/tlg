/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016cb078.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_007dfa30.cpp, leaf_007dfb80.cpp, leaf_007f4020.cpp, leaf_007f41c0.cpp, FUN_007f46d0, not
 * yet written, leaf_007f48b0.cpp, leaf_00805a40.cpp, leaf_00805ba0.cpp, FUN_00805d90, not yet
 * written, leaf_00805f70.cpp, leaf_00806360.cpp, leaf_008064e0.cpp, leaf_008064f0.cpp,
 * leaf_00806640.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_007dfa30(void *, const Name &name);
void FUN_007dfb80(Object00cb65f0 *object);
Object016b9108 *FUN_007f4020(void *, const Name &name);
void FUN_007f41c0(Object00cb65f0 *object);
Object016b9108 *FUN_007f46d0(void *, const Name &name);
void FUN_007f48b0(Object00cb65f0 *object);
Object016b9108 *FUN_00805a40(void *, const Name &name);
void FUN_00805ba0(Object00cb65f0 *object);
Object016b9108 *FUN_00805d90(void *, const Name &name);
void FUN_00805f70(Object00cb65f0 *object);
Object016b9108 *FUN_00806360(void *, const Name &name);
void FUN_008064e0(Object00cb65f0 *object);
Object016b9108 *FUN_008064f0(void *, const Name &name);
void FUN_00806640(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of DemoManager, DemoUseObj, DemoUseChara, DemoObjAnim, DemoCharaAnim, DemoCamAnim, DemoLightAnim */
extern Type00503fb0 *D_5819510; /* derived name */
extern Type00503fb0 *D_58199e8; /* derived name */
extern Type00503fb0 *D_58199f0; /* derived name */
extern Type00503fb0 *D_581a398; /* derived name */
extern Type00503fb0 *D_581a3a0; /* derived name */
extern Type00503fb0 *D_581a3a8; /* derived name */
extern Type00503fb0 *D_581a3b0; /* derived name */

/* derived names: guarded name statics (0x5819520 (guard 0x5819518), 0x580e628 (guard 0x580e620),
 * 0x57c9dc8 (guard 0x57c9dc0), 0x58198a8 (guard 0x58198a0), 0x57c93b0 (guard 0x57c93a8), 0x57ca868
 * (guard 0x57ca860), 0x5819a18 (guard 0x5819a10), 0x57ca858 (guard 0x57ca850), 0x5819a28 (guard
 * 0x5819a20), 0x57fbe50 (guard 0x57fbe48), 0x57fbe80 (guard 0x57fbe78), 0x57fbe60 (guard
 * 0x57fbe58), 0x581a520 (guard 0x581a518), 0x5819fd0 (guard 0x5819fc8), 0x581a6a0 (guard
 * 0x581a698), 0x581a6b0 (guard 0x581a6a8)), each registered with Name's destructor 0x1331800 */
inline const Name &demoUseCharaName() /* derived name */
{
    static Name D_5819520("DemoUseChara", false);
    return D_5819520;
}

inline const Name &animationGraphName() /* derived name */
{
    static Name D_580e628("AnimationGraph", false);
    return D_580e628;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &demoManagerName() /* derived name */
{
    static Name D_58198a8("DemoManager", false);
    return D_58198a8;
}

inline const Name &taskName() /* derived name */
{
    static Name D_57c93b0("Task", false);
    return D_57c93b0;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &instanceCtxName() /* derived name */
{
    static Name D_5819a18("InstanceCtx", false);
    return D_5819a18;
}

inline const Name &sceneRootName() /* derived name */
{
    static Name D_57ca858("SceneRoot", false);
    return D_57ca858;
}

inline const Name &demoUseObjName() /* derived name */
{
    static Name D_5819a28("DemoUseObj", false);
    return D_5819a28;
}

inline const Name &animationAssociationDataName() /* derived name */
{
    static Name D_57fbe50("AnimationAssociationData", false);
    return D_57fbe50;
}

inline const Name &paAssociationDataName() /* derived name */
{
    static Name D_57fbe80("PaAssociationData", false);
    return D_57fbe80;
}

inline const Name &ragdollAssociationDataName() /* derived name */
{
    static Name D_57fbe60("RagdollAssociationData", false);
    return D_57fbe60;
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

/* derived names: the named values of "cmdToScript", "flags", "dbgFlags": guarded static tables
 * (0x5819530, guard 0x5819528, vtable 0x16c7020; 0x5819658, guard 0x5819650, vtable 0x16c7020;
 * 0x5819780, guard 0x5819778, vtable 0x16c7020; each registered with its destructor through
 * __cxa_atexit) */
inline Object016c7020 &cmdToScriptNames05819530() /* derived name */
{
    static Object016c7020 D_5819530;
    return D_5819530;
}

inline Object016c7020 &flagsNames05819658() /* derived name */
{
    static Object016c7020 D_5819658;
    return D_5819658;
}

inline Object016c7020 &dbgFlagsNames05819780() /* derived name */
{
    static Object016c7020 D_5819780;
    return D_5819780;
}

/* derived names: the named values of "objCharaType", "flags": guarded static tables (0x5819a48,
 * guard 0x5819a40, vtable 0x16cb078; 0x5819a98, guard 0x5819a90, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016cb078 &objCharaTypeNames05819a48() /* derived name */
{
    static Object016cb078 D_5819a48;
    return D_5819a48;
}

inline Object016c7020 &flagsNames05819a98() /* derived name */
{
    static Object016c7020 D_5819a98;
    return D_5819a98;
}

/* derived names: the named values of "assetType", "flags": guarded static tables (0x581a3c8, guard
 * 0x581a3c0, vtable 0x16c72e0; 0x581a3f8, guard 0x581a3f0, vtable 0x16c7020; each registered with
 * its destructor through __cxa_atexit) */
inline Object016c72e0 &assetTypeNames0581a3c8() /* derived name */
{
    static Object016c72e0 D_581a3c8;
    return D_581a3c8;
}

inline Object016c7020 &flagsNames0581a3f8() /* derived name */
{
    static Object016c7020 D_581a3f8;
    return D_581a3f8;
}

/* derived names: the named values of "assetType", "flags": guarded static tables (0x581a548, guard
 * 0x581a540, vtable 0x16c72e0; 0x581a578, guard 0x581a570, vtable 0x16c7020; each registered with
 * its destructor through __cxa_atexit) */
inline Object016c72e0 &assetTypeNames0581a548() /* derived name */
{
    static Object016c72e0 D_581a548;
    return D_581a548;
}

inline Object016c7020 &flagsNames0581a578() /* derived name */
{
    static Object016c7020 D_581a578;
    return D_581a578;
}

/* derived names: the registration of the class "DemoUseObj" under "Object" (0x120 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "objName" at +0x24 (kind 0xa); "instanceName" at +0x28 (kind 0xa); "childName" at
 * +0x2c (kind 0xa); "childInstanceName" at +0x30 (kind 0xa); "stateMachineName" at +0x34 (kind
 * 0xa); "breakObjectName" at +0x38 (kind 0xa); "isPlayExtraTrack" at +0x3c (kind 0x0); "obj" at
 * +0x40 (kind 0xc, flags 0x12); "instance" at +0x48 (kind 0xc, flags 0x12); "child" at +0x50 (kind
 * 0xc, flags 0x12); "childInstance" at +0x58 (kind 0xc, flags 0x12); "stateMachine" at +0x60 (kind
 * 0xc, flags 0x12); "propName" at +0xb0 (kind 0xa, flags 0x2); "propName2" at +0xd8 (kind 0xa,
 * flags 0x2); "propName3" at +0x100 (kind 0xa, flags 0x2); "graphCmd" at +0xb4 (kind 0xa, flags
 * 0x2); "graphCmd2" at +0xdc (kind 0xa, flags 0x2); "graphCmd3" at +0x104 (kind 0xa, flags 0x2);
 * then the registry's entry (0x7e446d) */
inline void registerDemoUseObj()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_58199e8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("objName", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0xa, 0x0, Name("instanceName", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0xa, 0x0, Name("childName", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0xa, 0x0, Name("childInstanceName", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0xa, 0x0, Name("stateMachineName", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0xa, 0x0, Name("breakObjectName", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x0, 0x0, Name("isPlayExtraTrack", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0xc, 0x12, Name("obj", false), entityName(), 0x40);
        fields.push(field);
        field.set(0xc, 0x12, Name("instance", false), instanceCtxName(), 0x48);
        fields.push(field);
        field.set(0xc, 0x12, Name("child", false), entityName(), 0x50);
        fields.push(field);
        field.set(0xc, 0x12, Name("childInstance", false), instanceCtxName(), 0x58);
        fields.push(field);
        field.set(0xc, 0x12, Name("stateMachine", false), sceneRootName(), 0x60);
        fields.push(field);
        field.set(0xa, 0x2, Name("propName", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0xa, 0x2, Name("propName2", false), noTypeName(), 0xd8);
        fields.push(field);
        field.set(0xa, 0x2, Name("propName3", false), noTypeName(), 0x100);
        fields.push(field);
        field.set(0xa, 0x2, Name("graphCmd", false), noTypeName(), 0xb4);
        fields.push(field);
        field.set(0xa, 0x2, Name("graphCmd2", false), noTypeName(), 0xdc);
        fields.push(field);
        field.set(0xa, 0x2, Name("graphCmd3", false), noTypeName(), 0x104);
        fields.push(field);
        fields.lock.unlock();
        D_58199e8 = FUN_00cbb0e0(D_5945a38, demoUseObjName(), D_5949950[0].index, 0x120, &fields,
                                 0x100, FUN_007f4020, FUN_007f41c0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "DemoObjAnim" under "Object" (0x40 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "objName" at +0x24 (kind 0xa); "assetName" at +0x28 (kind 0xa); "assetType" at
 * +0x2c (kind 0x0), on the table assetTypeNames0581a3c8; "transitionTime" at +0x30 (kind 0x4);
 * "transitionCurve" at +0x34 (kind 0x4); "flags" at +0x38 (kind 0x1), on the table
 * flagsNames0581a3f8; "isBind" at +0x3c (kind 0x0, flags 0x1); then the registry's entry (0x7e802e)
 * */
inline void registerDemoObjAnim()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_581a398) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("objName", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0xa, 0x0, Name("assetName", false), noTypeName(), 0x28);
        fields.push(field);
        Object016c72e0 &assetTypeTable = assetTypeNames0581a3c8();
        if (assetTypeTable.size() == 0) {
            assetTypeTable.add(Name("Clip"), 0);
            assetTypeTable.add(Name("Graph"), 1);
        }
        field.setNamed(0x0, 0x0, &assetTypeTable, Name("assetType", false), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("transitionTime", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("transitionCurve", false), noTypeName(), 0x34);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames0581a3f8();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Loop"), 0, 0, 0);
            flagsTable.set(Name("World"), 1, 0, 0);
            flagsTable.set(Name("Physics"), 2, 0, 0);
            flagsTable.set(Name("JointNext"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x38);
        fields.push(field);
        field.set(0x0, 0x1, Name("isBind", false), noTypeName(), 0x3c);
        fields.push(field);
        fields.lock.unlock();
        D_581a398 = FUN_00cbb0e0(D_5945a38, demoObjAnimName(), D_5949950[0].index, 0x40, &fields,
                                 0x100, FUN_00805a40, FUN_00805ba0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "DemoCharaAnim" under "Object" (0xb0 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "objName" at +0x24 (kind 0xa); "assetType" at +0x28 (kind 0x0), on the table
 * assetTypeNames0581a548; "assetName" at +0x2c (kind 0xa); "state" at +0x30 (kind 0xa);
 * "transitionIn" at +0x34 (kind 0x4); "transitionOut" at +0x38 (kind 0x4); "flags" at +0x3c (kind
 * 0x1), on the table flagsNames0581a578; "isPlayExtraTrack" at +0x40 (kind 0x0); "assocData" at
 * +0x48 (kind 0xc); "paAssocData" at +0x50 (kind 0xc); "rdAssocData" at +0x58 (kind 0xc);
 * "rdParamName" at +0x60 (kind 0xa); "equipmentList" at +0x68 (kind 0xa, flags 0x10000); "pos" at
 * +0x80 (kind 0x7, flags 0x3); "rot" at +0x90 (kind 0x7, flags 0x23); then the registry's entry
 * (0x7e9e6c) */
inline void registerDemoCharaAnim()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_581a3a0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("objName", false), noTypeName(), 0x24);
        fields.push(field);
        Object016c72e0 &assetTypeTable = assetTypeNames0581a548();
        if (assetTypeTable.size() == 0) {
            assetTypeTable.add(Name("Clip"), 0);
            assetTypeTable.add(Name("Graph"), 1);
        }
        field.setNamed(0x0, 0x0, &assetTypeTable, Name("assetType", false), 0x28);
        fields.push(field);
        field.set(0xa, 0x0, Name("assetName", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0xa, 0x0, Name("state", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("transitionIn", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("transitionOut", false), noTypeName(), 0x38);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames0581a578();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Loop"), 0, 0, 0);
            flagsTable.set(Name("PaLite"), 1, 0, 0);
            flagsTable.set(Name("RefUseList"), 2, 0, 0);
            flagsTable.set(Name("JointNext"), 3, 0, 0);
            flagsTable.set(Name("Warp"), 4, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x3c);
        fields.push(field);
        field.set(0x0, 0x0, Name("isPlayExtraTrack", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0xc, 0x0, Name("assocData", false), animationAssociationDataName(), 0x48);
        fields.push(field);
        field.set(0xc, 0x0, Name("paAssocData", false), paAssociationDataName(), 0x50);
        fields.push(field);
        field.set(0xc, 0x0, Name("rdAssocData", false), ragdollAssociationDataName(), 0x58);
        fields.push(field);
        field.set(0xa, 0x0, Name("rdParamName", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0xa, 0x10000, Name("equipmentList", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x7, 0x3, Name("pos", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x7, 0x23, Name("rot", false), noTypeName(), 0x90);
        fields.push(field);
        fields.lock.unlock();
        D_581a3a0 = FUN_00cbb0e0(D_5945a38, demoCharaAnimName(), D_5949950[0].index, 0xb0, &fields,
                                 0x100, FUN_00805d90, FUN_00805f70, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "DemoCamAnim" under "Object" (0x40 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "animName" at +0x24 (kind 0xa); "trackFuncs" at +0x28 (kind 0xa, flags 0x10000);
 * then the registry's entry (0x7ea4c1) */
inline void registerDemoCamAnim()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_581a3a8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("animName", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0xa, 0x10000, Name("trackFuncs", false), noTypeName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_581a3a8 = FUN_00cbb0e0(D_5945a38, demoCamAnimName(), D_5949950[0].index, 0x40, &fields,
                                 0x100, FUN_00806360, FUN_008064e0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "DemoLightAnim" under "Object" (0x28 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "animName" at +0x24 (kind 0xa); then the registry's entry (0x7ea9a3) */
inline void registerDemoLightAnim()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_581a3b0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("animName", false), noTypeName(), 0x24);
        fields.push(field);
        fields.lock.unlock();
        D_581a3b0 = FUN_00cbb0e0(D_5945a38, demoLightAnimName(), D_5949950[0].index, 0x28, &fields,
                                 0x100, FUN_008064f0, FUN_00806640, 0, 0);
    }
    D_16dc090 = saved;
}

// NONMATCHING: 9101/9274 in the wide mini (r80/run80.sh): frame 0x198 where the base has 0x128
// (0x7dfc4d): the two 22-field registrations are written here in the body because as inline
// helpers they stay calls (stage 1: cost 820 over 325 after the last-call bonus). Lead (stage-1
// remarks, scratch s1898 r98): with Record002033c0::set declared in its header and defined out of
// line (as ~Record002033c0), static helpers all inline at stage 1 (DemoManager -1645, DemoUseChara
// -1990); then the helper form (r98/leaf_007dfc40.gen.cpp with the two calls) is the base's.
/* the registrations of other files' types, called out of line after the first registration
 * below (0x7e26fd, 0x7e2702) */
void FUN_008068c0();
void FUN_007f50d0();

/* derived name: the registrations of "DemoManager" and "DemoUseObj" and "DemoUseChara" and "DemoObjAnim" and "DemoCharaAnim" and "DemoCamAnim" and "DemoLightAnim", in this order */
void FUN_007dfc40()
{
    /* derived names: the registration of the class "DemoManager" under "Task" (0x2ea0 bytes), once, on
     * the heap of the table's third owner (the thread's heap switched and put back in line, as
     * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
     * array's lock: "defaultCharas" at +0xd8 (kind 0xc, flags 0x10004); "animeGraph" at +0x108 (kind
     * 0xc, flags 0x2); "animeGraphSingle" at +0x110 (kind 0xc, flags 0x2); "animeGraph_Custom" at
     * +0x118 (kind 0xc, flags 0x2); "animeGraphSingle_Custom" at +0x120 (kind 0xc, flags 0x2);
     * "equipmentList" at +0x990 (kind 0xa, flags 0x10002); "defValue" at +0x9c (kind 0xa, flags 0x3);
     * "playable" at +0x2e00 (kind 0x0, flags 0x3); "forcePlayable" at +0x2e04 (kind 0x0, flags 0x2);
     * "regionName" at +0x2e44 (kind 0xa, flags 0x3); "regionOffsetPos" at +0x2e50 (kind 0x7, flags
     * 0x2); "regionOffsetRot" at +0x2e60 (kind 0x7, flags 0x22); "Arico_MshName" at +0x2e0c (kind 0xa,
     * flags 0x3); "Arico_SklName" at +0x2e24 (kind 0xa, flags 0x3); "Soldier_MshName" at +0x2e10 (kind
     * 0xa, flags 0x3); "Soldier_SklName" at +0x2e28 (kind 0xa, flags 0x3); "cmdToScript" at +0x2e84
     * (kind 0x1, flags 0x2), on the table cmdToScriptNames05819530; "setupByScript" at +0x2e88 (kind
     * 0x0, flags 0x2); "isBoyAnimePlaying" at +0x2e8c (kind 0x0); "playingCharaNum" at +0x568 (kind
     * 0x1); "flags" at +0x2e90 (kind 0x1, flags 0x2), on the table flagsNames05819658; "dbgFlags" at
     * +0x2e94 (kind 0x1, flags 0x2), on the table dbgFlagsNames05819780; then the registry's entry
     * (0x7e2581) */
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5819510) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10004, Name("defaultCharas", false), demoUseCharaName(), 0xd8);
        fields.push(field);
        field.set(0xc, 0x2, Name("animeGraph", false), animationGraphName(), 0x108);
        fields.push(field);
        field.set(0xc, 0x2, Name("animeGraphSingle", false), animationGraphName(), 0x110);
        fields.push(field);
        field.set(0xc, 0x2, Name("animeGraph_Custom", false), animationGraphName(), 0x118);
        fields.push(field);
        field.set(0xc, 0x2, Name("animeGraphSingle_Custom", false), animationGraphName(), 0x120);
        fields.push(field);
        field.set(0xa, 0x10002, Name("equipmentList", false), noTypeName(), 0x990);
        fields.push(field);
        field.set(0xa, 0x3, Name("defValue", false), noTypeName(), 0x9c);
        fields.push(field);
        field.set(0x0, 0x3, Name("playable", false), noTypeName(), 0x2e00);
        fields.push(field);
        field.set(0x0, 0x2, Name("forcePlayable", false), noTypeName(), 0x2e04);
        fields.push(field);
        field.set(0xa, 0x3, Name("regionName", false), noTypeName(), 0x2e44);
        fields.push(field);
        field.set(0x7, 0x2, Name("regionOffsetPos", false), noTypeName(), 0x2e50);
        fields.push(field);
        field.set(0x7, 0x22, Name("regionOffsetRot", false), noTypeName(), 0x2e60);
        fields.push(field);
        field.set(0xa, 0x3, Name("Arico_MshName", false), noTypeName(), 0x2e0c);
        fields.push(field);
        field.set(0xa, 0x3, Name("Arico_SklName", false), noTypeName(), 0x2e24);
        fields.push(field);
        field.set(0xa, 0x3, Name("Soldier_MshName", false), noTypeName(), 0x2e10);
        fields.push(field);
        field.set(0xa, 0x3, Name("Soldier_SklName", false), noTypeName(), 0x2e28);
        fields.push(field);
        Object016c7020 &cmdToScriptTable = cmdToScriptNames05819530();
        if (cmdToScriptTable.size() == 0) {
            cmdToScriptTable.set(Name("GuideFadeOut"), 0, 0, 0);
            cmdToScriptTable.set(Name("GuideFadeIn"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x2, &cmdToScriptTable, Name("cmdToScript", false), 0x2e84);
        fields.push(field);
        field.set(0x0, 0x2, Name("setupByScript", false), noTypeName(), 0x2e88);
        fields.push(field);
        field.set(0x0, 0x0, Name("isBoyAnimePlaying", false), noTypeName(), 0x2e8c);
        fields.push(field);
        field.set(0x1, 0x0, Name("playingCharaNum", false), noTypeName(), 0x568);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames05819658();
        if (flagsTable.size() == 0)
            flagsTable.set(Name("Suspend"), 0, 0, 0);
        field.setNamed(0x1, 0x2, &flagsTable, Name("flags", false), 0x2e90);
        fields.push(field);
        Object016c7020 &dbgFlagsTable = dbgFlagsNames05819780();
        if (dbgFlagsTable.size() == 0) {
            dbgFlagsTable.set(Name("StateLoop"), 0, 0, 0);
            dbgFlagsTable.set(Name("DemoLoop"), 1, 0, 0);
            dbgFlagsTable.set(Name("Pause"), 2, 0, 0);
            dbgFlagsTable.set(Name("DebugPrint"), 3, 0, 0);
            dbgFlagsTable.set(Name("EditorOn"), 4, 0, 0);
        }
        field.setNamed(0x1, 0x2, &dbgFlagsTable, Name("dbgFlags", false), 0x2e94);
        fields.push(field);
        fields.lock.unlock();
        D_5819510 = FUN_00cbb0e0(D_5945a38, demoManagerName(), taskName().index, 0x2ea0, &fields,
                                 0x100, FUN_007dfa30, FUN_007dfb80, 0, 2);
    }
    D_16dc090 = saved;

    FUN_008068c0();
    FUN_007f50d0();
    registerDemoUseObj();

    /* derived names: the registration of the class "DemoUseChara" under "Object" (0x140 bytes), once,
     * on the heap of the table's third owner (the thread's heap switched and put back in line, as
     * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
     * array's lock: "objName" at +0x24 (kind 0xa); "objCharaType" at +0x28 (kind 0x0), on the table
     * objCharaTypeNames05819a48; "meshName" at +0x2c (kind 0xa); "skeletonName" at +0x30 (kind 0xa);
     * "goType" at +0x34 (kind 0xa); "goSubType" at +0x38 (kind 0xa); "pos" at +0x40 (kind 0x7); "rot"
     * at +0x50 (kind 0x7, flags 0x20); "assocData" at +0x60 (kind 0xc); "paAssocData" at +0x68 (kind
     * 0xc); "rdAssocData" at +0x70 (kind 0xc); "rdParamName" at +0x78 (kind 0xa); "flags" at +0x7c
     * (kind 0x1), on the table flagsNames05819a98; "obj" at +0x80 (kind 0xc, flags 0x12); "equipments"
     * at +0x88 (kind 0xc, flags 0x10012); "propName" at +0xc0 (kind 0xa, flags 0x2); "propName2" at
     * +0xe8 (kind 0xa, flags 0x2); "propName3" at +0x110 (kind 0xa, flags 0x2); "graphCmd" at +0xc4
     * (kind 0xa, flags 0x2); "graphCmd2" at +0xec (kind 0xa, flags 0x2); "graphCmd3" at +0x114 (kind
     * 0xa, flags 0x2); "isWarp" at +0x130 (kind 0x0); then the registry's entry (0x7e6eae) */
    saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_58199f0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("objName", false), noTypeName(), 0x24);
        fields.push(field);
        Object016cb078 &objCharaTypeTable = objCharaTypeNames05819a48();
        if (objCharaTypeTable.size() == 0) {
            objCharaTypeTable.add(Name("Default"), 0);
            objCharaTypeTable.add(Name("Arico"), 1);
            objCharaTypeTable.add(Name("Soldier"), 2);
            objCharaTypeTable.add(Name("Anyone"), 3);
            objCharaTypeTable.add(Name("Stage"), 4);
            objCharaTypeTable.add(Name("GameObj"), 5);
        }
        field.setNamed(0x0, 0x0, &objCharaTypeTable, Name("objCharaType", false), 0x28);
        fields.push(field);
        field.set(0xa, 0x0, Name("meshName", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0xa, 0x0, Name("skeletonName", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0xa, 0x0, Name("goType", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0xa, 0x0, Name("goSubType", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x7, 0x0, Name("pos", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x7, 0x20, Name("rot", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0xc, 0x0, Name("assocData", false), animationAssociationDataName(), 0x60);
        fields.push(field);
        field.set(0xc, 0x0, Name("paAssocData", false), paAssociationDataName(), 0x68);
        fields.push(field);
        field.set(0xc, 0x0, Name("rdAssocData", false), ragdollAssociationDataName(), 0x70);
        fields.push(field);
        field.set(0xa, 0x0, Name("rdParamName", false), noTypeName(), 0x78);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames05819a98();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Hide"), 0, 0, 0);
            flagsTable.set(Name("ConnectToRegion"), 1, 0, 0);
            flagsTable.set(Name("CondorVolume"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x7c);
        fields.push(field);
        field.set(0xc, 0x12, Name("obj", false), entityName(), 0x80);
        fields.push(field);
        field.set(0xc, 0x10012, Name("equipments", false), entityName(), 0x88);
        fields.push(field);
        field.set(0xa, 0x2, Name("propName", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0xa, 0x2, Name("propName2", false), noTypeName(), 0xe8);
        fields.push(field);
        field.set(0xa, 0x2, Name("propName3", false), noTypeName(), 0x110);
        fields.push(field);
        field.set(0xa, 0x2, Name("graphCmd", false), noTypeName(), 0xc4);
        fields.push(field);
        field.set(0xa, 0x2, Name("graphCmd2", false), noTypeName(), 0xec);
        fields.push(field);
        field.set(0xa, 0x2, Name("graphCmd3", false), noTypeName(), 0x114);
        fields.push(field);
        field.set(0x0, 0x0, Name("isWarp", false), noTypeName(), 0x130);
        fields.push(field);
        fields.lock.unlock();
        D_58199f0 = FUN_00cbb0e0(D_5945a38, demoUseCharaName(), D_5949950[0].index, 0x140, &fields,
                                 0x100, FUN_007f46d0, FUN_007f48b0, 0, 0);
    }
    D_16dc090 = saved;
    registerDemoObjAnim();
    registerDemoCharaAnim();
    registerDemoCamAnim();
    registerDemoLightAnim();
}
