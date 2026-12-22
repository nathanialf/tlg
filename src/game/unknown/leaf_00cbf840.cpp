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
 * (leaf_00e8ded0.cpp, leaf_00e8e070.cpp, leaf_00e8e080.cpp, leaf_00e8e220.cpp, leaf_00e8e230.cpp, leaf_00e8e3d0.cpp, leaf_00e8e3e0.cpp, leaf_00e8e580.cpp, leaf_00e8e590.cpp, leaf_00e8e730.cpp, leaf_00e8ec20.cpp, leaf_00e8ed80.cpp, leaf_00e8e740.cpp, leaf_00e8e8a0.cpp, leaf_00e8dd60.cpp, leaf_00e8dec0.cpp, leaf_00e87bb0.cpp, leaf_00e87da0.cpp, leaf_00e8d980.cpp, leaf_00e8db00.cpp, leaf_00e82bb0.cpp, leaf_00e82d10.cpp, leaf_00ccaa30.cpp, leaf_00ccabb0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00e8ded0(void *, const Name &name);
void FUN_00e8e070(Object00cb65f0 *object);
Object016b9108 *FUN_00e8e080(void *, const Name &name);
void FUN_00e8e220(Object00cb65f0 *object);
Object016b9108 *FUN_00e8e230(void *, const Name &name);
void FUN_00e8e3d0(Object00cb65f0 *object);
Object016b9108 *FUN_00e8e3e0(void *, const Name &name);
void FUN_00e8e580(Object00cb65f0 *object);
Object016b9108 *FUN_00e8e590(void *, const Name &name);
void FUN_00e8e730(Object00cb65f0 *object);
Object016b9108 *FUN_00e8ec20(void *, const Name &name);
void FUN_00e8ed80(Object00cb65f0 *object);
Object016b9108 *FUN_00e8e740(void *, const Name &name);
void FUN_00e8e8a0(Object00cb65f0 *object);
Object016b9108 *FUN_00e8dd60(void *, const Name &name);
void FUN_00e8dec0(Object00cb65f0 *object);
Object016b9108 *FUN_00e87bb0(void *, const Name &name);
void FUN_00e87da0(Object00cb65f0 *object);
Object016b9108 *FUN_00e8d980(void *, const Name &name);
void FUN_00e8db00(Object00cb65f0 *object);
Object016b9108 *FUN_00e82bb0(void *, const Name &name);
void FUN_00e82d10(Object00cb65f0 *object);
Object016b9108 *FUN_00ccaa30(void *, const Name &name);
void FUN_00ccabb0(Object00cb65f0 *object);

/* derived names: registrations of other classes, called first (each calls 0xcbb0e0) */
void FUN_00e82e80();
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of EmissionBase, EmissionSphere, EmissionPlane, EmissionLine, EmissionBox, EmitterTexAnim, EmitterSwing, EmitterCollision, EmitterInstance, EmitterBound, EmitterRenderable, ParticleRenderExt */
extern Type00503fb0 *D_5a8d6d8; /* derived name */
extern Type00503fb0 *D_5a8d6e0; /* derived name */
extern Type00503fb0 *D_5a8d6e8; /* derived name */
extern Type00503fb0 *D_5a8d6f0; /* derived name */
extern Type00503fb0 *D_5a8d6f8; /* derived name */
extern Type00503fb0 *D_5a8d748; /* derived name */
extern Type00503fb0 *D_5a8d740; /* derived name */
extern Type00503fb0 *D_5a8d5a8; /* derived name */
extern Type00503fb0 *D_5a8d598; /* derived name */
extern Type00503fb0 *D_5a8d5a0; /* derived name */
extern Type00503fb0 *D_5a8d1e0; /* derived name */
extern Type00503fb0 *D_5945a80; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5a8d530 (guard 0x5a8d528), 0x5a8d708 (guard 0x5a8d700), 0x5a8d718 (guard 0x5a8d710), 0x5a8d728 (guard 0x5a8d720), 0x5a8d738 (guard 0x5a8d730), 0x5a8d540 (guard 0x5a8d538), 0x5a8d550 (guard 0x5a8d548), 0x5a8d560 (guard 0x5a8d558), 0x5a8d580 (guard 0x5a8d578), 0x57ca3b8 (guard 0x57ca3b0), 0x5a8d570 (guard 0x5a8d568), 0x5a8d1f8 (guard 0x5a8d1f0), 0x581b920 (guard 0x581b918), 0x5821728 (guard 0x5821720)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &emissionBaseName() /* derived name */
{
    static Name D_5a8d530("EmissionBase", false);
    return D_5a8d530;
}

inline const Name &emissionSphereName() /* derived name */
{
    static Name D_5a8d708("EmissionSphere", false);
    return D_5a8d708;
}

inline const Name &emissionPlaneName() /* derived name */
{
    static Name D_5a8d718("EmissionPlane", false);
    return D_5a8d718;
}

inline const Name &emissionLineName() /* derived name */
{
    static Name D_5a8d728("EmissionLine", false);
    return D_5a8d728;
}

inline const Name &emissionBoxName() /* derived name */
{
    static Name D_5a8d738("EmissionBox", false);
    return D_5a8d738;
}

inline const Name &emitterTexAnimName() /* derived name */
{
    static Name D_5a8d540("EmitterTexAnim", false);
    return D_5a8d540;
}

inline const Name &emitterSwingName() /* derived name */
{
    static Name D_5a8d550("EmitterSwing", false);
    return D_5a8d550;
}

inline const Name &emitterCollisionName() /* derived name */
{
    static Name D_5a8d560("EmitterCollision", false);
    return D_5a8d560;
}

inline const Name &emitterInstanceName() /* derived name */
{
    static Name D_5a8d580("EmitterInstance", false);
    return D_5a8d580;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

inline const Name &emitterBoundName() /* derived name */
{
    static Name D_5a8d570("EmitterBound", false);
    return D_5a8d570;
}

inline const Name &emitterRenderableName() /* derived name */
{
    static Name D_5a8d1f8("EmitterRenderable", false);
    return D_5a8d1f8;
}

inline const Name &renderExtName() /* derived name */
{
    static Name D_581b920("RenderExt", false);
    return D_581b920;
}

inline const Name &particleRenderExtName() /* derived name */
{
    static Name D_5821728("ParticleRenderExt", false);
    return D_5821728;
}

/* derived names: the named values of "flags", "lightingOp": guarded static tables (0x5a8d5b8, guard 0x5a8d5b0, vtable 0x16c7020; 0x5945a90, guard 0x5945a88, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &flagsNames05a8d5b8() /* derived name */
{
    static Object016c7020 D_5a8d5b8;
    return D_5a8d5b8;
}

inline Object016c7020 &lightingOpNames05945a90() /* derived name */
{
    static Object016c7020 D_5945a90;
    return D_5945a90;
}

/* derived names: the registration of the class "EmissionBase" under "Object", the first of the names at 0x5949950 (0x80 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "position" at +0x28 (kind 0x6, flags 0x0); "direction" at +0x34 (kind 0x6, flags 0x0); "coneAngles" at +0x40 (kind 0x5, flags 0x0); "speed" at +0x48 (kind 0x5, flags 0x0); "rotation" at +0x50 (kind 0x5, flags 0x0); "angularVel" at +0x58 (kind 0x5, flags 0x0); "size" at +0x60 (kind 0x5, flags 0x0); "acceleration" at +0x68 (kind 0x6, flags 0x0); "colorRand" at +0x74 (kind 0x9, flags 0x0); then the registry's entry (0xcc07e3) */
inline void registerEmissionBase()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8d6d8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x6, 0x0, Name("position", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x6, 0x0, Name("direction", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x5, 0x0, Name("coneAngles", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x5, 0x0, Name("speed", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x5, 0x0, Name("rotation", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x5, 0x0, Name("angularVel", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x5, 0x0, Name("size", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x6, 0x0, Name("acceleration", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x9, 0x0, Name("colorRand", false), noTypeName(), 0x74);
        fields.push(field);
        fields.lock.unlock();
        D_5a8d6d8 = FUN_00cbb0e0(D_5945a38, emissionBaseName(), D_5949950[0].index, 0x80, &fields,
                                 0x100, FUN_00e8ded0, FUN_00e8e070, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "EmissionSphere" under "EmissionBase" (0x80 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "radius" at +0x7c (kind 0x4, flags 0x0); then the registry's entry (0xcc0d29) */
inline void registerEmissionSphere()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8d6e0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("radius", false), noTypeName(), 0x7c);
        fields.push(field);
        fields.lock.unlock();
        D_5a8d6e0 = FUN_00cbb0e0(D_5945a38, emissionSphereName(), emissionBaseName().index, 0x80,
                                 &fields, 0x100, FUN_00e8e080, FUN_00e8e220, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "EmissionPlane" under "EmissionBase" (0x90 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "normal" at +0x7c (kind 0x6, flags 0x0); "areaSize" at +0x88 (kind 0x4, flags 0x0); then the registry's entry (0xcc13d7) */
inline void registerEmissionPlane()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8d6e8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x6, 0x0, Name("normal", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x4, 0x0, Name("areaSize", false), noTypeName(), 0x88);
        fields.push(field);
        fields.lock.unlock();
        D_5a8d6e8 = FUN_00cbb0e0(D_5945a38, emissionPlaneName(), emissionBaseName().index, 0x90,
                                 &fields, 0x100, FUN_00e8e230, FUN_00e8e3d0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "EmissionLine" under "EmissionBase" (0x88 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "vector" at +0x7c (kind 0x6, flags 0x0); then the registry's entry (0xcc1919) */
inline void registerEmissionLine()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8d6f0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x6, 0x0, Name("vector", false), noTypeName(), 0x7c);
        fields.push(field);
        fields.lock.unlock();
        D_5a8d6f0 = FUN_00cbb0e0(D_5945a38, emissionLineName(), emissionBaseName().index, 0x88,
                                 &fields, 0x100, FUN_00e8e3e0, FUN_00e8e580, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "EmissionBox" under "EmissionBase" (0x88 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "halfSize" at +0x7c (kind 0x6, flags 0x0); then the registry's entry (0xcc1e59) */
inline void registerEmissionBox()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8d6f8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x6, 0x0, Name("halfSize", false), noTypeName(), 0x7c);
        fields.push(field);
        fields.lock.unlock();
        D_5a8d6f8 = FUN_00cbb0e0(D_5945a38, emissionBoxName(), emissionBaseName().index, 0x88,
                                 &fields, 0x100, FUN_00e8e590, FUN_00e8e730, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "EmitterTexAnim" under "Object", the first of the names at 0x5949950 (0x30 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "numKeyframes" at +0x24 (kind 0x1, flags 0x0); "numOrientations" at +0x28 (kind 0x1, flags 0x0); "animSpeed" at +0x2c (kind 0x4, flags 0x0); then the registry's entry (0xcc2623) */
inline void registerEmitterTexAnim()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8d748) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x1, 0x0, Name("numKeyframes", false), noTypeName(), 0x24, 32);
        fields.push(field);
        field.set(0x1, 0x0, Name("numOrientations", false), noTypeName(), 0x28, 32);
        fields.push(field);
        field.set(0x4, 0x0, Name("animSpeed", false), noTypeName(), 0x2c, 32);
        fields.push(field);
        fields.lock.unlock();
        D_5a8d748 = FUN_00cbb0e0(D_5945a38, emitterTexAnimName(), D_5949950[0].index, 0x30, &fields,
                                 0x100, FUN_00e8ec20, FUN_00e8ed80, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "EmitterSwing" under "Object", the first of the names at 0x5949950 (0x88 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "amplitude0" at +0x24 (kind 0x6, flags 0x0); "amplitudeRange0" at +0x3c (kind 0x6, flags 0x0); "cycle0" at +0x54 (kind 0x6, flags 0x0); "cycleRange0" at +0x6c (kind 0x6, flags 0x0); "amplitude1" at +0x30 (kind 0x6, flags 0x0); "amplitudeRange1" at +0x48 (kind 0x6, flags 0x0); "cycle1" at +0x60 (kind 0x6, flags 0x0); "cycleRange1" at +0x78 (kind 0x6, flags 0x0); then the registry's entry (0xcc3585) */
inline void registerEmitterSwing()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8d740) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x6, 0x0, Name("amplitude0", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x6, 0x0, Name("amplitudeRange0", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x6, 0x0, Name("cycle0", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x6, 0x0, Name("cycleRange0", false), noTypeName(), 0x6c);
        fields.push(field);
        field.set(0x6, 0x0, Name("amplitude1", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x6, 0x0, Name("amplitudeRange1", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x6, 0x0, Name("cycle1", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x6, 0x0, Name("cycleRange1", false), noTypeName(), 0x78);
        fields.push(field);
        fields.lock.unlock();
        D_5a8d740 = FUN_00cbb0e0(D_5945a38, emitterSwingName(), D_5949950[0].index, 0x88, &fields,
                                 0x100, FUN_00e8e740, FUN_00e8e8a0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "EmitterCollision" under "Object", the first of the names at 0x5949950 (0x30 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "flags" at +0x24 (kind 0x1, flags 0x0, on the table flagsNames); "restitution" at +0x28 (kind 0x4, flags 0x0); "collidePercentage" at +0x2c (kind 0x4, flags 0x0); then the registry's entry (0xcc3e47) */
inline void registerEmitterCollision()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8d5a8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames05a8d5b8();
        if (flagsTable.size() == 0)
            flagsTable.set(Name("Enable"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x24);
        fields.push(field);
        field.set(0x4, 0x0, Name("restitution", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("collidePercentage", false), noTypeName(), 0x2c);
        fields.push(field);
        fields.lock.unlock();
        D_5a8d5a8 = FUN_00cbb0e0(D_5945a38, emitterCollisionName(), D_5949950[0].index, 0x30,
                                 &fields, 0x100, FUN_00e8dd60, FUN_00e8dec0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "EmitterInstance" under "EntityExt" (0xc0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0xcc4215) */
inline void registerEmitterInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8d598) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5a8d598 = FUN_00cbb0e0(D_5945a38, emitterInstanceName(), entityExtName().index, 0xc0,
                                 &fields, 0x100, FUN_00e87bb0, FUN_00e87da0, 0, 3);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "EmitterBound" under "Object", the first of the names at 0x5949950 (0x70 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "position" at +0x30 (kind 0x7, flags 0x0); "rotation" at +0x40 (kind 0x7, flags 0x20); "size" at +0x50 (kind 0x7, flags 0x0); "falloff" at +0x60 (kind 0x4, flags 0x0); "sensorRatio" at +0x64 (kind 0x4, flags 0x0); "sensorRadius" at +0x68 (kind 0x4, flags 0x0); then the registry's entry (0xcc4e09) */
inline void registerEmitterBound()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8d5a0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x7, 0x0, Name("position", false), noTypeName(), 0x30, 64);
        fields.push(field);
        field.set(0x7, 0x20, Name("rotation", false), noTypeName(), 0x40, 64);
        fields.push(field);
        field.set(0x7, 0x0, Name("size", false), noTypeName(), 0x50, 64);
        fields.push(field);
        field.set(0x4, 0x0, Name("falloff", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("sensorRatio", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0x4, 0x0, Name("sensorRadius", false), noTypeName(), 0x68);
        fields.push(field);
        fields.lock.unlock();
        D_5a8d5a0 = FUN_00cbb0e0(D_5945a38, emitterBoundName(), D_5949950[0].index, 0x70, &fields,
                                 0x100, FUN_00e8d980, FUN_00e8db00, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "EmitterRenderable" under "RenderExt" (0x100 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0xcc51e5) */
inline void registerEmitterRenderable()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8d1e0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5a8d1e0 = FUN_00cbb0e0(D_5945a38, emitterRenderableName(), renderExtName().index, 0x100,
                                 &fields, 0x100, FUN_00e82bb0, FUN_00e82d10, 0, 3);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "ParticleRenderExt" under "RenderExt" (0x120 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "sortID" at +0xfc (kind 0x4, flags 0x3); "lightingOp" at +0x100 (kind 0x1, flags 0x2, on the table lightingOpNames); then the registry's entry (0xcc598b) */
inline void registerParticleRenderExt()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5945a80) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x3, Name("sortID", false), noTypeName(), 0xfc);
        fields.push(field);
        Object016c7020 &lightingOpTable = lightingOpNames05945a90();
        if (lightingOpTable.size() == 0) {
            lightingOpTable.set(Name("SimpleSunShadow"), 0, 0, 0);
            lightingOpTable.set(Name("SimpleLighting"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x2, &lightingOpTable, Name("lightingOp", false), 0x100);
        fields.push(field);
        fields.lock.unlock();
        D_5945a80 = FUN_00cbb0e0(D_5945a38, particleRenderExtName(), renderExtName().index, 0x120,
                                 &fields, 0x100, FUN_00ccaa30, FUN_00ccabb0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: the registrations of "EmissionBase" and "EmissionSphere" and "EmissionPlane" and "EmissionLine" and "EmissionBox" and "EmitterTexAnim" and "EmitterSwing" and "EmitterCollision" and "EmitterInstance" and "EmitterBound" and "EmitterRenderable" and "ParticleRenderExt", in this order */
// NONMATCHING: 3551/5352 in the mini with FUN_00e82e80 and the creators (round 2074C), 25266 bytes for 25314: one registration keeps the old name index after the lock inc where the base reloads it (16 bytes), the three-set class of FUN_00cfc5d0
void FUN_00cbf840()
{
    FUN_00e82e80();
    registerEmissionBase();
    registerEmissionSphere();
    registerEmissionPlane();
    registerEmissionLine();
    registerEmissionBox();
    registerEmitterTexAnim();
    registerEmitterSwing();
    registerEmitterCollision();
    registerEmitterInstance();
    registerEmitterBound();
    registerEmitterRenderable();
    registerParticleRenderExt();
}
