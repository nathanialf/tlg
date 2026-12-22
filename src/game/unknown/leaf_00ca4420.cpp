/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_00ca3330.cpp, leaf_00ca3340.cpp, leaf_00ca3a70.cpp, leaf_00ca3bc0.cpp, leaf_00ca3350.cpp, leaf_00ca34a0.cpp, leaf_00cb2fb0.cpp, leaf_00cb3160.cpp, leaf_00cb3170.cpp, leaf_00cb32d0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00ca3330(void *, const Name &name);
void FUN_00ca3340(Object00cb65f0 *object);
Object016b9108 *FUN_00ca3a70(void *, const Name &name);
void FUN_00ca3bc0(Object00cb65f0 *object);
Object016b9108 *FUN_00ca3350(void *, const Name &name);
void FUN_00ca34a0(Object00cb65f0 *object);
Object016b9108 *FUN_00cb2fb0(void *, const Name &name);
void FUN_00cb3160(Object00cb65f0 *object);
Object016b9108 *FUN_00cb3170(void *, const Name &name);
void FUN_00cb32d0(Object00cb65f0 *object);

Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registrations of the next types, called after the last of this file's with no creator, no deleter and
 * the flags 0x100 (0xca7467..0xca74be: `xor edi, edi; xor esi, esi; mov edx, 0x100`; the last a tail jump) */
void FUN_00cac080(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00ca91a0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00cab230(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);
void FUN_00caf910(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags);

/* derived names: the object the registration of Modifier hands the registry as its ninth argument: D_17ac7b8,
 * an 8-byte object: its vptr 0x16b8d08 alone; its class is not modelled here, so it is declared and its address passed */
class Object016b8cf8;
extern Object016b8cf8 D_17ac7b8;

/* the registered types of Modifier, ModifierGroup, ModifierTarget, WaterModifier, WaterTarget */
extern Type00503fb0 *D_5945410; /* derived name */
extern Type00503fb0 *D_5945420; /* derived name */
extern Type00503fb0 *D_5945418; /* derived name */
extern Type00503fb0 *D_5945850; /* derived name */
extern Type00503fb0 *D_5945858; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x581fc18 (guard 0x581fc10), 0x57ca3b8 (guard 0x57ca3b0), 0x581fc38 (guard 0x581fc30), 0x581b920 (guard 0x581b918), 0x581fa90 (guard 0x581fa88), 0x581fa70 (guard 0x581fa68), 0x5945868 (guard 0x5945860), 0x593a578 (guard 0x593a570), 0x5945878 (guard 0x5945870)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &modifierName() /* derived name */
{
    static Name D_581fc18("Modifier", false);
    return D_581fc18;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

inline const Name &modifierGroupName() /* derived name */
{
    static Name D_581fc38("ModifierGroup", false);
    return D_581fc38;
}

inline const Name &renderExtName() /* derived name */
{
    static Name D_581b920("RenderExt", false);
    return D_581b920;
}

inline const Name &modifierTargetName() /* derived name */
{
    static Name D_581fa90("ModifierTarget", false);
    return D_581fa90;
}

inline const Name &textureName() /* derived name */
{
    static Name D_581fa70("Texture", false);
    return D_581fa70;
}

inline const Name &waterModifierName() /* derived name */
{
    static Name D_5945868("WaterModifier", false);
    return D_5945868;
}

inline const Name &geometryBufferName() /* derived name */
{
    static Name D_593a578("GeometryBuffer", false);
    return D_593a578;
}

inline const Name &waterTargetName() /* derived name */
{
    static Name D_5945878("WaterTarget", false);
    return D_5945878;
}

/* derived names: the named values of "flags", "command": guarded static tables (0x5945430, guard 0x5945428, vtable 0x16c7020; 0x5945558, guard 0x5945550, vtable 0x16c73a8; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &flagsNames05945430() /* derived name */
{
    static Object016c7020 D_5945430;
    return D_5945430;
}

inline Object016c73a8 &commandNames05945558() /* derived name */
{
    static Object016c73a8 D_5945558;
    return D_5945558;
}

/* derived names: the registration of the class "Modifier" under "EntityExt" (0x58 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "flags" at +0x48 (kind 0x1, flags 0x0, on the table flagsNames); "command" at +0x4c (kind 0x0, flags 0x2, on the table commandNames); "active" at +0x50 (kind 0x0, flags 0x3); then the registry's entry (0xca4e13) */
inline void registerModifier()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5945410) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames05945430();
        if (flagsTable.size() == 0)
            flagsTable.set(Name("StartOnLoad"), 0, 0, 0);
        Object016c73a8 &commandTable = commandNames05945558();
        if (commandTable.size() == 0) {
            commandTable.add(Name("None"), 0);
            commandTable.add(Name("Start"), 1);
            commandTable.add(Name("Reset"), 2);
            commandTable.add(Name("Stop"), 3);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x48);
        fields.push(field);
        field.setNamed(0x0, 0x2, &commandTable, Name("command", false), 0x4c);
        fields.push(field);
        field.set(0x0, 0x3, Name("active", false), noTypeName(), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_5945410 = FUN_00cbb0e0(D_5945a38, modifierName(), entityExtName().index, 0x58, &fields,
                                 0x100, FUN_00ca3330, FUN_00ca3340, &D_17ac7b8, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "ModifierGroup" under "Object", the first of the names at 0x5949950 (0x78 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0xca517f) */
inline void registerModifierGroup()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5945420) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5945420 = FUN_00cbb0e0(D_5945a38, modifierGroupName(), D_5949950[0].index, 0x78, &fields,
                                 0x100, FUN_00ca3a70, FUN_00ca3bc0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "ModifierTarget" under "Object", the first of the names at 0x5949950 (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "target" at +0x38 (kind 0xc, flags 0x20007); then the registry's entry (0xca55ff) */
inline void registerModifierTarget()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5945418) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x20007, Name("target", false), renderExtName(), 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_5945418 = FUN_00cbb0e0(D_5945a38, modifierTargetName(), D_5949950[0].index, 0x40, &fields,
                                 0x100, FUN_00ca3350, FUN_00ca34a0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "WaterModifier" under "Modifier" (0xc0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "tessellation" at +0x54 (kind 0x5, flags 0x0); "waveLength" at +0x5c (kind 0x4, flags 0x0); "velocity" at +0x60 (kind 0x4, flags 0x0); "velDamping" at +0x64 (kind 0x5, flags 0x0); "damping" at +0x6c (kind 0x4, flags 0x0); "sharpness" at +0x70 (kind 0x4, flags 0x0); "force" at +0x74 (kind 0x5, flags 0x0); "forceFrequency" at +0x7c (kind 0x4, flags 0x0); "warmup" at +0x80 (kind 0x4, flags 0x0); "texture" at +0xb8 (kind 0xc, flags 0x13); then the registry's entry (0xca68e3) */
inline void registerWaterModifier()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5945850) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x5, 0x0, Name("tessellation", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x4, 0x0, Name("waveLength", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0x4, 0x0, Name("velocity", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x5, 0x0, Name("velDamping", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0x4, 0x0, Name("damping", false), noTypeName(), 0x6c);
        fields.push(field);
        field.set(0x4, 0x0, Name("sharpness", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x5, 0x0, Name("force", false), noTypeName(), 0x74);
        fields.push(field);
        field.set(0x4, 0x0, Name("forceFrequency", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0x4, 0x0, Name("warmup", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0xc, 0x13, Name("texture", false), textureName(), 0xb8);
        fields.push(field);
        fields.lock.unlock();
        D_5945850 = FUN_00cbb0e0(D_5945a38, waterModifierName(), modifierName().index, 0xc0,
                                 &fields, 0x100, FUN_00cb2fb0, FUN_00cb3160, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "WaterTarget" under "ModifierTarget" (0x60 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "modifier" at +0x40 (kind 0xc, flags 0x4); "gbuf" at +0x48 (kind 0xc, flags 0x13); "gridSize" at +0x50 (kind 0x5, flags 0x0); "gridOffset" at +0x58 (kind 0x5, flags 0x0); then the registry's entry (0xca72eb) */
inline void registerWaterTarget()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5945858) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x4, Name("modifier", false), waterModifierName(), 0x40);
        fields.push(field);
        field.set(0xc, 0x13, Name("gbuf", false), geometryBufferName(), 0x48);
        fields.push(field);
        field.set(0x5, 0x0, Name("gridSize", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x5, 0x0, Name("gridOffset", false), noTypeName(), 0x58);
        fields.push(field);
        fields.lock.unlock();
        D_5945858 = FUN_00cbb0e0(D_5945a38, waterTargetName(), modifierTargetName().index, 0x60,
                                 &fields, 0x100, FUN_00cb3170, FUN_00cb32d0, 0, 0);
    }
    D_16dc090 = saved;
}

// NONMATCHING: 352/2624 in its registration mini (round 2084C, c1; 12425 bytes, base 12457): only the
// three-set class (round 2072C): in the ModifierTarget segment's Name assignments the base reloads the
// old index after the lock inc (`cmp [rbp-0xac], ebx` at 0xca49b4) where this keeps it (`mov edi, ...;
// cmp edi, r14d`), 13 rows from 0xca49a0 to 0xca4a05.
/* derived name: the registrations of "Modifier" and "ModifierGroup" and "ModifierTarget" and "WaterModifier" and "WaterTarget", in this order */
void FUN_00ca4420()
{
    registerModifier();
    registerModifierGroup();
    registerModifierTarget();
    registerWaterModifier();
    registerWaterTarget();
    FUN_00cac080(0, 0, 0x100);
    FUN_00ca91a0(0, 0, 0x100);
    FUN_00cab230(0, 0, 0x100);
    FUN_00caf910(0, 0, 0x100);
}
