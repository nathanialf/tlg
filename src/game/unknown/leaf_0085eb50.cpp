/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016af0f8.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object016cad60.h"
#include "tlg_game_object016cc130.h"
#include "tlg_game_object016cc170.h"
#include "tlg_game_object016ce718.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"
#include "tlg_game_text0086b850.h"

/* derived name: where a member stands in its class, as the member's address in
 * an object at 0. INFERRED from the two loops that register an array's
 * elements: the offset is kept in 64 bits (add r14, 0x18 at 0x86167e; mov
 * eax, 0x70 and add qword [rbp-0x1a0], 0x18 at 0x864363 and 0x8645a8) and
 * only its low half stored (0x861568), which an address turned into a number
 * gives and an offset worked out in integers, the compiler's own offsetof
 * among them, does not */
#define MEMBER_OFFSET(type, member) reinterpret_cast<size_t>(&static_cast<type *>(0)->member)

/* derived names: the footwear a sound effect is chosen by, its three values
 * named "none", "sandal" and "shoe" by the switch of FUN_0085eb50's loop over
 * them (0x861470 to 0x8614aa); the loop counts in a 64-bit word (`inc r12;
 * add r14, 0x18; cmp r12, 3` at 0x86167b) and switches on the value
 * (`cmp r12d, 2` at 0x861470) */
enum Footwear0085eb50 {
    FOOTWEAR_NONE,
    FOOTWEAR_SANDAL,
    FOOTWEAR_SHOE,
    FOOTWEAR_COUNT
}; /* derived name */

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_0085e930.cpp, leaf_0085e940.cpp, leaf_0085e950.cpp, leaf_0085eb40.cpp, leaf_0086a010.cpp, leaf_0086a1e0.cpp, leaf_0086e7f0.cpp, leaf_0086e940.cpp, leaf_0086e950.cpp, leaf_0086ebf0.cpp, leaf_0086b920.cpp, leaf_0086bb10.cpp, leaf_0086aae0.cpp, leaf_0086b4c0.cpp, leaf_00871730.cpp, leaf_00871920.cpp, leaf_00b0ea40.cpp, leaf_00b0ec10.cpp, leaf_0085e360.cpp, leaf_0085e5a0.cpp, leaf_0085e070.cpp, leaf_0085e1c0.cpp, leaf_0085e1d0.cpp, leaf_0085e350.cpp, leaf_008726f0.cpp, leaf_008728c0.cpp, leaf_00b0eda0.cpp, leaf_00b0ef70.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_0085e930(void *, const Name &name);
void FUN_0085e940(Object00cb65f0 *object);
Object016b9108 *FUN_0085e950(void *, const Name &name);
void FUN_0085eb40(Object00cb65f0 *object);
Object016b9108 *FUN_0086a010(void *, const Name &name);
void FUN_0086a1e0(Object00cb65f0 *object);
Object016b9108 *FUN_0086e7f0(void *, const Name &name);
void FUN_0086e940(Object00cb65f0 *object);
Object016b9108 *FUN_0086e950(void *, const Name &name);
void FUN_0086ebf0(Object00cb65f0 *object);
Object016b9108 *FUN_0086b920(void *, const Name &name);
void FUN_0086bb10(Object00cb65f0 *object);
Object016b9108 *FUN_0086aae0(void *, const Name &name);
void FUN_0086b4c0(Object00cb65f0 *object);
Object016b9108 *FUN_00871730(void *, const Name &name);
void FUN_00871920(Object00cb65f0 *object);
Object016b9108 *FUN_00b0ea40(void *, const Name &name);
void FUN_00b0ec10(Object00cb65f0 *object);
Object016b9108 *FUN_0085e360(void *, const Name &name);
void FUN_0085e5a0(Object00cb65f0 *object);
Object016b9108 *FUN_0085e070(void *, const Name &name);
void FUN_0085e1c0(Object00cb65f0 *object);
Object016b9108 *FUN_0085e1d0(void *, const Name &name);
void FUN_0085e350(Object00cb65f0 *object);
Object016b9108 *FUN_008726f0(void *, const Name &name);
void FUN_008728c0(Object00cb65f0 *object);
Object016b9108 *FUN_00b0eda0(void *, const Name &name);
void FUN_00b0ef70(Object00cb65f0 *object);

/* derived names: registrations of other classes, called first (each calls 0xcbb0e0) */
void FUN_008589d0();
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, RecordList002033c0 *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of EffectProcedure, ArrayFx, EntityFx, SoundFx_Data, SoundFx, ParticleFx, MaterialFx, VelocityFx, AngleFx, SelectableArrayFx, FxCommandObject, FxCommandObjectGroup, VibrationFx, DecalFx */
extern Type00503fb0 *D_581d9e0; /* derived name */
extern Type00503fb0 *D_581d9e8; /* derived name */
extern Type00503fb0 *D_581db28; /* derived name */
extern Type00503fb0 *D_581dff0; /* derived name */
extern Type00503fb0 *D_581dff8; /* derived name */
extern Type00503fb0 *D_581dcb0; /* derived name */
extern Type00503fb0 *D_581dc98; /* derived name */
extern Type00503fb0 *D_581e1b0; /* derived name */
extern Type00503fb0 *D_5831bc8; /* derived name */
extern Type00503fb0 *D_581d730; /* derived name */
extern Type00503fb0 *D_581d720; /* derived name */
extern Type00503fb0 *D_581d728; /* derived name */
extern Type00503fb0 *D_581e370; /* derived name */
extern Type00503fb0 *D_5831be0; /* derived name */

/* derived names: guarded name statics (0x581d9f8 (guard 0x581d9f0), 0x581ad40 (guard 0x581ad38), 0x581d9d8 (guard 0x581d9d0), 0x57c9dc8 (guard 0x57c9dc0), 0x57ca868 (guard 0x57ca860), 0x581dc90 (guard 0x581dc88), 0x581e008 (guard 0x581e000), 0x581e050 (guard 0x581e048), 0x581dea0 (guard 0x581de98), 0x581deb0 (guard 0x581dea8), 0x581dca8 (guard 0x581dca0), 0x581e368 (guard 0x581e360), 0x5831bd8 (guard 0x5831bd0), 0x581d890 (guard 0x581d888), 0x581d9c8 (guard 0x581d9c0), 0x581d850 (guard 0x581d848), 0x581e380 (guard 0x581e378), 0x581e390 (guard 0x581e388), 0x5831c20 (guard 0x5831c18)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &conditionBaseName() /* derived name */
{
    static Name D_581d9f8("ConditionBase", false);
    return D_581d9f8;
}

inline const Name &effectProcedureName() /* derived name */
{
    static Name D_581ad40("EffectProcedure", false);
    return D_581ad40;
}

inline const Name &arrayFxName() /* derived name */
{
    static Name D_581d9d8("ArrayFx", false);
    return D_581d9d8;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &entityFxName() /* derived name */
{
    static Name D_581dc90("EntityFx", false);
    return D_581dc90;
}

inline const Name &soundFxDataName() /* derived name */
{
    static Name D_581e008("SoundFx_Data", false);
    return D_581e008;
}

inline const Name &soundFxName() /* derived name */
{
    static Name D_581e050("SoundFx", false);
    return D_581e050;
}

inline const Name &tricoParticleParameterSetName() /* derived name */
{
    static Name D_581dea0("TricoParticleParameterSet", false);
    return D_581dea0;
}

inline const Name &particleFxName() /* derived name */
{
    static Name D_581deb0("ParticleFx", false);
    return D_581deb0;
}

inline const Name &materialFxName() /* derived name */
{
    static Name D_581dca8("MaterialFx", false);
    return D_581dca8;
}

inline const Name &velocityFxName() /* derived name */
{
    static Name D_581e368("VelocityFx", false);
    return D_581e368;
}

inline const Name &angleFxName() /* derived name */
{
    static Name D_5831bd8("AngleFx", false);
    return D_5831bd8;
}

inline const Name &fxCommandObjectGroupName() /* derived name */
{
    static Name D_581d890("FxCommandObjectGroup", false);
    return D_581d890;
}

inline const Name &selectableArrayFxName() /* derived name */
{
    static Name D_581d9c8("SelectableArrayFx", false);
    return D_581d9c8;
}

inline const Name &fxCommandObjectName() /* derived name */
{
    static Name D_581d850("FxCommandObject", false);
    return D_581d850;
}

inline const Name &curveDataFloatName() /* derived name */
{
    static Name D_581e380("CurveDataFloat", false);
    return D_581e380;
}

inline const Name &vibrationFxName() /* derived name */
{
    static Name D_581e390("VibrationFx", false);
    return D_581e390;
}

inline const Name &decalFxName() /* derived name */
{
    static Name D_5831c20("DecalFx", false);
    return D_5831c20;
}

/* derived names: the named values of "procedure_flags", "flags", "mode", "mode", "flags", "mode", "event", "?", "flags", "event", "flags", "func", "func", "mode": guarded static tables (0x581da08, guard 0x581da00, vtable 0x16c7020; 0x581db38, guard 0x581db30, vtable 0x16c7020; 0x581dc60, guard 0x581dc58, vtable 0x16c72e0; 0x581e018, guard 0x581e010, vtable 0x16c73f0; 0x581dcc0, guard 0x581dcb8, vtable 0x16c7020; 0x581dde8, guard 0x581dde0, vtable 0x16c73f0; 0x581de20, guard 0x581de18, vtable 0x16cc170; 0x581e1c0, guard 0x581e1b8, vtable 0x16c7020; 0x581e2e8, guard 0x581e2e0, vtable 0x16cc170; 0x581d8a0, guard 0x581d898, vtable 0x16c7020; 0x581d7b0, guard 0x581d7a8, vtable 0x16cad60; 0x581d860, guard 0x581d858, vtable 0x16c72e0; 0x5831bf0, guard 0x5831be8, vtable 0x16c72e0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &procedure_flagsNames0581da08() /* derived name */
{
    static Object016c7020 D_581da08;
    return D_581da08;
}

inline Object016c7020 &flagsNames0581db38() /* derived name */
{
    static Object016c7020 D_581db38;
    return D_581db38;
}

inline Object016c72e0 &modeNames0581dc60() /* derived name */
{
    static Object016c72e0 D_581dc60;
    return D_581dc60;
}

inline Object016c73f0 &modeNames0581e018() /* derived name */
{
    static Object016c73f0 D_581e018;
    return D_581e018;
}

inline Object016c7020 &flagsNames0581dcc0() /* derived name */
{
    static Object016c7020 D_581dcc0;
    return D_581dcc0;
}

inline Object016c73f0 &modeNames0581dde8() /* derived name */
{
    static Object016c73f0 D_581dde8;
    return D_581dde8;
}

inline Object016cc170 &eventNames0581de20() /* derived name */
{
    static Object016cc170 D_581de20;
    return D_581de20;
}

inline Object016c7020 &flagsNames0581e1c0() /* derived name */
{
    static Object016c7020 D_581e1c0;
    return D_581e1c0;
}

inline Object016cc170 &eventNames0581e2e8() /* derived name */
{
    static Object016cc170 D_581e2e8;
    return D_581e2e8;
}

inline Object016c7020 &flagsNames0581d8a0() /* derived name */
{
    static Object016c7020 D_581d8a0;
    return D_581d8a0;
}

inline Object016cad60 &funcNames0581d7b0() /* derived name */
{
    static Object016cad60 D_581d7b0;
    return D_581d7b0;
}

inline Object016c72e0 &funcNames0581d860() /* derived name */
{
    static Object016c72e0 D_581d860;
    return D_581d860;
}

inline Object016c72e0 &modeNames05831bf0() /* derived name */
{
    static Object016c72e0 D_5831bf0;
    return D_5831bf0;
}

/* derived names: the registration of the class "EffectProcedure" under "Object", the first of the names at 0x5949950 (0x58 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "conditions" at +0x28 (kind 0xc, flags 0x10000); "procedure_flags" at +0x24 (kind 0x1, flags 0x0, on the table procedure_flagsNames); then the registry's entry (0x85f1c8) */
inline void registerEffectProcedure()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581d9e0) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10000, Name("conditions", false), conditionBaseName(), 0x28);
        fields.push(field);
        Object016c7020 &procedure_flagsTable = procedure_flagsNames0581da08();
        if (procedure_flagsTable.size() == 0) {
            procedure_flagsTable.set(Name("Intercept"), 0, 0, 0);
            procedure_flagsTable.set(Name("Condition_And"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &procedure_flagsTable, Name("procedure_flags", false), 0x24);
        fields.push(field);
        fields.lock.unlock();
        D_581d9e0 = FUN_00cbb0e0(D_5945a38, effectProcedureName(), D_5949950[0].index, 0x58,
                                 &fields, 0x100, FUN_0085e930, FUN_0085e940, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "ArrayFx" under "EffectProcedure" (0x70 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "array" at +0x58 (kind 0xc, flags 0x10000); then the registry's entry (0x85f717) */
inline void registerArrayFx()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581d9e8) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10000, Name("array", false), effectProcedureName(), 0x58);
        fields.push(field);
        fields.lock.unlock();
        D_581d9e8 = FUN_00cbb0e0(D_5945a38, arrayFxName(), effectProcedureName().index, 0x70,
                                 &fields, 0x100, FUN_0085e950, FUN_0085eb40, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "EntityFx" under "EffectProcedure" (0x88 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "mode" at +0x58 (kind 0x0, flags 0x0, on the table modeNames); "flags" at +0x5c (kind 0x1, flags 0x0, on the table flagsNames); "duration" at +0x60 (kind 0x4, flags 0x0); "parentAssetName" at +0x64 (kind 0xa, flags 0x0); "resource" at +0x68 (kind 0xc, flags 0x14); "animation" at +0x70 (kind 0xc, flags 0x14); then the registry's entry (0x860550) */
inline void registerEntityFx()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581db28) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames0581db38();
        if (flagsTable.size() == 0)
            flagsTable.set(Name("AttachToParent"), 0, 0, 0);
        Object016c72e0 &modeTable = modeNames0581dc60();
        if (modeTable.size() == 0) {
            modeTable.add(Name("Generate"), 0);
            modeTable.add(Name("Simple_FootStep"), 1);
        }
        field.setNamed(0x0, 0x0, &modeTable, Name("mode", false), 0x58);
        fields.push(field);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x5c);
        fields.push(field);
        field.set(0x4, 0x0, Name("duration", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0xa, 0x0, Name("parentAssetName", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0xc, 0x14, Name("resource", false), entityName(), 0x68);
        fields.push(field);
        field.set(0xc, 0x14, Name("animation", false), entityName(), 0x70);
        fields.push(field);
        fields.lock.unlock();
        D_581db28 = FUN_00cbb0e0(D_5945a38, entityFxName(), effectProcedureName().index, 0x88,
                                 &fields, 0x100, FUN_0086a010, FUN_0086a1e0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SoundFx_Data" under "Object", the first of the names at 0x5949950 (0x30 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "sound" at +0x24 (kind 0xa, flags 0x0); "sound_path" at +0x28 (kind 0xa, flags 0x0); "soundFx" at +0x2c (kind 0xa, flags 0x0); then the registry's entry (0x860ccd) */
inline void registerSoundFx_Data()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581dff0) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("sound", false), noTypeName(), 0x24, 1);
        fields.push(field);
        field.set(0xa, 0x0, Name("sound_path", false), noTypeName(), 0x28, 1);
        fields.push(field);
        field.set(0xa, 0x0, Name("soundFx", false), noTypeName(), 0x2c, 1);
        fields.push(field);
        fields.lock.unlock();
        D_581dff0 = FUN_00cbb0e0(D_5945a38, soundFxDataName(), D_5949950[0].index, 0x30, &fields,
                                 0x100, FUN_0086e7f0, FUN_0086e940, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SoundFx" under "EffectProcedure" (0xd0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "mode" at +0x58 (kind 0x0, flags 0x0, on the table modeNames); "soldier_type_id" at +0x5c (kind 0x0, flags 0x0); for each of the three footwear types "none", "sandal", "shoe", its name formatted into a text at +0x60 + 0x18 i (kind 0xc, flags 0x10010, the loop 0x861448 to 0x861686); "check_wire" at +0xa8 (kind 0x0, flags 0x0); "req_ED" at +0xac (kind 0x0, flags 0x0); "req_DP" at +0xb0 (kind 0x0, flags 0x0); "req_DS" at +0xb4 (kind 0x0, flags 0x0); "req_MD" at +0xb8 (kind 0x4, flags 0x0); "req_DM" at +0xbc (kind 0x4, flags 0x0); "req_RR" at +0xc0 (kind 0x4, flags 0x0); "req_DR" at +0xc4 (kind 0x4, flags 0x0); "req_ST" at +0xc8 (kind 0x0, flags 0x0); then the registry's entry (0x8625a7) */
inline void registerSoundFx()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581dff8) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c73f0 &modeTable = modeNames0581e018();
        if (modeTable.size() == 0) {
            modeTable.add(Name("General"), 0);
            modeTable.add(Name("FootStep"), 1);
            modeTable.add(Name("Wind"), 2);
        }
        field.setNamed(0x0, 0x0, &modeTable, Name("mode", false), 0x58);
        fields.push(field);
        field.set(0x0, 0x0, Name("soldier_type_id", false), noTypeName(), 0x5c);
        fields.push(field);
        Text0086b850 footwear; /* derived name */
        for (size_t type = 0; type < FOOTWEAR_COUNT; ++type) {
            switch (static_cast<Footwear0085eb50>(type)) {
            case FOOTWEAR_NONE:
                footwear.format("none");
                break;
            case FOOTWEAR_SANDAL:
                footwear.format("sandal");
                break;
            case FOOTWEAR_SHOE:
                footwear.format("shoe");
                break;
            default:
                break;
            }
            field.set(0xc, 0x10010, Name(Name::intern(footwear.text)), soundFxDataName(),
                      MEMBER_OFFSET(Object016af178, references60[type]));
            fields.push(field);
        }
        field.set(0x0, 0x0, Name("check_wire", false), noTypeName(), 0xa8);
        fields.push(field);
        field.set(0x0, 0x0, Name("req_ED", false), noTypeName(), 0xac);
        fields.push(field);
        field.set(0x0, 0x0, Name("req_DP", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x0, 0x0, Name("req_DS", false), noTypeName(), 0xb4);
        fields.push(field);
        field.set(0x4, 0x0, Name("req_MD", false), noTypeName(), 0xb8);
        fields.push(field);
        field.set(0x4, 0x0, Name("req_DM", false), noTypeName(), 0xbc);
        fields.push(field);
        field.set(0x4, 0x0, Name("req_RR", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0x4, 0x0, Name("req_DR", false), noTypeName(), 0xc4);
        fields.push(field);
        field.set(0x0, 0x0, Name("req_ST", false), noTypeName(), 0xc8);
        fields.push(field);
        fields.lock.unlock();
        D_581dff8 = FUN_00cbb0e0(D_5945a38, soundFxName(), effectProcedureName().index, 0xd0,
                                 &fields, 0x100, FUN_0086e950, FUN_0086ebf0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "ParticleFx" under "EffectProcedure" (0xa0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "mode" at +0x58 (kind 0x0, flags 0x0, on the table modeNames); "flags" at +0x5c (kind 0x1, flags 0x0, on the table flagsNames); "event" at +0x60 (kind 0x0, flags 0x0, on the table eventNames); "parameterSet" at +0x68 (kind 0xc, flags 0x14); "parentAssetName" at +0x70 (kind 0xa, flags 0x0); "position" at +0x80 (kind 0x7, flags 0x0); "rotation" at +0x90 (kind 0x7, flags 0x20); then the registry's entry (0x863f1d) */
inline void registerParticleFx()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581dcb0) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames0581dcc0();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("AttachToParent"), 0, 0, 0);
            flagsTable.set(Name("ELimitedRange"), 1, 0, 0);
            flagsTable.set(Name("FitOnWaterSurface"), 2, 0, 0);
            flagsTable.set(Name("PlaceInParent"), 3, 0, 0);
            flagsTable.set(Name("PostEvent"), 4, 0, 0);
            flagsTable.set(Name("RejectLastMaterial"), 5, 0, 0);
        }
        Object016c73f0 &modeTable = modeNames0581dde8();
        if (modeTable.size() == 0) {
            modeTable.add(Name("Generate"), 0);
            modeTable.add(Name("Simple_FootStep"), 1);
            modeTable.add(Name("Pulse"), 2);
        }
        Object016cc170 &eventTable = eventNames0581de20();
        if (eventTable.size() == 0) {
            eventTable.add(Name("None"), 0);
            eventTable.add(Name("DripWater"), 1);
            eventTable.add(Name("CageEff_Omit"), 2);
            eventTable.add(Name("DripWater_Condor"), 3);
            eventTable.add(Name("Stone_S"), 4);
            eventTable.add(Name("Stone_L"), 5);
            eventTable.add(Name("Stone_LL"), 6);
            eventTable.add(Name("Stone_X"), 7);
            eventTable.add(Name("Wood_S"), 8);
            eventTable.add(Name("Wood_L"), 9);
            eventTable.add(Name("Wood_LL"), 10);
            eventTable.add(Name("Wood_X"), 11);
        }
        field.setNamed(0x0, 0x0, &modeTable, Name("mode", false), 0x58);
        fields.push(field);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x5c);
        fields.push(field);
        field.setNamed(0x0, 0x0, &eventTable, Name("event", false), 0x60);
        fields.push(field);
        field.set(0xc, 0x14, Name("parameterSet", false), tricoParticleParameterSetName(), 0x68);
        fields.push(field);
        field.set(0xa, 0x0, Name("parentAssetName", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x7, 0x0, Name("position", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x7, 0x20, Name("rotation", false), noTypeName(), 0x90);
        fields.push(field);
        fields.lock.unlock();
        D_581dcb0 = FUN_00cbb0e0(D_5945a38, particleFxName(), effectProcedureName().index, 0xa0,
                                 &fields, 0x100, FUN_0086b920, FUN_0086bb10, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "MaterialFx" under "EffectProcedure" (0x3a0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "fallback" at +0x58 (kind 0xc, flags 0x10010); for each of the 34 material names (the reader at 0x5828960, "<ERROR>" for one it lacks), "mfx_<name>" formatted into a text at +0x70 + 0x18 i (kind 0xc, flags 0x10010, the loop 0x864363 to 0x8645b7); then the registry's entry (0x8646ef) */
inline void registerMaterialFx()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581dc98) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10010, Name("fallback", false), effectProcedureName(), 0x58);
        fields.push(field);
        Text0086b850 effect; /* derived name */
        for (size_t material = 0; material < 34; ++material) {
            effect.format("mfx_%s", materialTypes05828960().FUN_0138dbc0(material, "<ERROR>"));
            field.set(0xc, 0x10010, Name(Name::intern(effect.text)), effectProcedureName(),
                      MEMBER_OFFSET(Object016af0f8, references70[material]));
            fields.push(field);
        }
        fields.lock.unlock();
        D_581dc98 = FUN_00cbb0e0(D_5945a38, materialFxName(), effectProcedureName().index, 0x3a0,
                                 &fields, 0x100, FUN_0086aae0, FUN_0086b4c0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "VelocityFx" under "EffectProcedure" (0x90 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "flags" at +0x58 (kind 0x1, flags 0x0, on the table flagsNames); "event" at +0x5c (kind 0x0, flags 0x0, on the table eventNames); "minVelocity" at +0x60 (kind 0x7, flags 0x0); "lv1" at +0x70 (kind 0xc, flags 0x10); "lv2" at +0x78 (kind 0xc, flags 0x10); "lv3" at +0x80 (kind 0xc, flags 0x10); "lv4" at +0x88 (kind 0xc, flags 0x10); then the registry's entry (0x865c78) */
inline void registerVelocityFx()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581e1b0) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames0581e1c0();
        if (flagsTable.size() == 0)
            flagsTable.set(Name("PostEvent"), 0, 0, 0);
        Object016cc170 &eventTable = eventNames0581e2e8();
        if (eventTable.size() == 0) {
            eventTable.add(Name("None"), 0);
            eventTable.add(Name("DripWater"), 1);
            eventTable.add(Name("CageEff_Omit"), 2);
            eventTable.add(Name("DripWater_Condor"), 3);
            eventTable.add(Name("Stone_S"), 4);
            eventTable.add(Name("Stone_L"), 5);
            eventTable.add(Name("Stone_LL"), 6);
            eventTable.add(Name("Stone_X"), 7);
            eventTable.add(Name("Wood_S"), 8);
            eventTable.add(Name("Wood_L"), 9);
            eventTable.add(Name("Wood_LL"), 10);
            eventTable.add(Name("Wood_X"), 11);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x58);
        fields.push(field);
        field.setNamed(0x0, 0x0, &eventTable, Name("event", false), 0x5c);
        fields.push(field);
        field.set(0x7, 0x0, Name("minVelocity", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0xc, 0x10, Name("lv1", false), effectProcedureName(), 0x70);
        fields.push(field);
        field.set(0xc, 0x10, Name("lv2", false), effectProcedureName(), 0x78);
        fields.push(field);
        field.set(0xc, 0x10, Name("lv3", false), effectProcedureName(), 0x80);
        fields.push(field);
        field.set(0xc, 0x10, Name("lv4", false), effectProcedureName(), 0x88);
        fields.push(field);
        fields.lock.unlock();
        D_581e1b0 = FUN_00cbb0e0(D_5945a38, velocityFxName(), effectProcedureName().index, 0x90,
                                 &fields, 0x100, FUN_00871730, FUN_00871920, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "AngleFx" under "EffectProcedure" (0x80 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "up" at +0x58 (kind 0xc, flags 0x10); "upward" at +0x60 (kind 0xc, flags 0x10); "side" at +0x68 (kind 0xc, flags 0x10); "downward" at +0x70 (kind 0xc, flags 0x10); "down" at +0x78 (kind 0xc, flags 0x10); then the registry's entry (0x86678b) */
inline void registerAngleFx()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5831bc8) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10, Name("up", false), effectProcedureName(), 0x58);
        fields.push(field);
        field.set(0xc, 0x10, Name("upward", false), effectProcedureName(), 0x60);
        fields.push(field);
        field.set(0xc, 0x10, Name("side", false), effectProcedureName(), 0x68);
        fields.push(field);
        field.set(0xc, 0x10, Name("downward", false), effectProcedureName(), 0x70);
        fields.push(field);
        field.set(0xc, 0x10, Name("down", false), effectProcedureName(), 0x78);
        fields.push(field);
        fields.lock.unlock();
        D_5831bc8 = FUN_00cbb0e0(D_5945a38, angleFxName(), effectProcedureName().index, 0x80,
                                 &fields, 0x100, FUN_00b0ea40, FUN_00b0ec10, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "SelectableArrayFx" under "ArrayFx" (0x90 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "category" at +0x74 (kind 0xa, flags 0x0); "flags" at +0x70 (kind 0x1, flags 0x0, on the table flagsNames); "commands_group" at +0x78 (kind 0xc, flags 0x10000); then the registry's entry (0x8672e9) */
inline void registerSelectableArrayFx()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581d730) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("category", false), noTypeName(), 0x74);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames0581d8a0();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("ReturnWhenFire"), 0, 0, 0);
            flagsTable.set(Name("Disabled"), 1, 0, 0);
            flagsTable.set(Name("CategorySelect"), 2, 0, 0);
            flagsTable.set(Name("Cat_Sound"), 3, 0, 0);
            flagsTable.set(Name("Cat_Particle"), 4, 0, 0);
            flagsTable.set(Name("IsFire"), 6, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x70);
        fields.push(field);
        field.set(0xc, 0x10000, Name("commands_group", false), fxCommandObjectGroupName(), 0x78);
        fields.push(field);
        fields.lock.unlock();
        D_581d730 = FUN_00cbb0e0(D_5945a38, selectableArrayFxName(), arrayFxName().index, 0x90,
                                 &fields, 0x100, FUN_0085e360, FUN_0085e5a0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "FxCommandObject" under "Object", the first of the names at 0x5949950 (0x38 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "func" at +0x24 (kind 0x0, flags 0x0, on the table funcNames); "result_str" at +0x28 (kind 0xa, flags 0x0); "result_val_s" at +0x2c (kind 0x0, flags 0x0); "result_val_f" at +0x30 (kind 0x4, flags 0x0); then the registry's entry (0x8684ea) */
inline void registerFxCommandObject()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581d720) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016cad60 &funcTable = funcNames0581d7b0();
        if (funcTable.size() == 0) {
            funcTable.add(Name("ReturnFalse"), 0);
            funcTable.add(Name("Player_IsTense"), 1);
            funcTable.add(Name("Player_RideOn"), 2);
            funcTable.add(Name("JointName"), 3);
            funcTable.add(Name("Player_IsSad"), 4);
            funcTable.add(Name("Player_Depth"), 5);
            funcTable.add(Name("PatFlag"), 6);
            funcTable.add(Name("Player_IsSneak"), 7);
            funcTable.add(Name("Player_IsInjured"), 8);
            funcTable.add(Name("Soldier_Type"), 9);
            funcTable.add(Name("Player_IsConfuse"), 10);
            funcTable.add(Name("Player_IsQuestion"), 11);
            funcTable.add(Name("Player_TakeFur"), 12);
            funcTable.add(Name("Player_LandEvent"), 13);
            funcTable.add(Name("Condor_IsTrico"), 14);
            funcTable.add(Name("Player_RideOn_Not"), 15);
        }
        field.setNamed(0x0, 0x0, &funcTable, Name("func", false), 0x24);
        fields.push(field);
        field.set(0xa, 0x0, Name("result_str", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x0, 0x0, Name("result_val_s", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x4, 0x0, Name("result_val_f", false), noTypeName(), 0x30);
        fields.push(field);
        fields.lock.unlock();
        D_581d720 = FUN_00cbb0e0(D_5945a38, fxCommandObjectName(), D_5949950[0].index, 0x38,
                                 &fields, 0x100, FUN_0085e070, FUN_0085e1c0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "FxCommandObjectGroup" under "Object", the first of the names at 0x5949950 (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "func" at +0x24 (kind 0x0, flags 0x0, on the table funcNames); "commands" at +0x28 (kind 0xc, flags 0x10000); then the registry's entry (0x868c47) */
inline void registerFxCommandObjectGroup()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581d728) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c72e0 &funcTable = funcNames0581d860();
        if (funcTable.size() == 0) {
            funcTable.add(Name("Or"), 0);
            funcTable.add(Name("And"), 1);
        }
        field.setNamed(0x0, 0x0, &funcTable, Name("func", false), 0x24);
        fields.push(field);
        field.set(0xc, 0x10000, Name("commands", false), fxCommandObjectName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_581d728 = FUN_00cbb0e0(D_5945a38, fxCommandObjectGroupName(), D_5949950[0].index, 0x40,
                                 &fields, 0x100, FUN_0085e1d0, FUN_0085e350, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "VibrationFx" under "EffectProcedure" (0x68 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "large" at +0x58 (kind 0xc, flags 0x14); "small" at +0x60 (kind 0xc, flags 0x14); then the registry's entry (0x869313) */
inline void registerVibrationFx()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581e370) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x14, Name("large", false), curveDataFloatName(), 0x58);
        fields.push(field);
        field.set(0xc, 0x14, Name("small", false), curveDataFloatName(), 0x60);
        fields.push(field);
        fields.lock.unlock();
        D_581e370 = FUN_00cbb0e0(D_5945a38, vibrationFxName(), effectProcedureName().index, 0x68,
                                 &fields, 0x100, FUN_008726f0, FUN_008728c0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "DecalFx" under "EffectProcedure" (0x60 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "mode" at +0x58 (kind 0x0, flags 0x0, on the table modeNames); "index" at +0x5c (kind 0x0, flags 0x0); then the registry's entry (0x869ac1) */
inline void registerDecalFx()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5831be0) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c72e0 &modeTable = modeNames05831bf0();
        if (modeTable.size() == 0) {
            modeTable.add(Name("FootPrint"), 0);
            modeTable.add(Name("ParticleSpot"), 1);
        }
        field.setNamed(0x0, 0x0, &modeTable, Name("mode", false), 0x58);
        fields.push(field);
        field.set(0x0, 0x0, Name("index", false), noTypeName(), 0x5c);
        fields.push(field);
        fields.lock.unlock();
        D_5831be0 = FUN_00cbb0e0(D_5945a38, decalFxName(), effectProcedureName().index, 0x60,
                                 &fields, 0x100, FUN_00b0eda0, FUN_00b0ef70, 0, 0);
    }
    D_16dc090 = saved;
}

// NONMATCHING: 9762/9766 in the full mini (round 2404E; the base's 45,314 bytes): one place, 0x8643c2, the
// making of the material types' static (Object016ce718): the base stores the 6 at +0x18 ahead of the vptr,
// this build behind it; both store the 16 bytes last.
/* derived name: the registrations of "EffectProcedure" and "ArrayFx" and "EntityFx" and "SoundFx_Data" and "SoundFx" and "ParticleFx" and "MaterialFx" and "VelocityFx" and "AngleFx" and "SelectableArrayFx" and "FxCommandObject" and "FxCommandObjectGroup" and "VibrationFx" and "DecalFx", in this order */
void FUN_0085eb50()
{
    registerEffectProcedure();
    registerArrayFx();
    registerEntityFx();
    registerSoundFx_Data();
    registerSoundFx();
    registerParticleFx();
    registerMaterialFx();
    registerVelocityFx();
    registerAngleFx();
    registerSelectableArrayFx();
    registerFxCommandObject();
    registerFxCommandObjectGroup();
    FUN_008589d0();
    registerVibrationFx();
    registerDecalFx();
}
