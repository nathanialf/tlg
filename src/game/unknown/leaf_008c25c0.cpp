/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016cac28.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_008c2460.cpp, leaf_008c25b0.cpp, leaf_008e1f30.cpp, leaf_008e20a0.cpp, leaf_008e3ca0.cpp,
 * leaf_008e3df0.cpp, leaf_00b1ef30.cpp, leaf_00b1f090.cpp, leaf_008ee780.cpp, leaf_008ee8e0.cpp,
 * leaf_00b1ebf0.cpp, leaf_00b1ed50.cpp, leaf_008e39f0.cpp, leaf_008e3b40.cpp, leaf_00b1e4d0.cpp,
 * leaf_00b1e620.cpp, leaf_008bef40.cpp, leaf_008bf120.cpp, leaf_008bf290.cpp, leaf_008bf4a0.cpp,
 * leaf_008c0fe0.cpp, leaf_008c1130.cpp, leaf_008c1320.cpp, leaf_008c14a0.cpp, leaf_008c1650.cpp,
 * leaf_008c17b0.cpp, leaf_008c1940.cpp, leaf_008c1ac0.cpp, leaf_008c0cd0.cpp, leaf_008c0e50.cpp,
 * leaf_008c0230.cpp, leaf_008c03e0.cpp, leaf_008c05b0.cpp, leaf_008c0760.cpp, leaf_008c09f0.cpp,
 * leaf_008c0b80.cpp, leaf_008edda0.cpp, leaf_008edf00.cpp, leaf_008c1e70.cpp, leaf_008c1ff0.cpp,
 * FUN_00b1bff0, not yet written, leaf_00b1c1f0.cpp, leaf_008e2730.cpp, leaf_008e28c0.cpp,
 * leaf_008c2140.cpp, leaf_008c22d0.cpp, leaf_00b1b9f0.cpp, leaf_00b1bbe0.cpp, leaf_008eeb00.cpp,
 * leaf_008eecf0.cpp, leaf_00b1af80.cpp, leaf_00b1b100.cpp, leaf_00b1b370.cpp, leaf_00b1b560.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_008c2460(void *, const Name &name);
void FUN_008c25b0(Object00cb65f0 *object);
Object016b9108 *FUN_008e1f30(void *, const Name &name);
void FUN_008e20a0(Object00cb65f0 *object);
Object016b9108 *FUN_008e3ca0(void *, const Name &name);
void FUN_008e3df0(Object00cb65f0 *object);
Object016b9108 *FUN_00b1ef30(void *, const Name &name);
void FUN_00b1f090(Object00cb65f0 *object);
Object016b9108 *FUN_008ee780(void *, const Name &name);
void FUN_008ee8e0(Object00cb65f0 *object);
Object016b9108 *FUN_00b1ebf0(void *, const Name &name);
void FUN_00b1ed50(Object00cb65f0 *object);
Object016b9108 *FUN_008e39f0(void *, const Name &name);
void FUN_008e3b40(Object00cb65f0 *object);
Object016b9108 *FUN_00b1e4d0(void *, const Name &name);
void FUN_00b1e620(Object00cb65f0 *object);
Object016b9108 *FUN_008bef40(void *, const Name &name);
void FUN_008bf120(Object00cb65f0 *object);
Object016b9108 *FUN_008bf290(void *, const Name &name);
void FUN_008bf4a0(Object00cb65f0 *object);
Object016b9108 *FUN_008c0fe0(void *, const Name &name);
void FUN_008c1130(Object00cb65f0 *object);
Object016b9108 *FUN_008c1320(void *, const Name &name);
void FUN_008c14a0(Object00cb65f0 *object);
Object016b9108 *FUN_008c1650(void *, const Name &name);
void FUN_008c17b0(Object00cb65f0 *object);
Object016b9108 *FUN_008c1940(void *, const Name &name);
void FUN_008c1ac0(Object00cb65f0 *object);
Object016b9108 *FUN_008c0cd0(void *, const Name &name);
void FUN_008c0e50(Object00cb65f0 *object);
Object016b9108 *FUN_008c0230(void *, const Name &name);
void FUN_008c03e0(Object00cb65f0 *object);
Object016b9108 *FUN_008c05b0(void *, const Name &name);
void FUN_008c0760(Object00cb65f0 *object);
Object016b9108 *FUN_008c09f0(void *, const Name &name);
void FUN_008c0b80(Object00cb65f0 *object);
Object016b9108 *FUN_008edda0(void *, const Name &name);
void FUN_008edf00(Object00cb65f0 *object);
Object016b9108 *FUN_008c1e70(void *, const Name &name);
void FUN_008c1ff0(Object00cb65f0 *object);
Object016b9108 *FUN_00b1bff0(void *, const Name &name);
void FUN_00b1c1f0(Object00cb65f0 *object);
Object016b9108 *FUN_008e2730(void *, const Name &name);
void FUN_008e28c0(Object00cb65f0 *object);
Object016b9108 *FUN_008c2140(void *, const Name &name);
void FUN_008c22d0(Object00cb65f0 *object);
Object016b9108 *FUN_00b1b9f0(void *, const Name &name);
void FUN_00b1bbe0(Object00cb65f0 *object);
Object016b9108 *FUN_008eeb00(void *, const Name &name);
void FUN_008eecf0(Object00cb65f0 *object);
Object016b9108 *FUN_00b1af80(void *, const Name &name);
void FUN_00b1b100(Object00cb65f0 *object);
Object016b9108 *FUN_00b1b370(void *, const Name &name);
void FUN_00b1b560(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of MissionCommands, MissionCommands_Break, MissionImpulse, LostVolume, MissionVolume, JumpOutVolume, MissionEntity, GuideVolume, BreakTree, BreakEvent, BreakObject, BreakObjectArray, BreakPartialObject, BreakPartialObjectArray, BreakEventLink, BreakEventScript, BreakEventScriptArray, BreakEventScriptSet, MissionScriptExt, AssociationDataPool, EntityGeneratorExt, EntityGeneratorLog, SearchObjectCache, EGIndicatorGOExt, TreasureGOExt, BarrelNameList, BarrelNameGOExt */
extern Type00503fb0 *D_581f4c0; /* derived name */
extern Type00503fb0 *D_581f4c8; /* derived name */
extern Type00503fb0 *D_581f728; /* derived name */
extern Type00503fb0 *D_5832c80; /* derived name */
extern Type00503fb0 *D_581f8d8; /* derived name */
extern Type00503fb0 *D_5832c68; /* derived name */
extern Type00503fb0 *D_581f710; /* derived name */
extern Type00503fb0 *D_5832c50; /* derived name */
extern Type00503fb0 *D_581f038; /* derived name */
extern Type00503fb0 *D_581f040; /* derived name */
extern Type00503fb0 *D_581f068; /* derived name */
extern Type00503fb0 *D_581f070; /* derived name */
extern Type00503fb0 *D_581f078; /* derived name */
extern Type00503fb0 *D_581f080; /* derived name */
extern Type00503fb0 *D_581f060; /* derived name */
extern Type00503fb0 *D_581f048; /* derived name */
extern Type00503fb0 *D_581f050; /* derived name */
extern Type00503fb0 *D_581f058; /* derived name */
extern Type00503fb0 *D_581f8c0; /* derived name */
extern Type00503fb0 *D_581f4a8; /* derived name */
extern Type00503fb0 *D_5832a88; /* derived name */
extern Type00503fb0 *D_581f4d0; /* derived name */
extern Type00503fb0 *D_581f4b0; /* derived name */
extern Type00503fb0 *D_5832a80; /* derived name */
extern Type00503fb0 *D_581f8f0; /* derived name */
extern Type00503fb0 *D_5832a50; /* derived name */
extern Type00503fb0 *D_5832a58; /* derived name */

/* derived names: guarded name statics (0x581f500 (guard 0x581f4f8), 0x57c93b0 (guard 0x57c93a8),
 * 0x581f510 (guard 0x581f508), 0x57cd9e0 (guard 0x57cd9d8), 0x57c9dc8 (guard 0x57c9dc0), 0x581f738
 * (guard 0x581f730), 0x5832db8 (guard 0x5832db0), 0x57cae20 (guard 0x57cae18), 0x581f8e8 (guard
 * 0x581f8e0), 0x5832c78 (guard 0x5832c70), 0x57ca868 (guard 0x57ca860), 0x581f720 (guard
 * 0x581f718), 0x5832c60 (guard 0x5832c58), 0x581f0a0 (guard 0x581f098), 0x581f0c0 (guard
 * 0x581f0b8), 0x581f090 (guard 0x581f088), 0x581f100 (guard 0x581f0f8), 0x581f110 (guard
 * 0x581f108), 0x581f120 (guard 0x581f118), 0x581f4a0 (guard 0x581f498), 0x581f288 (guard
 * 0x581f280), 0x581f2c8 (guard 0x581f2c0), 0x581f338 (guard 0x581f330), 0x581f8d0 (guard
 * 0x581f8c8), 0x57ca3b8 (guard 0x57ca3b0), 0x581f4e0 (guard 0x581f4d8), 0x57ca878 (guard
 * 0x57ca870), 0x581f520 (guard 0x581f518), 0x5832b08 (guard 0x5832b00), 0x581f4f0 (guard
 * 0x581f4e8), 0x5832a98 (guard 0x5832a90), 0x581b778 (guard 0x581b770), 0x581f900 (guard
 * 0x581f8f8), 0x5832a68 (guard 0x5832a60), 0x5832a78 (guard 0x5832a70)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &missionCommandsName() /* derived name */
{
    static Name D_581f500("MissionCommands", false);
    return D_581f500;
}

inline const Name &taskName() /* derived name */
{
    static Name D_57c93b0("Task", false);
    return D_57c93b0;
}

inline const Name &missionCommandsBreakName() /* derived name */
{
    static Name D_581f510("MissionCommands_Break", false);
    return D_581f510;
}

inline const Name &rigidBodyExtName() /* derived name */
{
    static Name D_57cd9e0("RigidBodyExt", false);
    return D_57cd9e0;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &missionImpulseName() /* derived name */
{
    static Name D_581f738("MissionImpulse", false);
    return D_581f738;
}

inline const Name &lostVolumeName() /* derived name */
{
    static Name D_5832db8("LostVolume", false);
    return D_5832db8;
}

inline const Name &volumeName() /* derived name */
{
    static Name D_57cae20("Volume", false);
    return D_57cae20;
}

inline const Name &missionVolumeName() /* derived name */
{
    static Name D_581f8e8("MissionVolume", false);
    return D_581f8e8;
}

inline const Name &jumpOutVolumeName() /* derived name */
{
    static Name D_5832c78("JumpOutVolume", false);
    return D_5832c78;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &missionEntityName() /* derived name */
{
    static Name D_581f720("MissionEntity", false);
    return D_581f720;
}

inline const Name &guideVolumeName() /* derived name */
{
    static Name D_5832c60("GuideVolume", false);
    return D_5832c60;
}

inline const Name &breakEventName() /* derived name */
{
    static Name D_581f0a0("BreakEvent", false);
    return D_581f0a0;
}

inline const Name &breakObjectName() /* derived name */
{
    static Name D_581f0c0("BreakObject", false);
    return D_581f0c0;
}

inline const Name &breakTreeName() /* derived name */
{
    static Name D_581f090("BreakTree", false);
    return D_581f090;
}

inline const Name &breakObjectArrayName() /* derived name */
{
    static Name D_581f100("BreakObjectArray", false);
    return D_581f100;
}

inline const Name &breakPartialObjectArrayName() /* derived name */
{
    static Name D_581f110("BreakPartialObjectArray", false);
    return D_581f110;
}

inline const Name &breakEventLinkName() /* derived name */
{
    static Name D_581f120("BreakEventLink", false);
    return D_581f120;
}

inline const Name &breakPartialObjectName() /* derived name */
{
    static Name D_581f4a0("BreakPartialObject", false);
    return D_581f4a0;
}

inline const Name &breakEventScriptName() /* derived name */
{
    static Name D_581f288("BreakEventScript", false);
    return D_581f288;
}

inline const Name &breakEventScriptArrayName() /* derived name */
{
    static Name D_581f2c8("BreakEventScriptArray", false);
    return D_581f2c8;
}

inline const Name &breakEventScriptSetName() /* derived name */
{
    static Name D_581f338("BreakEventScriptSet", false);
    return D_581f338;
}

inline const Name &missionScriptExtName() /* derived name */
{
    static Name D_581f8d0("MissionScriptExt", false);
    return D_581f8d0;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

inline const Name &associationDataPoolName() /* derived name */
{
    static Name D_581f4e0("AssociationDataPool", false);
    return D_581f4e0;
}

inline const Name &gameObjectExtName() /* derived name */
{
    static Name D_57ca878("GameObjectExt", false);
    return D_57ca878;
}

inline const Name &entityGeneratorLogName() /* derived name */
{
    static Name D_581f520("EntityGeneratorLog", false);
    return D_581f520;
}

inline const Name &entityGeneratorExtName() /* derived name */
{
    static Name D_5832b08("EntityGeneratorExt", false);
    return D_5832b08;
}

inline const Name &searchObjectCacheName() /* derived name */
{
    static Name D_581f4f0("SearchObjectCache", false);
    return D_581f4f0;
}

inline const Name &eGIndicatorGOExtName() /* derived name */
{
    static Name D_5832a98("EGIndicatorGOExt", false);
    return D_5832a98;
}

inline const Name &indicatorGOExtName() /* derived name */
{
    static Name D_581b778("IndicatorGOExt", false);
    return D_581b778;
}

inline const Name &treasureGOExtName() /* derived name */
{
    static Name D_581f900("TreasureGOExt", false);
    return D_581f900;
}

inline const Name &barrelNameListName() /* derived name */
{
    static Name D_5832a68("BarrelNameList", false);
    return D_5832a68;
}

inline const Name &barrelNameGOExtName() /* derived name */
{
    static Name D_5832a78("BarrelNameGOExt", false);
    return D_5832a78;
}

/* derived names: the named values of "lostFlags": guarded static tables (0x5832c90, guard
 * 0x5832c88, vtable 0x16c7020; each registered with its destructor through __cxa_atexit) */
inline Object016c7020 &lostFlagsNames05832c90() /* derived name */
{
    static Object016c7020 D_5832c90;
    return D_5832c90;
}

/* derived names: the named values of "flag": guarded static tables (0x581f0d0, guard 0x581f0c8,
 * vtable 0x16c72e0; each registered with its destructor through __cxa_atexit) */
inline Object016c72e0 &flagNames0581f0d0() /* derived name */
{
    static Object016c72e0 D_581f0d0;
    return D_581f0d0;
}

/* derived names: the named values of "feature": guarded static tables (0x581f378, guard 0x581f370,
 * vtable 0x16c7020; each registered with its destructor through __cxa_atexit) */
inline Object016c7020 &featureNames0581f378() /* derived name */
{
    static Object016c7020 D_581f378;
    return D_581f378;
}

/* derived names: the named values of "commandOp": guarded static tables (0x581f348, guard
 * 0x581f340, vtable 0x16c72e0; each registered with its destructor through __cxa_atexit) */
inline Object016c72e0 &commandOpNames0581f348() /* derived name */
{
    static Object016c72e0 D_581f348;
    return D_581f348;
}

/* derived names: the named values of "flag", "feature": guarded static tables (0x581f130, guard
 * 0x581f128, vtable 0x16c72e0; 0x581f160, guard 0x581f158, vtable 0x16c7020; each registered with
 * its destructor through __cxa_atexit) */
inline Object016c72e0 &flagNames0581f130() /* derived name */
{
    static Object016c72e0 D_581f130;
    return D_581f130;
}

inline Object016c7020 &featureNames0581f160() /* derived name */
{
    static Object016c7020 D_581f160;
    return D_581f160;
}

/* derived names: the named values of "flag": guarded static tables (0x581f298, guard 0x581f290,
 * vtable 0x16c72e0; each registered with its destructor through __cxa_atexit) */
inline Object016c72e0 &flagNames0581f298() /* derived name */
{
    static Object016c72e0 D_581f298;
    return D_581f298;
}

/* derived names: the named values of "flag", "commandOp": guarded static tables (0x581f2d8, guard
 * 0x581f2d0, vtable 0x16c72e0; 0x581f308, guard 0x581f300, vtable 0x16c72e0; each registered with
 * its destructor through __cxa_atexit) */
inline Object016c72e0 &flagNames0581f2d8() /* derived name */
{
    static Object016c72e0 D_581f2d8;
    return D_581f2d8;
}

inline Object016c72e0 &commandOpNames0581f308() /* derived name */
{
    static Object016c72e0 D_581f308;
    return D_581f308;
}

/* derived names: the named values of "gentype": guarded static tables (0x5832aa8, guard 0x5832aa0,
 * vtable 0x16cac28; each registered with its destructor through __cxa_atexit) */
inline Object016cac28 &gentypeNames05832aa8() /* derived name */
{
    static Object016cac28 D_5832aa8;
    return D_5832aa8;
}

/* derived names: the registration of the class "MissionCommands" under "Task" (0x268 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x8c2845) */
inline void registerMissionCommands()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581f4c0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_581f4c0 = FUN_00cbb0e0(D_5945a38, missionCommandsName(), taskName().index, 0x268, &fields,
                                 0x100, FUN_008c2460, FUN_008c25b0, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "MissionCommands_Break" under "Task" (0x98 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x8c2b95) */
inline void registerMissionCommandsBreak()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581f4c8) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_581f4c8 = FUN_00cbb0e0(D_5945a38, missionCommandsBreakName(), taskName().index, 0x98,
                                 &fields, 0x100, FUN_008e1f30, FUN_008e20a0, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "MissionImpulse" under "Object" (0xb0 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "bodyA" at +0x30 (kind 0xc, flags 0x20007); "bodyB" at +0x38 (kind 0xc, flags
 * 0x20007); "attributeA" at +0x40 (kind 0x0, flags 0x3); "attributeB" at +0x44 (kind 0x0, flags
 * 0x3); "isNewManifold" at +0x48 (kind 0x0, flags 0x3); "numContacts" at +0x4c (kind 0x1, flags
 * 0x3); "contact_points" at +0x50 (kind 0x6, flags 0x10003); "contact_normals" at +0x68 (kind 0x6,
 * flags 0x10003); "overlap" at +0x80 (kind 0x4, flags 0x10003); "impulses" at +0x98 (kind 0x4,
 * flags 0x10003); then the registry's entry (0x8c3db9) */
inline void registerMissionImpulse()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581f728) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x20007, Name("bodyA", false), rigidBodyExtName(), 0x30);
        fields.push(field);
        field.set(0xc, 0x20007, Name("bodyB", false), rigidBodyExtName(), 0x38);
        fields.push(field);
        field.set(0x0, 0x3, Name("attributeA", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x0, 0x3, Name("attributeB", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x0, 0x3, Name("isNewManifold", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x1, 0x3, Name("numContacts", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x6, 0x10003, Name("contact_points", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x6, 0x10003, Name("contact_normals", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x4, 0x10003, Name("overlap", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x4, 0x10003, Name("impulses", false), noTypeName(), 0x98);
        fields.push(field);
        fields.lock.unlock();
        D_581f728 = FUN_00cbb0e0(D_5945a38, missionImpulseName(), D_5949950[0].index, 0xb0, &fields,
                                 0x100, FUN_008e3ca0, FUN_008e3df0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "LostVolume" under "Volume" (0x590 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "LostFlags" at +0x588 (kind 0x1), on the table lostFlagsNames05832c90; then the
 * registry's entry (0x8c4561) */
inline void registerLostVolume()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5832c80) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &lostFlagsTable = lostFlagsNames05832c90();
        if (lostFlagsTable.size() == 0) {
            lostFlagsTable.set(Name("player"), 0, 0, 0);
            lostFlagsTable.set(Name("soldier"), 1, 0, 0);
            lostFlagsTable.set(Name("vanish"), 2, 0, 0);
            lostFlagsTable.set(Name("condor"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &lostFlagsTable, Name("LostFlags", false), 0x588);
        fields.push(field);
        fields.lock.unlock();
        D_5832c80 = FUN_00cbb0e0(D_5945a38, lostVolumeName(), volumeName().index, 0x590, &fields,
                                 0x100, FUN_00b1ef30, FUN_00b1f090, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "MissionVolume" under "Volume" (0x590 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "info" at +0x588 (kind 0xa); then the registry's entry (0x8c4aa9) */
inline void registerMissionVolume()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581f8d8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("info", false), noTypeName(), 0x588);
        fields.push(field);
        fields.lock.unlock();
        D_581f8d8 = FUN_00cbb0e0(D_5945a38, missionVolumeName(), volumeName().index, 0x590, &fields,
                                 0x100, FUN_008ee780, FUN_008ee8e0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "JumpOutVolume" under "Volume" (0x590 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "duration" at +0x588 (kind 0x4); then the registry's entry (0x8c4fe9) */
inline void registerJumpOutVolume()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5832c68) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("duration", false), noTypeName(), 0x588);
        fields.push(field);
        fields.lock.unlock();
        D_5832c68 = FUN_00cbb0e0(D_5945a38, jumpOutVolumeName(), volumeName().index, 0x590, &fields,
                                 0x100, FUN_00b1ebf0, FUN_00b1ed50, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "MissionEntity" under "Entity" (0x250 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "refObject" at +0x240 (kind 0xc, flags 0x2); "refEntity" at +0x238 (kind 0xc, flags
 * 0x2); then the registry's entry (0x8c5608) */
inline void registerMissionEntity()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581f710) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x2, Name("refObject", false), D_5949950[0], 0x240);
        fields.push(field);
        field.set(0xc, 0x2, Name("refEntity", false), entityName(), 0x238);
        fields.push(field);
        fields.lock.unlock();
        D_581f710 = FUN_00cbb0e0(D_5945a38, missionEntityName(), entityName().index, 0x250, &fields,
                                 0x100, FUN_008e39f0, FUN_008e3b40, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "GuideVolume" under "Volume" (0x5c0 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "Usage" at +0x588 (kind 0xa); "strings" at +0x590 (kind 0xa, flags 0x10000);
 * "values" at +0x5a8 (kind 0x4, flags 0x10000); then the registry's entry (0x8c5e39) */
inline void registerGuideVolume()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5832c50) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("Usage", false), noTypeName(), 0x588);
        fields.push(field);
        field.set(0xa, 0x10000, Name("strings", false), noTypeName(), 0x590);
        fields.push(field);
        field.set(0x4, 0x10000, Name("values", false), noTypeName(), 0x5a8);
        fields.push(field);
        fields.lock.unlock();
        D_5832c50 = FUN_00cbb0e0(D_5945a38, guideVolumeName(), volumeName().index, 0x5c0, &fields,
                                 0x100, FUN_00b1e4d0, FUN_00b1e620, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BreakTree" under "Object" (0x70 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "goal" at +0x28 (kind 0xc, flags 0x10000); "events" at +0x40 (kind 0xc, flags
 * 0x10000); "objects" at +0x58 (kind 0xc, flags 0x10000); then the registry's entry (0x8c6667) */
inline void registerBreakTree()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581f038) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10000, Name("goal", false), breakEventName(), 0x28);
        fields.push(field);
        field.set(0xc, 0x10000, Name("events", false), breakEventName(), 0x40);
        fields.push(field);
        field.set(0xc, 0x10000, Name("objects", false), breakObjectName(), 0x58);
        fields.push(field);
        fields.lock.unlock();
        D_581f038 = FUN_00cbb0e0(D_5945a38, breakTreeName(), D_5949950[0].index, 0x70, &fields,
                                 0x100, FUN_008bef40, FUN_008bf120, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BreakEvent" under "Object" (0xc8 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "flag" at +0x24 (kind 0x0, flags 0x2), on the table flagNames0581f0d0; "startPoint"
 * at +0x28 (kind 0x0); "eventName" at +0x2c (kind 0xa); "previous" at +0x30 (kind 0xc, flags
 * 0x10004); "previous_name" at +0x48 (kind 0xa, flags 0x10003); "object" at +0x60 (kind 0xc);
 * "object_array" at +0x68 (kind 0xc); "partial_array" at +0x70 (kind 0xc); "links" at +0x78 (kind
 * 0xc, flags 0x10000); "callback_enter" at +0x90 (kind 0xc); "callback_enter_after" at +0x98 (kind
 * 0xc); "action" at +0xa0 (kind 0xc); "callback_leave" at +0xa8 (kind 0xc); "sound_enter" at +0xb0
 * (kind 0xc); "sound_action" at +0xb8 (kind 0xc); "sound_leave" at +0xc0 (kind 0xc); then the
 * registry's entry (0x8c816c) */
inline void registerBreakEvent()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581f040) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c72e0 &flagTable = flagNames0581f0d0();
        if (flagTable.size() == 0) {
            flagTable.add(Name("Enter"), 0);
            flagTable.add(Name("DoNotEnter"), 1);
        }
        field.setNamed(0x0, 0x2, &flagTable, Name("flag", false), 0x24);
        fields.push(field);
        field.set(0x0, 0x0, Name("startPoint", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0xa, 0x0, Name("eventName", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0xc, 0x10004, Name("previous", false), breakEventName(), 0x30);
        fields.push(field);
        field.set(0xa, 0x10003, Name("previous_name", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0xc, 0x0, Name("object", false), breakObjectName(), 0x60);
        fields.push(field);
        field.set(0xc, 0x0, Name("object_array", false), breakObjectArrayName(), 0x68);
        fields.push(field);
        field.set(0xc, 0x0, Name("partial_array", false), breakPartialObjectArrayName(), 0x70);
        fields.push(field);
        field.set(0xc, 0x10000, Name("links", false), breakEventLinkName(), 0x78);
        fields.push(field);
        field.set(0xc, 0x0, Name("callback_enter", false), D_5949950[0], 0x90);
        fields.push(field);
        field.set(0xc, 0x0, Name("callback_enter_after", false), D_5949950[0], 0x98);
        fields.push(field);
        field.set(0xc, 0x0, Name("action", false), D_5949950[0], 0xa0);
        fields.push(field);
        field.set(0xc, 0x0, Name("callback_leave", false), D_5949950[0], 0xa8);
        fields.push(field);
        field.set(0xc, 0x0, Name("sound_enter", false), D_5949950[0], 0xb0);
        fields.push(field);
        field.set(0xc, 0x0, Name("sound_action", false), D_5949950[0], 0xb8);
        fields.push(field);
        field.set(0xc, 0x0, Name("sound_leave", false), D_5949950[0], 0xc0);
        fields.push(field);
        fields.lock.unlock();
        D_581f040 = FUN_00cbb0e0(D_5945a38, breakEventName(), D_5949950[0].index, 0xc8, &fields,
                                 0x100, FUN_008bf290, FUN_008bf4a0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BreakObject" under "Object" (0x38 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "fileName" at +0x2c (kind 0xa); "id" at +0x28 (kind 0x1); "pivotCommand" at +0x30
 * (kind 0xa); "feature" at +0x24 (kind 0x1), on the table featureNames0581f378; then the registry's
 * entry (0x8c8bd1) */
inline void registerBreakObject()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581f068) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("fileName", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x1, 0x0, Name("id", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0xa, 0x0, Name("pivotCommand", false), noTypeName(), 0x30);
        fields.push(field);
        Object016c7020 &featureTable = featureNames0581f378();
        if (featureTable.size() == 0)
            featureTable.set(Name("NoCopy_TR"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &featureTable, Name("feature", false), 0x24);
        fields.push(field);
        fields.lock.unlock();
        D_581f068 = FUN_00cbb0e0(D_5945a38, breakObjectName(), D_5949950[0].index, 0x38, &fields,
                                 0x100, FUN_008c0fe0, FUN_008c1130, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BreakObjectArray" under "Object" (0x48 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "arrayName" at +0x40 (kind 0xa); "objects" at +0x28 (kind 0xc, flags 0x10004); then
 * the registry's entry (0x8c923d) */
inline void registerBreakObjectArray()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581f070) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("arrayName", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0xc, 0x10004, Name("objects", false), breakObjectName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_581f070 = FUN_00cbb0e0(D_5945a38, breakObjectArrayName(), D_5949950[0].index, 0x48,
                                 &fields, 0x100, FUN_008c1320, FUN_008c14a0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BreakPartialObject" under "BreakObject" (0x40
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local array
 * under the array's lock: "subType" at +0x34 (kind 0xa); "subName" at +0x38 (kind 0xa); then the
 * registry's entry (0x8c98e7) */
inline void registerBreakPartialObject()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581f078) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("subType", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0xa, 0x0, Name("subName", false), noTypeName(), 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_581f078 = FUN_00cbb0e0(D_5945a38, breakPartialObjectName(), breakObjectName().index, 0x40,
                                 &fields, 0x100, FUN_008c1650, FUN_008c17b0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BreakPartialObjectArray" under "Object" (0x48
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local array
 * under the array's lock: "arrayName" at +0x40 (kind 0xa); "objects" at +0x28 (kind 0xc, flags
 * 0x10004); then the registry's entry (0x8c9f4d) */
inline void registerBreakPartialObjectArray()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581f080) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("arrayName", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0xc, 0x10004, Name("objects", false), breakPartialObjectName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_581f080 = FUN_00cbb0e0(D_5945a38, breakPartialObjectArrayName(), D_5949950[0].index, 0x48,
                                 &fields, 0x100, FUN_008c1940, FUN_008c1ac0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BreakEventLink" under "Object" (0x58 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "commandOp" at +0x34 (kind 0x0), on the table commandOpNames0581f348; "delay_frame"
 * at +0x50 (kind 0x1); "destination" at +0x28 (kind 0xc, flags 0x4); "destination_name" at +0x30
 * (kind 0xa, flags 0x3); "scripts" at +0x38 (kind 0xc, flags 0x10000); then the registry's entry
 * (0x8caac8) */
inline void registerBreakEventLink()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581f060) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c72e0 &commandOpTable = commandOpNames0581f348();
        if (commandOpTable.size() == 0) {
            commandOpTable.add(Name("And"), 0);
            commandOpTable.add(Name("Or"), 1);
        }
        field.setNamed(0x0, 0x0, &commandOpTable, Name("commandOp", false), 0x34);
        fields.push(field);
        field.set(0x1, 0x0, Name("delay_frame", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0xc, 0x4, Name("destination", false), D_5949950[0], 0x28);
        fields.push(field);
        field.set(0xa, 0x3, Name("destination_name", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0xc, 0x10000, Name("scripts", false), D_5949950[0], 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_581f060 = FUN_00cbb0e0(D_5945a38, breakEventLinkName(), D_5949950[0].index, 0x58, &fields,
                                 0x100, FUN_008c0cd0, FUN_008c0e50, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BreakEventScript" under "Object" (0x60 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "flag" at +0x24 (kind 0x0, flags 0x2), on the table flagNames0581f130; "feature" at
 * +0x28 (kind 0x1), on the table featureNames0581f160; "command" at +0x2c (kind 0xa); "strings" at
 * +0x30 (kind 0xa, flags 0x10000); "values" at +0x48 (kind 0x4, flags 0x10000); then the registry's
 * entry (0x8cb7d0) */
inline void registerBreakEventScript()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581f048) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c72e0 &flagTable = flagNames0581f130();
        if (flagTable.size() == 0) {
            flagTable.add(Name("Evaluate"), 0);
            flagTable.add(Name("Skip"), 1);
        }
        field.setNamed(0x0, 0x2, &flagTable, Name("flag", false), 0x24);
        fields.push(field);
        Object016c7020 &featureTable = featureNames0581f160();
        if (featureTable.size() == 0)
            featureTable.set(Name("Negate"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &featureTable, Name("feature", false), 0x28);
        fields.push(field);
        field.set(0xa, 0x0, Name("command", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0xa, 0x10000, Name("strings", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x10000, Name("values", false), noTypeName(), 0x48);
        fields.push(field);
        fields.lock.unlock();
        D_581f048 = FUN_00cbb0e0(D_5945a38, breakEventScriptName(), D_5949950[0].index, 0x60,
                                 &fields, 0x100, FUN_008c0230, FUN_008c03e0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BreakEventScriptArray" under "Object" (0x58 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "flag" at +0x24 (kind 0x0, flags 0x2), on the table flagNames0581f298; "scripts" at
 * +0x28 (kind 0xc, flags 0x10000); "routes" at +0x40 (kind 0xa, flags 0x10000); then the registry's
 * entry (0x8cc0f0) */
inline void registerBreakEventScriptArray()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581f050) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c72e0 &flagTable = flagNames0581f298();
        if (flagTable.size() == 0) {
            flagTable.add(Name("Evaluate"), 0);
            flagTable.add(Name("Skip"), 1);
        }
        field.setNamed(0x0, 0x2, &flagTable, Name("flag", false), 0x24);
        fields.push(field);
        field.set(0xc, 0x10000, Name("scripts", false), breakEventScriptName(), 0x28);
        fields.push(field);
        field.set(0xa, 0x10000, Name("routes", false), noTypeName(), 0x40);
        fields.push(field);
        fields.lock.unlock();
        D_581f050 = FUN_00cbb0e0(D_5945a38, breakEventScriptArrayName(), D_5949950[0].index, 0x58,
                                 &fields, 0x100, FUN_008c05b0, FUN_008c0760, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BreakEventScriptSet" under "Object" (0x48 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "flag" at +0x24 (kind 0x0, flags 0x2), on the table flagNames0581f2d8; "commandOp"
 * at +0x28 (kind 0x0), on the table commandOpNames0581f308; "scripts" at +0x30 (kind 0xc, flags
 * 0x10000); then the registry's entry (0x8ccab2) */
inline void registerBreakEventScriptSet()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581f058) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c72e0 &flagTable = flagNames0581f2d8();
        if (flagTable.size() == 0) {
            flagTable.add(Name("Evaluate"), 0);
            flagTable.add(Name("Skip"), 1);
        }
        field.setNamed(0x0, 0x2, &flagTable, Name("flag", false), 0x24);
        fields.push(field);
        Object016c72e0 &commandOpTable = commandOpNames0581f308();
        if (commandOpTable.size() == 0) {
            commandOpTable.add(Name("And"), 0);
            commandOpTable.add(Name("Or"), 1);
        }
        field.setNamed(0x0, 0x0, &commandOpTable, Name("commandOp", false), 0x28);
        fields.push(field);
        field.set(0xc, 0x10000, Name("scripts", false), D_5949950[0], 0x30);
        fields.push(field);
        fields.lock.unlock();
        D_581f058 = FUN_00cbb0e0(D_5945a38, breakEventScriptSetName(), D_5949950[0].index, 0x48,
                                 &fields, 0x100, FUN_008c09f0, FUN_008c0b80, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "MissionScriptExt" under "EntityExt" (0x60 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "connected" at +0x3c (kind 0x0, flags 0x13); "nowFlag" at +0x34 (kind 0x1, flags
 * 0x13); "onInitialize" at +0x44 (kind 0xa); "suspend" at +0x40 (kind 0x0, flags 0x12); "onRestart"
 * at +0x48 (kind 0xa, flags 0x12); "onEnter" at +0x4c (kind 0xa, flags 0x12); "onAction" at +0x50
 * (kind 0xa, flags 0x12); "onLeave" at +0x54 (kind 0xa, flags 0x12); "activeFlg" at +0x5c (kind
 * 0x0, flags 0x13); then the registry's entry (0x8cdbf9) */
inline void registerMissionScriptExt()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581f8c0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x13, Name("connected", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x1, 0x13, Name("nowFlag", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0xa, 0x0, Name("onInitialize", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x0, 0x12, Name("suspend", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0xa, 0x12, Name("onRestart", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0xa, 0x12, Name("onEnter", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0xa, 0x12, Name("onAction", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0xa, 0x12, Name("onLeave", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x0, 0x13, Name("activeFlg", false), noTypeName(), 0x5c);
        fields.push(field);
        fields.lock.unlock();
        D_581f8c0 = FUN_00cbb0e0(D_5945a38, missionScriptExtName(), entityExtName().index, 0x60,
                                 &fields, 0x100, FUN_008edda0, FUN_008edf00, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "AssociationDataPool" under "Object" (0x40 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "associationDatas" at +0x28 (kind 0xc, flags 0x10000); then the registry's entry
 * (0x8ce032) */
inline void registerAssociationDataPool()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581f4a8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10000, Name("associationDatas", false), D_5949950[0], 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_581f4a8 = FUN_00cbb0e0(D_5945a38, associationDataPoolName(), D_5949950[0].index, 0x40,
                                 &fields, 0x100, FUN_008c1e70, FUN_008c1ff0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "EntityGeneratorExt" under "EntityExt" (0xb8 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "source_goe" at +0x98 (kind 0xc, flags 0x2); "gen_type" at +0x48 (kind 0x0), on the
 * table gentypeNames05832aa8; "signal" at +0x3c (kind 0x0); "gen_func" at +0x4c (kind 0xa);
 * "gen_path" at +0x50 (kind 0xa); "gen_param_str" at +0x58 (kind 0xa, flags 0x10000);
 * "gen_param_val" at +0x70 (kind 0x0, flags 0x10000); "suspend" at +0x44 (kind 0x0, flags 0x2);
 * "skip" at +0x40 (kind 0x0, flags 0x3); "log" at +0x88 (kind 0xc, flags 0x3); then the registry's
 * entry (0x8cf7d4) */
inline void registerEntityGeneratorExt()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5832a88) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x2, Name("source_goe", false), gameObjectExtName(), 0x98);
        fields.push(field);
        Object016cac28 &gentypeTable = gentypeNames05832aa8();
        if (gentypeTable.size() == 0) {
            gentypeTable.add(Name("Simple"), 0);
            gentypeTable.add(Name("Limit"), 1);
            gentypeTable.add(Name("Limit_PP"), 2);
            gentypeTable.add(Name("SignalWhenLost"), 3);
            gentypeTable.add(Name("Signal"), 4);
            gentypeTable.add(Name("Signal_W"), 5);
            gentypeTable.add(Name("Signal_WithoutFirstEvent"), 6);
            gentypeTable.add(Name("SimpleIndexed"), 7);
        }
        field.setNamed(0x0, 0x0, &gentypeTable, Name("gen_type", false), 0x48);
        fields.push(field);
        field.set(0x0, 0x0, Name("signal", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0xa, 0x0, Name("gen_func", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0xa, 0x0, Name("gen_path", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0xa, 0x10000, Name("gen_param_str", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x0, 0x10000, Name("gen_param_val", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x0, 0x2, Name("suspend", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x0, 0x3, Name("skip", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0xc, 0x3, Name("log", false), entityGeneratorLogName(), 0x88);
        fields.push(field);
        fields.lock.unlock();
        D_5832a88 = FUN_00cbb0e0(D_5945a38, entityGeneratorExtName(), entityExtName().index, 0xb8,
                                 &fields, 0x100, FUN_00b1bff0, FUN_00b1c1f0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "EntityGeneratorLog" under "Object" (0x48 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "generatorName" at +0x24 (kind 0xa, flags 0x3); "countNow" at +0x28 (kind 0x0,
 * flags 0x3); "countTotal" at +0x2c (kind 0x0, flags 0x3); "scene_root" at +0x30 (kind 0xc, flags
 * 0x10003); then the registry's entry (0x8d0159) */
inline void registerEntityGeneratorLog()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581f4d0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x3, Name("generatorName", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x0, 0x3, Name("countNow", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x0, 0x3, Name("countTotal", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0xc, 0x10003, Name("scene_root", false), entityName(), 0x30);
        fields.push(field);
        fields.lock.unlock();
        D_581f4d0 = FUN_00cbb0e0(D_5945a38, entityGeneratorLogName(), D_5949950[0].index, 0x48,
                                 &fields, 0x100, FUN_008e2730, FUN_008e28c0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SearchObjectCache" under "Object" (0x48 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "frames" at +0x28 (kind 0x0, flags 0x1); "words" at +0x24 (kind 0xa, flags 0x1);
 * "objects" at +0x30 (kind 0xa, flags 0x10001); then the registry's entry (0x8d0933) */
inline void registerSearchObjectCache()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581f4b0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x1, Name("frames", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0xa, 0x1, Name("words", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0xa, 0x10001, Name("objects", false), noTypeName(), 0x30);
        fields.push(field);
        fields.lock.unlock();
        D_581f4b0 = FUN_00cbb0e0(D_5945a38, searchObjectCacheName(), D_5949950[0].index, 0x48,
                                 &fields, 0x100, FUN_008c2140, FUN_008c22d0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "EGIndicatorGOExt" under "IndicatorGOExt" (0xb0
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x8d0d05) */
inline void registerEGIndicatorGOExt()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5832a80) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5832a80 = FUN_00cbb0e0(D_5945a38, eGIndicatorGOExtName(), indicatorGOExtName().index,
                                 0xb0, &fields, 0x100, FUN_00b1b9f0, FUN_00b1bbe0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "TreasureGOExt" under "GameObjectExt" (0xa0 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x8d1055) */
inline void registerTreasureGOExt()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581f8f0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_581f8f0 = FUN_00cbb0e0(D_5945a38, treasureGOExtName(), gameObjectExtName().index, 0xa0,
                                 &fields, 0x100, FUN_008eeb00, FUN_008eecf0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BarrelNameList" under "Object" (0x40 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "list" at +0x28 (kind 0xa, flags 0x10000); then the registry's entry (0x8d14c3) */
inline void registerBarrelNameList()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5832a50) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x10000, Name("list", false), noTypeName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_5832a50 = FUN_00cbb0e0(D_5945a38, barrelNameListName(), D_5949950[0].index, 0x40, &fields,
                                 0x100, FUN_00b1af80, FUN_00b1b100, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BarrelNameGOExt" under "GameObjectExt" (0xa0
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x8d1895) */
inline void registerBarrelNameGOExt()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5832a58) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5832a58 = FUN_00cbb0e0(D_5945a38, barrelNameGOExtName(), gameObjectExtName().index, 0xa0,
                                 &fields, 0x100, FUN_00b1b370, FUN_00b1b560, 0, 0);
    }
    D_16dc090 = saved;
}

/* the registrations of another file's types, called out of line after the eighth registration
 * below (0x8c5fad) */
void FUN_008b2860();

// NONMATCHING: 8154/13176 in the wide mini (r80/run80.sh, after D115): first at 0x8c5935 (the
// first field of "GuideVolume"): the base compares the old name index in memory and loads it again
// after the locked increment (0x8c594f), this build loads it once before the compare (as
// leaf_00e5fd10.cpp at 0xe617ff); the rest shifted from there.
/* derived name: the registrations of "MissionCommands" and "MissionCommands_Break" and "MissionImpulse" and "LostVolume" and "MissionVolume" and "JumpOutVolume" and "MissionEntity" and "GuideVolume" and "BreakTree" and "BreakEvent" and "BreakObject" and "BreakObjectArray" and "BreakPartialObject" and "BreakPartialObjectArray" and "BreakEventLink" and "BreakEventScript" and "BreakEventScriptArray" and "BreakEventScriptSet" and "MissionScriptExt" and "AssociationDataPool" and "EntityGeneratorExt" and "EntityGeneratorLog" and "SearchObjectCache" and "EGIndicatorGOExt" and "TreasureGOExt" and "BarrelNameList" and "BarrelNameGOExt", in this order */
void FUN_008c25c0()
{
    registerMissionCommands();
    registerMissionCommandsBreak();
    registerMissionImpulse();
    registerLostVolume();
    registerMissionVolume();
    registerJumpOutVolume();
    registerMissionEntity();
    registerGuideVolume();
    FUN_008b2860();
    registerBreakTree();
    registerBreakEvent();
    registerBreakObject();
    registerBreakObjectArray();
    registerBreakPartialObject();
    registerBreakPartialObjectArray();
    registerBreakEventLink();
    registerBreakEventScript();
    registerBreakEventScriptArray();
    registerBreakEventScriptSet();
    registerMissionScriptExt();
    registerAssociationDataPool();
    registerEntityGeneratorExt();
    registerEntityGeneratorLog();
    registerSearchObjectCache();
    registerEGIndicatorGOExt();
    registerTreasureGOExt();
    registerBarrelNameList();
    registerBarrelNameGOExt();
}
