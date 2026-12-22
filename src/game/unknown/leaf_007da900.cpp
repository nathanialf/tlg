/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_007d9130.cpp, leaf_007d9120.cpp, leaf_007d9450.cpp, leaf_007d9440.cpp, leaf_00b0c790.cpp, leaf_00b0c940.cpp, leaf_00b0c950.cpp, leaf_00b0cab0.cpp, leaf_00b0ccb0.cpp, leaf_00b0cca0.cpp, leaf_0138fd50.cpp, leaf_00b0d670.cpp, leaf_00b0d680.cpp, leaf_00b0d7e0.cpp, leaf_00b0d9e0.cpp, leaf_00b0d9d0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_007d8f60(void *, const Name &name);
void FUN_007d9120(Object00cb65f0 *object);
Object016b9108 *FUN_007d9220(void *, const Name &name);
void FUN_007d9440(Object00cb65f0 *object);
Object016b9108 *FUN_00b0c790(void *, const Name &name);
void FUN_00b0c940(Object00cb65f0 *object);
Object016b9108 *FUN_00b0c950(void *, const Name &name);
void FUN_00b0cab0(Object00cb65f0 *object);
Object016b9108 *FUN_00b0cac0(void *, const Name &name);
void FUN_00b0cca0(Object00cb65f0 *object);
Object016b9108 *FUN_00b0d4c0(void *, const Name &name);
void FUN_00b0d670(Object00cb65f0 *object);
Object016b9108 *FUN_00b0d680(void *, const Name &name);
void FUN_00b0d7e0(Object00cb65f0 *object);
Object016b9108 *FUN_00b0d7f0(void *, const Name &name);
void FUN_00b0d9d0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of DecalPulseRedhot, DecalPulseRedhotGroup, DecalFootPrint, DecalFootPrintDef, DecalFootPrintGroup, DecalParticleSpot, DecalParticleSpotDef, DecalParticleSpotGroup */
extern Type00503fb0 *D_5819398; /* derived name */
extern Type00503fb0 *D_58193a0; /* derived name */
extern Type00503fb0 *D_5831528; /* derived name */
extern Type00503fb0 *D_5831530; /* derived name */
extern Type00503fb0 *D_5831538; /* derived name */
extern Type00503fb0 *D_58317c0; /* derived name */
extern Type00503fb0 *D_58317c8; /* derived name */
extern Type00503fb0 *D_58317d0; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x58193b0 (guard 0x58193a8), 0x58193c0 (guard 0x58193b8), 0x57ce7a8 (guard 0x57ce7a0), 0x58194f8 (guard 0x58194f0), 0x5819508 (guard 0x5819500), 0x5831548 (guard 0x5831540), 0x5831680 (guard 0x5831678), 0x58317b8 (guard 0x58317b0), 0x58317e0 (guard 0x58317d8), 0x58317f0 (guard 0x58317e8), 0x5831928 (guard 0x5831920)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &decalPulseRedhotName() /* derived name */
{
    static Name D_58193b0("DecalPulseRedhot", false);
    return D_58193b0;
}

inline const Name &decalName() /* derived name */
{
    static Name D_58193c0("Decal", false);
    return D_58193c0;
}

inline const Name &materialDefinitionName() /* derived name */
{
    static Name D_57ce7a8("MaterialDefinition", false);
    return D_57ce7a8;
}

inline const Name &decalPulseRedhotGroupName() /* derived name */
{
    static Name D_58194f8("DecalPulseRedhotGroup", false);
    return D_58194f8;
}

inline const Name &decalGroupName() /* derived name */
{
    static Name D_5819508("DecalGroup", false);
    return D_5819508;
}

inline const Name &decalFootPrintName() /* derived name */
{
    static Name D_5831548("DecalFootPrint", false);
    return D_5831548;
}

inline const Name &decalFootPrintDefName() /* derived name */
{
    static Name D_5831680("DecalFootPrintDef", false);
    return D_5831680;
}

inline const Name &decalFootPrintGroupName() /* derived name */
{
    static Name D_58317b8("DecalFootPrintGroup", false);
    return D_58317b8;
}

inline const Name &decalParticleSpotName() /* derived name */
{
    static Name D_58317e0("DecalParticleSpot", false);
    return D_58317e0;
}

inline const Name &decalParticleSpotDefName() /* derived name */
{
    static Name D_58317f0("DecalParticleSpotDef", false);
    return D_58317f0;
}

inline const Name &decalParticleSpotGroupName() /* derived name */
{
    static Name D_5831928("DecalParticleSpotGroup", false);
    return D_5831928;
}

/* derived names: the named values of "flags", "flag", "flags", "flags": guarded static tables (0x58193d0, guard 0x58193c8, vtable 0x16c7020; 0x5831558, guard 0x5831550, vtable 0x16c7020; 0x5831690, guard 0x5831688, vtable 0x16c7020; 0x5831800, guard 0x58317f8, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &flagsNames058193d0() /* derived name */
{
    static Object016c7020 D_58193d0;
    return D_58193d0;
}

inline Object016c7020 &flagNames05831558() /* derived name */
{
    static Object016c7020 D_5831558;
    return D_5831558;
}

inline Object016c7020 &flagsNames05831690() /* derived name */
{
    static Object016c7020 D_5831690;
    return D_5831690;
}

inline Object016c7020 &flagsNames05831800() /* derived name */
{
    static Object016c7020 D_5831800;
    return D_5831800;
}

/* derived names: the registration of the class "DecalPulseRedhot" under "Decal" (0xb0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "level" at +0x98 (kind 0x4, flags 0x0); "alpha" at +0x9c (kind 0x4, flags 0x0); then the registry's entry (0x7dae77) */
inline void registerDecalPulseRedhot()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5819398) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("level", false), noTypeName(), 0x98);
        fields.push(field);
        field.set(0x4, 0x0, Name("alpha", false), noTypeName(), 0x9c);
        fields.push(field);
        fields.lock.unlock();
        D_5819398 = FUN_00cbb0e0(D_5945a38, decalPulseRedhotName(), decalName().index, 0xb0,
                                 &fields, 0x100, FUN_007d8f60, FUN_007d9120, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "DecalPulseRedhotGroup" under "DecalGroup" (0x2d0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "flags" at +0x270 (kind 0x1, flags 0x0, on the table flagsNames); "definition" at +0x278 (kind 0xc, flags 0x0); "heatingColorTime" at +0x2a4 (kind 0x4, flags 0x0); "heatingAlphaTime" at +0x2a8 (kind 0x4, flags 0x0); "coolingColorTime" at +0x2ac (kind 0x4, flags 0x0); "coolingAlphaTime" at +0x2b0 (kind 0x4, flags 0x0); "radius" at +0x294 (kind 0x4, flags 0x0); "thickness" at +0x298 (kind 0x4, flags 0x0); "occupancy" at +0x29c (kind 0x4, flags 0x0); "heatRadius" at +0x2a0 (kind 0x4, flags 0x0); "hotColor" at +0x2b4 (kind 0x9, flags 0x0); "coolColor" at +0x2bc (kind 0x9, flags 0x0); "emissive" at +0x2c4 (kind 0x4, flags 0x0); then the registry's entry (0x7dc833) */
inline void registerDecalPulseRedhotGroup()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58193a0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames058193d0();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Reset"), 0, 0, 0);
            flagsTable.set(Name("RandomRotate"), 1, 0, 0);
            flagsTable.set(Name("SaveMaterial"), 2, 0, 0);
            flagsTable.set(Name("DebugShooter"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x270);
        fields.push(field);
        field.set(0xc, 0x0, Name("definition", false), materialDefinitionName(), 0x278);
        fields.push(field);
        field.set(0x4, 0x0, Name("heatingColorTime", false), noTypeName(), 0x2a4);
        fields.push(field);
        field.set(0x4, 0x0, Name("heatingAlphaTime", false), noTypeName(), 0x2a8);
        fields.push(field);
        field.set(0x4, 0x0, Name("coolingColorTime", false), noTypeName(), 0x2ac);
        fields.push(field);
        field.set(0x4, 0x0, Name("coolingAlphaTime", false), noTypeName(), 0x2b0);
        fields.push(field);
        field.set(0x4, 0x0, Name("radius", false), noTypeName(), 0x294);
        fields.push(field);
        field.set(0x4, 0x0, Name("thickness", false), noTypeName(), 0x298);
        fields.push(field);
        field.set(0x4, 0x0, Name("occupancy", false), noTypeName(), 0x29c);
        fields.push(field);
        field.set(0x4, 0x0, Name("heatRadius", false), noTypeName(), 0x2a0);
        fields.push(field);
        field.set(0x9, 0x0, Name("hotColor", false), noTypeName(), 0x2b4);
        fields.push(field);
        field.set(0x9, 0x0, Name("coolColor", false), noTypeName(), 0x2bc);
        fields.push(field);
        field.set(0x4, 0x0, Name("emissive", false), noTypeName(), 0x2c4);
        fields.push(field);
        fields.lock.unlock();
        D_58193a0 = FUN_00cbb0e0(D_5945a38, decalPulseRedhotGroupName(), decalGroupName().index,
                                 0x2d0, &fields, 0x100, FUN_007d9220, FUN_007d9440, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "DecalFootPrint" under "Decal" (0xa0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "alpha" at +0x94 (kind 0x4, flags 0x0); then the registry's entry (0x7dcd79) */
inline void registerDecalFootPrint()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5831528) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("alpha", false), noTypeName(), 0x94);
        fields.push(field);
        fields.lock.unlock();
        D_5831528 = FUN_00cbb0e0(D_5945a38, decalFootPrintName(), decalName().index, 0xa0, &fields,
                                 0x100, FUN_00b0c790, FUN_00b0c940, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "DecalFootPrintDef" under "Object", the first of the names at 0x5949950 (0x38 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "flag" at +0x24 (kind 0x1, flags 0x0, on the table flagNames); "matDef" at +0x28 (kind 0xc, flags 0x0); "radius" at +0x30 (kind 0x4, flags 0x0); "fadeTime" at +0x34 (kind 0x4, flags 0x0); then the registry's entry (0x7dd8e5) */
inline void registerDecalFootPrintDef()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5831530) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagTable = flagNames05831558();
        if (flagTable.size() == 0) {
            flagTable.set(Name("FadeAlpha  "), 0, 0, 0);
            flagTable.set(Name("FadeAlphaTh"), 1, 0, 0);
            flagTable.set(Name("SaveMaterial"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagTable, Name("flag", false), 0x24);
        fields.push(field);
        field.set(0xc, 0x0, Name("matDef", false), materialDefinitionName(), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("radius", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("fadeTime", false), noTypeName(), 0x34);
        fields.push(field);
        fields.lock.unlock();
        D_5831530 = FUN_00cbb0e0(D_5945a38, decalFootPrintDefName(), D_5949950[0].index, 0x38,
                                 &fields, 0x100, FUN_00b0c950, FUN_00b0cab0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "DecalFootPrintGroup" under "DecalGroup" (0x290 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "flags" at +0x270 (kind 0x1, flags 0x0, on the table flagsNames); "definitions" at +0x278 (kind 0xc, flags 0x10000); then the registry's entry (0x7de099) */
inline void registerDecalFootPrintGroup()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5831538) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames05831690();
        if (flagsTable.size() == 0)
            flagsTable.set(Name("Disable"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x270);
        fields.push(field);
        field.set(0xc, 0x10000, Name("definitions", false), decalFootPrintDefName(), 0x278);
        fields.push(field);
        fields.lock.unlock();
        D_5831538 = FUN_00cbb0e0(D_5945a38, decalFootPrintGroupName(), decalGroupName().index,
                                 0x290, &fields, 0x100, FUN_00b0cac0, FUN_00b0cca0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "DecalParticleSpot" under "Decal" (0xa0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "alpha" at +0x94 (kind 0x4, flags 0x0); then the registry's entry (0x7de5d9) */
inline void registerDecalParticleSpot()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58317c0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("alpha", false), noTypeName(), 0x94);
        fields.push(field);
        fields.lock.unlock();
        D_58317c0 = FUN_00cbb0e0(D_5945a38, decalParticleSpotName(), decalName().index, 0xa0,
                                 &fields, 0x100, FUN_00b0d4c0, FUN_00b0d670, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "DecalParticleSpotDef" under "Object", the first of the names at 0x5949950 (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "matDef" at +0x28 (kind 0xc, flags 0x0); "radius" at +0x30 (kind 0x4, flags 0x0); "radiusRandWidth" at +0x34 (kind 0x4, flags 0x0); "fadeTime" at +0x38 (kind 0x4, flags 0x0); "fadeTimeRandWidth" at +0x3c (kind 0x4, flags 0x0); then the registry's entry (0x7df0d7) */
inline void registerDecalParticleSpotDef()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58317c8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x0, Name("matDef", false), materialDefinitionName(), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("radius", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x0, Name("radiusRandWidth", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("fadeTime", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("fadeTimeRandWidth", false), noTypeName(), 0x3c);
        fields.push(field);
        fields.lock.unlock();
        D_58317c8 = FUN_00cbb0e0(D_5945a38, decalParticleSpotDefName(), D_5949950[0].index, 0x40,
                                 &fields, 0x100, FUN_00b0d680, FUN_00b0d7e0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "DecalParticleSpotGroup" under "DecalGroup" (0x290 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "flags" at +0x270 (kind 0x1, flags 0x0, on the table flagsNames); "definitions" at +0x278 (kind 0xc, flags 0x10000); then the registry's entry (0x7df889) */
inline void registerDecalParticleSpotGroup()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58317d0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames05831800();
        if (flagsTable.size() == 0)
            flagsTable.set(Name("Disable"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x270);
        fields.push(field);
        field.set(0xc, 0x10000, Name("definitions", false), decalParticleSpotDefName(), 0x278);
        fields.push(field);
        fields.lock.unlock();
        D_58317d0 = FUN_00cbb0e0(D_5945a38, decalParticleSpotGroupName(), decalGroupName().index,
                                 0x290, &fields, 0x100, FUN_00b0d7f0, FUN_00b0d9d0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: the registrations of "DecalPulseRedhot" and "DecalPulseRedhotGroup" and "DecalFootPrint" and "DecalFootPrintDef" and "DecalFootPrintGroup" and "DecalParticleSpot" and "DecalParticleSpotDef" and "DecalParticleSpotGroup", in this order */
void FUN_007da900()
{
    registerDecalPulseRedhot();
    registerDecalPulseRedhotGroup();
    registerDecalFootPrint();
    registerDecalFootPrintDef();
    registerDecalFootPrintGroup();
    registerDecalParticleSpot();
    registerDecalParticleSpotDef();
    registerDecalParticleSpotGroup();
}
