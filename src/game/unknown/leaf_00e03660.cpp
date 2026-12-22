/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_00c1af80.cpp, leaf_00c1b0d0.cpp, leaf_00c1b0e0.cpp, leaf_00c1b230.cpp, leaf_00e0f4b0.cpp, leaf_00e0f640.cpp, leaf_00e0eb00.cpp, leaf_00e0ec90.cpp, leaf_00e0e4d0.cpp, leaf_00e0e670.cpp, leaf_00c1ccc0.cpp, leaf_00c1ce50.cpp, leaf_00e0d610.cpp, leaf_00e0d760.cpp, leaf_00e0df10.cpp, leaf_00e0e060.cpp, leaf_00c19f10.cpp, leaf_00c1a0a0.cpp, leaf_00c19ef0.cpp, leaf_00c19f00.cpp, leaf_00e0d940.cpp, leaf_00e0da90.cpp, leaf_00e0fda0.cpp, leaf_00e0ff00.cpp, leaf_00c19b00.cpp, leaf_00c19c70.cpp, leaf_00c18d90.cpp, leaf_00c18f00.cpp, leaf_00c1b680.cpp, leaf_00c1b7e0.cpp, leaf_00c1b970.cpp, leaf_00c1bb20.cpp, leaf_00e0f650.cpp, leaf_00e0f7b0.cpp, leaf_00e0eca0.cpp, leaf_00e0ee00.cpp, leaf_00c1ce60.cpp, leaf_00c1cfc0.cpp, leaf_00e0daa0.cpp, leaf_00e0dc10.cpp, leaf_00e0ff10.cpp, leaf_00e10070.cpp, leaf_00c18f10.cpp, leaf_00c19080.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00c1af80(void *, const Name &name);
void FUN_00c1b0d0(Object00cb65f0 *object);
Object016b9108 *FUN_00c1b0e0(void *, const Name &name);
void FUN_00c1b230(Object00cb65f0 *object);
Object016b9108 *FUN_00e0f4b0(void *, const Name &name);
void FUN_00e0f640(Object00cb65f0 *object);
Object016b9108 *FUN_00e0eb00(void *, const Name &name);
void FUN_00e0ec90(Object00cb65f0 *object);
Object016b9108 *FUN_00e0e4d0(void *, const Name &name);
void FUN_00e0e670(Object00cb65f0 *object);
Object016b9108 *FUN_00c1ccc0(void *, const Name &name);
void FUN_00c1ce50(Object00cb65f0 *object);
Object016b9108 *FUN_00e0d610(void *, const Name &name);
void FUN_00e0d760(Object00cb65f0 *object);
Object016b9108 *FUN_00e0df10(void *, const Name &name);
void FUN_00e0e060(Object00cb65f0 *object);
Object016b9108 *FUN_00c19f10(void *, const Name &name);
void FUN_00c1a0a0(Object00cb65f0 *object);
Object016b9108 *FUN_00c19ef0(void *, const Name &name);
void FUN_00c19f00(Object00cb65f0 *object);
Object016b9108 *FUN_00e0d940(void *, const Name &name);
void FUN_00e0da90(Object00cb65f0 *object);
Object016b9108 *FUN_00e0fda0(void *, const Name &name);
void FUN_00e0ff00(Object00cb65f0 *object);
Object016b9108 *FUN_00c19b00(void *, const Name &name);
void FUN_00c19c70(Object00cb65f0 *object);
Object016b9108 *FUN_00c18d90(void *, const Name &name);
void FUN_00c18f00(Object00cb65f0 *object);
Object016b9108 *FUN_00c1b680(void *, const Name &name);
void FUN_00c1b7e0(Object00cb65f0 *object);
Object016b9108 *FUN_00c1b970(void *, const Name &name);
void FUN_00c1bb20(Object00cb65f0 *object);
Object016b9108 *FUN_00e0f650(void *, const Name &name);
void FUN_00e0f7b0(Object00cb65f0 *object);
Object016b9108 *FUN_00e0eca0(void *, const Name &name);
void FUN_00e0ee00(Object00cb65f0 *object);
Object016b9108 *FUN_00c1ce60(void *, const Name &name);
void FUN_00c1cfc0(Object00cb65f0 *object);
Object016b9108 *FUN_00e0daa0(void *, const Name &name);
void FUN_00e0dc10(Object00cb65f0 *object);
Object016b9108 *FUN_00e0ff10(void *, const Name &name);
void FUN_00e10070(Object00cb65f0 *object);
Object016b9108 *FUN_00c18f10(void *, const Name &name);
void FUN_00c19080(Object00cb65f0 *object);

Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* derived names: the object the registration of BhvModule hands the registry as its ninth argument: D_17ac768,
 * an 8-byte object: its vptr 0x16b8008 alone; its class is not modelled here, so it is declared and its address passed */
class Object016b7ff8;
extern Object016b7ff8 D_17ac768;

/* derived names: the object the registration of BhvExtern hands the registry as its ninth argument: D_17ac760,
 * an 8-byte object: its vptr 0x16d0628 alone; its class is not modelled here, so it is declared and its address passed */
class Object016d0618;
extern Object016d0618 D_17ac760;

/* the registered types of BhvNode, BhvNull, BhvSequence, BhvSelector, BhvParallel, BhvSwitch, BhvCondition, BhvLoop, BhvModule, BhvModuleImplementation, BhvInputFeed, BhvSetData, BhvLuaScript, BhvExtern, BhvNodeInstance, BhvNodeInstanceSet, BhvSequenceInstance, BhvSelectorInstance, BhvSwitchInstance, BhvInputFeedInstance, BhvSetDataInstance, BhvExternInstance */
extern Type00503fb0 *D_5938140; /* derived name */
extern Type00503fb0 *D_5938148; /* derived name */
extern Type00503fb0 *D_598cab8; /* derived name */
extern Type00503fb0 *D_598ca88; /* derived name */
extern Type00503fb0 *D_598ca40; /* derived name */
extern Type00503fb0 *D_59381b0; /* derived name */
extern Type00503fb0 *D_598c9a0; /* derived name */
extern Type00503fb0 *D_598c9e8; /* derived name */
extern Type00503fb0 *D_5937ff0; /* derived name */
extern Type00503fb0 *D_5937fe8; /* derived name */
extern Type00503fb0 *D_598c9b8; /* derived name */
extern Type00503fb0 *D_598cae8; /* derived name */
extern Type00503fb0 *D_5937cd8; /* derived name */
extern Type00503fb0 *D_5937b90; /* derived name */
extern Type00503fb0 *D_5938160; /* derived name */
extern Type00503fb0 *D_59381a8; /* derived name */
extern Type00503fb0 *D_598cac0; /* derived name */
extern Type00503fb0 *D_598ca90; /* derived name */
extern Type00503fb0 *D_59381b8; /* derived name */
extern Type00503fb0 *D_598c9c0; /* derived name */
extern Type00503fb0 *D_598caf0; /* derived name */
extern Type00503fb0 *D_5937b98; /* derived name */

/* derived names: guarded name statics (0x57fbff0 (guard 0x57fbfe8), 0x5938158 (guard 0x5938150), 0x598cad0 (guard 0x598cac8), 0x598caa0 (guard 0x598ca98), 0x598ca80 (guard 0x598ca78), 0x59382f0 (guard 0x59382e8), 0x598c9b0 (guard 0x598c9a8), 0x598ca38 (guard 0x598ca30), 0x5938000 (guard 0x5937ff8), 0x58303e8 (guard 0x58303e0), 0x57c9dc8 (guard 0x57c9dc0), 0x598c9d0 (guard 0x598c9c8), 0x598cb00 (guard 0x598caf8), 0x5828fb8 (guard 0x5828fb0), 0x58b6278 (guard 0x58b6270), 0x57fd350 (guard 0x57fd348), 0x5829040 (guard 0x5829038), 0x598cae0 (guard 0x598cad8), 0x598cab0 (guard 0x598caa8), 0x5938300 (guard 0x59382f8), 0x598c9e0 (guard 0x598c9d8), 0x598cb10 (guard 0x598cb08), 0x5937cd0 (guard 0x5937cc8)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &bhvNodeName() /* derived name */
{
    static Name D_57fbff0("BhvNode", false);
    return D_57fbff0;
}

inline const Name &bhvNullName() /* derived name */
{
    static Name D_5938158("BhvNull", false);
    return D_5938158;
}

inline const Name &bhvSequenceName() /* derived name */
{
    static Name D_598cad0("BhvSequence", false);
    return D_598cad0;
}

inline const Name &bhvSelectorName() /* derived name */
{
    static Name D_598caa0("BhvSelector", false);
    return D_598caa0;
}

inline const Name &bhvParallelName() /* derived name */
{
    static Name D_598ca80("BhvParallel", false);
    return D_598ca80;
}

inline const Name &bhvSwitchName() /* derived name */
{
    static Name D_59382f0("BhvSwitch", false);
    return D_59382f0;
}

inline const Name &bhvConditionName() /* derived name */
{
    static Name D_598c9b0("BhvCondition", false);
    return D_598c9b0;
}

inline const Name &bhvLoopName() /* derived name */
{
    static Name D_598ca38("BhvLoop", false);
    return D_598ca38;
}

inline const Name &bhvModuleImplementationName() /* derived name */
{
    static Name D_5938000("BhvModuleImplementation", false);
    return D_5938000;
}

inline const Name &bhvModuleName() /* derived name */
{
    static Name D_58303e8("BhvModule", false);
    return D_58303e8;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &bhvInputFeedName() /* derived name */
{
    static Name D_598c9d0("BhvInputFeed", false);
    return D_598c9d0;
}

inline const Name &bhvSetDataName() /* derived name */
{
    static Name D_598cb00("BhvSetData", false);
    return D_598cb00;
}

inline const Name &bhvLuaScriptName() /* derived name */
{
    static Name D_5828fb8("BhvLuaScript", false);
    return D_5828fb8;
}

inline const Name &bhvExternName() /* derived name */
{
    static Name D_58b6278("BhvExtern", false);
    return D_58b6278;
}

inline const Name &bhvNodeInstanceName() /* derived name */
{
    static Name D_57fd350("BhvNodeInstance", false);
    return D_57fd350;
}

inline const Name &bhvNodeInstanceSetName() /* derived name */
{
    static Name D_5829040("BhvNodeInstanceSet", false);
    return D_5829040;
}

inline const Name &bhvSequenceInstanceName() /* derived name */
{
    static Name D_598cae0("BhvSequenceInstance", false);
    return D_598cae0;
}

inline const Name &bhvSelectorInstanceName() /* derived name */
{
    static Name D_598cab0("BhvSelectorInstance", false);
    return D_598cab0;
}

inline const Name &bhvSwitchInstanceName() /* derived name */
{
    static Name D_5938300("BhvSwitchInstance", false);
    return D_5938300;
}

inline const Name &bhvInputFeedInstanceName() /* derived name */
{
    static Name D_598c9e0("BhvInputFeedInstance", false);
    return D_598c9e0;
}

inline const Name &bhvSetDataInstanceName() /* derived name */
{
    static Name D_598cb10("BhvSetDataInstance", false);
    return D_598cb10;
}

inline const Name &bhvExternInstanceName() /* derived name */
{
    static Name D_5937cd0("BhvExternInstance", false);
    return D_5937cd0;
}

/* derived names: the named values of "successMode", "flags", "loopMode", "flags", "runningAs", "successAs", "failureAs", "flags", "status": guarded static tables (0x598ca50, guard 0x598ca48, vtable 0x16c72e0; 0x59381c8, guard 0x59381c0, vtable 0x16c7020; 0x598c9f8, guard 0x598c9f0, vtable 0x16c73a8; 0x5937ce8, guard 0x5937ce0, vtable 0x16c7020; 0x5937e10, guard 0x5937e08, vtable 0x16c73a8; 0x5937e50, guard 0x5937e48, vtable 0x16c73a8; 0x5937e90, guard 0x5937e88, vtable 0x16c73a8; 0x5937ba8, guard 0x5937ba0, vtable 0x16c7020; 0x5938170, guard 0x5938168, vtable 0x16c73a8; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c72e0 &successModeNames0598ca50() /* derived name */
{
    static Object016c72e0 D_598ca50;
    return D_598ca50;
}

inline Object016c7020 &flagsNames059381c8() /* derived name */
{
    static Object016c7020 D_59381c8;
    return D_59381c8;
}

inline Object016c73a8 &loopModeNames0598c9f8() /* derived name */
{
    static Object016c73a8 D_598c9f8;
    return D_598c9f8;
}

inline Object016c7020 &flagsNames05937ce8() /* derived name */
{
    static Object016c7020 D_5937ce8;
    return D_5937ce8;
}

inline Object016c73a8 &runningAsNames05937e10() /* derived name */
{
    static Object016c73a8 D_5937e10;
    return D_5937e10;
}

inline Object016c73a8 &successAsNames05937e50() /* derived name */
{
    static Object016c73a8 D_5937e50;
    return D_5937e50;
}

inline Object016c73a8 &failureAsNames05937e90() /* derived name */
{
    static Object016c73a8 D_5937e90;
    return D_5937e90;
}

inline Object016c7020 &flagsNames05937ba8() /* derived name */
{
    static Object016c7020 D_5937ba8;
    return D_5937ba8;
}

inline Object016c73a8 &statusNames05938170() /* derived name */
{
    static Object016c73a8 D_5938170;
    return D_5938170;
}

/* derived names: the registration of the class "BhvNode" under "Object", the first of the names at 0x5949950 (0x28 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0xe0387f) */
inline void registerBhvNode()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938140) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938140 = FUN_00cbb0e0(D_5945a38, bhvNodeName(), D_5949950[0].index, 0x28, &fields, 0x100,
                                 FUN_00c1af80, FUN_00c1b0d0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BhvNull" under "BhvNode" (0x28 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0xe03bc5) */
inline void registerBhvNull()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938148) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5938148 = FUN_00cbb0e0(D_5945a38, bhvNullName(), bhvNodeName().index, 0x28, &fields,
                                 0x100, FUN_00c1b0e0, FUN_00c1b230, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BhvSequence" under "BhvNode" (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "children" at +0x28 (kind 0xc, flags 0x10000); then the registry's entry (0xe040b5) */
inline void registerBhvSequence()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598cab8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10000, Name("children", false), bhvNodeName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_598cab8 = FUN_00cbb0e0(D_5945a38, bhvSequenceName(), bhvNodeName().index, 0x40, &fields,
                                 0x100, FUN_00e0f4b0, FUN_00e0f640, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BhvSelector" under "BhvNode" (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "children" at +0x28 (kind 0xc, flags 0x10000); then the registry's entry (0xe04615) */
inline void registerBhvSelector()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598ca88) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10000, Name("children", false), bhvNodeName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_598ca88 = FUN_00cbb0e0(D_5945a38, bhvSelectorName(), bhvNodeName().index, 0x40, &fields,
                                 0x100, FUN_00e0eb00, FUN_00e0ec90, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BhvParallel" under "BhvNode" (0x48 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "successMode" at +0x28 (kind 0x0, flags 0x0, on the table successModeNames); "failureMode" at +0x2c (kind 0x0, flags 0x0, on the table successModeNames); "children" at +0x30 (kind 0xc, flags 0x10000); then the registry's entry (0xe04eed) */
inline void registerBhvParallel()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598ca40) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c72e0 &successModeTable = successModeNames0598ca50();
        if (successModeTable.size() == 0) {
            successModeTable.add(Name("Single"), 0);
            successModeTable.add(Name("All"), 1);
        }
        field.setNamed(0x0, 0x0, &successModeTable, Name("successMode", false), 0x28);
        fields.push(field);
        field.setNamed(0x0, 0x0, &successModeTable, Name("failureMode", false), 0x2c);
        fields.push(field);
        field.set(0xc, 0x10000, Name("children", false), bhvNodeName(), 0x30);
        fields.push(field);
        fields.lock.unlock();
        D_598ca40 = FUN_00cbb0e0(D_5945a38, bhvParallelName(), bhvNodeName().index, 0x48, &fields,
                                 0x100, FUN_00e0e4d0, FUN_00e0e670, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BhvSwitch" under "BhvNode" (0x48 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "flags" at +0x28 (kind 0x1, flags 0x0, on the table flagsNames); "children" at +0x30 (kind 0xc, flags 0x10000); then the registry's entry (0xe05699) */
inline void registerBhvSwitch()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59381b0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames059381c8();
        if (flagsTable.size() == 0)
            flagsTable.set(Name("Random"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x28);
        fields.push(field);
        field.set(0xc, 0x10000, Name("children", false), bhvNodeName(), 0x30);
        fields.push(field);
        fields.lock.unlock();
        D_59381b0 = FUN_00cbb0e0(D_5945a38, bhvSwitchName(), bhvNodeName().index, 0x48, &fields,
                                 0x100, FUN_00c1ccc0, FUN_00c1ce50, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BhvCondition" under "BhvNode" (0x30 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "child" at +0x28 (kind 0xc, flags 0x0); then the registry's entry (0xe05bf5) */
inline void registerBhvCondition()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598c9a0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x0, Name("child", false), bhvNodeName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_598c9a0 = FUN_00cbb0e0(D_5945a38, bhvConditionName(), bhvNodeName().index, 0x30, &fields,
                                 0x100, FUN_00e0d610, FUN_00e0d760, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BhvLoop" under "BhvNode" (0x38 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "child" at +0x30 (kind 0xc, flags 0x0); "loopMode" at +0x28 (kind 0x0, flags 0x0, on the table loopModeNames); then the registry's entry (0xe06515) */
inline void registerBhvLoop()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598c9e8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c73a8 &loopModeTable = loopModeNames0598c9f8();
        if (loopModeTable.size() == 0) {
            loopModeTable.add(Name("Always"), 0);
            loopModeTable.add(Name("WhileSuccess"), 1);
            loopModeTable.add(Name("WhileFailure"), 2);
            loopModeTable.add(Name("WhileCounter"), 3);
        }
        field.set(0xc, 0x0, Name("child", false), bhvNodeName(), 0x30);
        fields.push(field);
        field.setNamed(0x0, 0x0, &loopModeTable, Name("loopMode", false), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_598c9e8 = FUN_00cbb0e0(D_5945a38, bhvLoopName(), bhvNodeName().index, 0x38, &fields,
                                 0x100, FUN_00e0df10, FUN_00e0e060, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BhvModule" under "BhvNode" (0x58 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "children" at +0x30 (kind 0xc, flags 0x10000); "moduleName" at +0x28 (kind 0xd, flags 0x0); "implement" at +0x50 (kind 0xc, flags 0x0); then the registry's entry (0xe06d33) */
inline void registerBhvModule()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5937ff0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10000, Name("children", false), bhvNodeName(), 0x30);
        fields.push(field);
        field.set(0xd, 0x0, Name("moduleName", false), Name(), 0x28);
        fields.push(field);
        field.set(0xc, 0x0, Name("implement", false), bhvModuleImplementationName(), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_5937ff0 = FUN_00cbb0e0(D_5945a38, bhvModuleName(), bhvNodeName().index, 0x58, &fields,
                                 0x100, FUN_00c19f10, FUN_00c1a0a0, &D_17ac768, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BhvModuleImplementation" under "BhvNode" (0x30 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0xe07105) */
inline void registerBhvModuleImplementation()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5937fe8) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5937fe8 = FUN_00cbb0e0(D_5945a38, bhvModuleImplementationName(), bhvNodeName().index,
                                 0x30, &fields, 0x100, FUN_00c19ef0, FUN_00c19f00, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BhvInputFeed" under "Object", the first of the names at 0x5949950 (0x30 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "source" at +0x24 (kind 0xa, flags 0x0); "destination" at +0x28 (kind 0xa, flags 0x0); then the registry's entry (0xe076e1) */
inline void registerBhvInputFeed()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598c9b8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("source", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0xa, 0x0, Name("destination", false), noTypeName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_598c9b8 = FUN_00cbb0e0(D_5945a38, bhvInputFeedName(), D_5949950[0].index, 0x30, &fields,
                                 0x100, FUN_00e0d940, FUN_00e0da90, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BhvSetData" under "BhvNode" (0x58 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "delay" at +0x28 (kind 0x4, flags 0x0); "source" at +0x2c (kind 0xa, flags 0x0); "s32" at +0x30 (kind 0x0, flags 0x0); "u32" at +0x34 (kind 0x1, flags 0x0); "s64" at +0x38 (kind 0x2, flags 0x0); "u64" at +0x40 (kind 0x3, flags 0x0); "f32" at +0x48 (kind 0x4, flags 0x0); "in" at +0x50 (kind 0xc, flags 0x0); then the registry's entry (0xe086c7) */
inline void registerBhvSetData()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598cae8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("delay", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0xa, 0x0, Name("source", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x0, 0x0, Name("s32", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x1, 0x0, Name("u32", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x2, 0x0, Name("s64", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x3, 0x0, Name("u64", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("f32", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0xc, 0x0, Name("in", false), bhvNodeName(), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_598cae8 = FUN_00cbb0e0(D_5945a38, bhvSetDataName(), bhvNodeName().index, 0x58, &fields,
                                 0x100, FUN_00e0fda0, FUN_00e0ff00, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BhvLuaScript" under "BhvNode" (0x48 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "runningAs" at +0x38 (kind 0x0, flags 0x0, on the table runningAsNames); "successAs" at +0x3c (kind 0x0, flags 0x0, on the table successAsNames); "failureAs" at +0x40 (kind 0x0, flags 0x0, on the table failureAsNames); "script" at +0x28 (kind 0xa, flags 0x0); "userData" at +0x2c (kind 0xa, flags 0x0); "flags" at +0x30 (kind 0x1, flags 0x0, on the table flagsNames); then the registry's entry (0xe09b82) */
inline void registerBhvLuaScript()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5937cd8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames05937ce8();
        if (flagsTable.size() == 0)
            flagsTable.set(Name("StickyCondition"), 0, 0, 0);
        Object016c73a8 &runningAsTable = runningAsNames05937e10();
        if (runningAsTable.size() == 0) {
            runningAsTable.add(Name("Invalid"), 0);
            runningAsTable.add(Name("Running"), 1);
            runningAsTable.add(Name("Success"), 2);
            runningAsTable.add(Name("Failure"), 3);
        }
        Object016c73a8 &successAsTable = successAsNames05937e50();
        if (successAsTable.size() == 0) {
            successAsTable.add(Name("Invalid"), 0);
            successAsTable.add(Name("Running"), 1);
            successAsTable.add(Name("Success"), 2);
            successAsTable.add(Name("Failure"), 3);
        }
        Object016c73a8 &failureAsTable = failureAsNames05937e90();
        if (failureAsTable.size() == 0) {
            failureAsTable.add(Name("Invalid"), 0);
            failureAsTable.add(Name("Running"), 1);
            failureAsTable.add(Name("Success"), 2);
            failureAsTable.add(Name("Failure"), 3);
        }
        field.setNamed(0x0, 0x0, &runningAsTable, Name("runningAs", false), 0x38);
        fields.push(field);
        field.setNamed(0x0, 0x0, &successAsTable, Name("successAs", false), 0x3c);
        fields.push(field);
        field.setNamed(0x0, 0x0, &failureAsTable, Name("failureAs", false), 0x40);
        fields.push(field);
        field.set(0xa, 0x0, Name("script", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0xa, 0x0, Name("userData", false), noTypeName(), 0x2c);
        fields.push(field);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x30);
        fields.push(field);
        fields.lock.unlock();
        D_5937cd8 = FUN_00cbb0e0(D_5945a38, bhvLuaScriptName(), bhvNodeName().index, 0x48, &fields,
                                 0x100, FUN_00c19b00, FUN_00c19c70, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BhvExtern" under "BhvNode" (0x50 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "flags" at +0x28 (kind 0x1, flags 0x0, on the table flagsNames); "externName" at +0x2c (kind 0xa, flags 0x0); "externNode" at +0x38 (kind 0xc, flags 0x13); then the registry's entry (0xe0a4cc) */
inline void registerBhvExtern()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5937b90) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames05937ba8();
        if (flagsTable.size() == 0)
            flagsTable.set(Name("NoPreload"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x28);
        fields.push(field);
        field.set(0xa, 0x0, Name("externName", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0xc, 0x13, Name("externNode", false), bhvNodeName(), 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_5937b90 = FUN_00cbb0e0(D_5945a38, bhvExternName(), bhvNodeName().index, 0x50, &fields,
                                 0x100, FUN_00c18d90, FUN_00c18f00, &D_17ac760, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BhvNodeInstance" under "Object", the first of the names at 0x5949950 (0x38 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "status" at +0x24 (kind 0x0, flags 0x3, on the table statusNames); "nodeName" at +0x28 (kind 0xa, flags 0x1); then the registry's entry (0xe0ad58) */
inline void registerBhvNodeInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5938160) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c73a8 &statusTable = statusNames05938170();
        if (statusTable.size() == 0) {
            statusTable.add(Name("Invalid"), 0);
            statusTable.add(Name("Running"), 1);
            statusTable.add(Name("Success"), 2);
            statusTable.add(Name("Failure"), 3);
        }
        field.setNamed(0x0, 0x3, &statusTable, Name("status", false), 0x24);
        fields.push(field);
        field.set(0xa, 0x1, Name("nodeName", false), noTypeName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_5938160 = FUN_00cbb0e0(D_5945a38, bhvNodeInstanceName(), D_5949950[0].index, 0x38,
                                 &fields, 0x100, FUN_00c1b680, FUN_00c1b7e0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BhvNodeInstanceSet" under "Object", the first of the names at 0x5949950 (0x860 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "instances" at +0x28 (kind 0xc, flags 0x10000); then the registry's entry (0xe0b24f) */
inline void registerBhvNodeInstanceSet()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59381a8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10000, Name("instances", false), bhvNodeInstanceName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_59381a8 = FUN_00cbb0e0(D_5945a38, bhvNodeInstanceSetName(), D_5949950[0].index, 0x860,
                                 &fields, 0x100, FUN_00c1b970, FUN_00c1bb20, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BhvSequenceInstance" under "BhvNodeInstance" (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "runningChildIndex" at +0x38 (kind 0x0, flags 0x3); then the registry's entry (0xe0b799) */
inline void registerBhvSequenceInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598cac0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x3, Name("runningChildIndex", false), noTypeName(), 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_598cac0 = FUN_00cbb0e0(D_5945a38, bhvSequenceInstanceName(), bhvNodeInstanceName().index,
                                 0x40, &fields, 0x100, FUN_00e0f650, FUN_00e0f7b0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BhvSelectorInstance" under "BhvNodeInstance" (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "lastRunningChildIndex" at +0x38 (kind 0x0, flags 0x3); then the registry's entry (0xe0bcd9) */
inline void registerBhvSelectorInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598ca90) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x3, Name("lastRunningChildIndex", false), noTypeName(), 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_598ca90 = FUN_00cbb0e0(D_5945a38, bhvSelectorInstanceName(), bhvNodeInstanceName().index,
                                 0x40, &fields, 0x100, FUN_00e0eca0, FUN_00e0ee00, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BhvSwitchInstance" under "BhvNodeInstance" (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "index" at +0x38 (kind 0x0, flags 0x2); "executingIndex" at +0x3c (kind 0x0, flags 0x3); then the registry's entry (0xe0c387) */
inline void registerBhvSwitchInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59381b8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x2, Name("index", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x0, 0x3, Name("executingIndex", false), noTypeName(), 0x3c);
        fields.push(field);
        fields.lock.unlock();
        D_59381b8 = FUN_00cbb0e0(D_5945a38, bhvSwitchInstanceName(), bhvNodeInstanceName().index,
                                 0x40, &fields, 0x100, FUN_00c1ce60, FUN_00c1cfc0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BhvInputFeedInstance" under "BhvNodeInstance" (0x48 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "resolvedSource" at +0x40 (kind 0xa, flags 0x3); "resolvedDestination" at +0x44 (kind 0xa, flags 0x3); then the registry's entry (0xe0ca37) */
inline void registerBhvInputFeedInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598c9c0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x3, Name("resolvedSource", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0xa, 0x3, Name("resolvedDestination", false), noTypeName(), 0x44);
        fields.push(field);
        fields.lock.unlock();
        D_598c9c0 = FUN_00cbb0e0(D_5945a38, bhvInputFeedInstanceName(), bhvNodeInstanceName().index,
                                 0x48, &fields, 0x100, FUN_00e0daa0, FUN_00e0dc10, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BhvSetDataInstance" under "BhvNodeInstance" (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0xe0ce05) */
inline void registerBhvSetDataInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598caf0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_598caf0 = FUN_00cbb0e0(D_5945a38, bhvSetDataInstanceName(), bhvNodeInstanceName().index,
                                 0x40, &fields, 0x100, FUN_00e0ff10, FUN_00e10070, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "BhvExternInstance" under "BhvNodeInstance" (0x50 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "externName" at +0x38 (kind 0xa, flags 0x0); "externNode" at +0x40 (kind 0xc, flags 0x13); then the registry's entry (0xe0d463) */
inline void registerBhvExternInstance()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5937b98) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("externName", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0xc, 0x13, Name("externNode", false), bhvNodeName(), 0x40);
        fields.push(field);
        fields.lock.unlock();
        D_5937b98 = FUN_00cbb0e0(D_5945a38, bhvExternInstanceName(), bhvNodeInstanceName().index,
                                 0x50, &fields, 0x100, FUN_00c18f10, FUN_00c19080, 0, 0);
    }
    D_16dc090 = saved;
}

// NONMATCHING: 1272/8714 in its registration mini (round 2076C, r76h1; 40786 bytes, base 40866): the
// three-set class (round 2072C): a segment's Name assignments keep the old index after the lock inc
// where the base reloads it (`cmp [rbp-0xac], ebx` at 0xe04a7c).
/* derived name: the registrations of "BhvNode" and "BhvNull" and "BhvSequence" and "BhvSelector" and "BhvParallel" and "BhvSwitch" and "BhvCondition" and "BhvLoop" and "BhvModule" and "BhvModuleImplementation" and "BhvInputFeed" and "BhvSetData" and "BhvLuaScript" and "BhvExtern" and "BhvNodeInstance" and "BhvNodeInstanceSet" and "BhvSequenceInstance" and "BhvSelectorInstance" and "BhvSwitchInstance" and "BhvInputFeedInstance" and "BhvSetDataInstance" and "BhvExternInstance", in this order */
void FUN_00e03660()
{
    registerBhvNode();
    registerBhvNull();
    registerBhvSequence();
    registerBhvSelector();
    registerBhvParallel();
    registerBhvSwitch();
    registerBhvCondition();
    registerBhvLoop();
    registerBhvModule();
    registerBhvModuleImplementation();
    registerBhvInputFeed();
    registerBhvSetData();
    registerBhvLuaScript();
    registerBhvExtern();
    registerBhvNodeInstance();
    registerBhvNodeInstanceSet();
    registerBhvSequenceInstance();
    registerBhvSelectorInstance();
    registerBhvSwitchInstance();
    registerBhvInputFeedInstance();
    registerBhvSetDataInstance();
    registerBhvExternInstance();
}
