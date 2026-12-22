/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_006703a0.cpp, leaf_00670550.cpp, leaf_00670560.cpp, leaf_006706d0.cpp, leaf_006706e0.cpp,
 * leaf_00670830.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_006703a0(void *, const Name &name);
void FUN_00670550(Object00cb65f0 *object);
Object016b9108 *FUN_00670560(void *, const Name &name);
void FUN_006706d0(Object00cb65f0 *object);
Object016b9108 *FUN_006706e0(void *, const Name &name);
void FUN_00670830(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of GcPathNode, GcPathEdge, GcPath */
extern Type00503fb0 *D_5812c70; /* derived name */
extern Type00503fb0 *D_5812c78; /* derived name */
extern Type00503fb0 *D_5812c80; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5812c90 (guard 0x5812c88),
 * 0x57ce920 (guard 0x57ce918), 0x5812ca0 (guard 0x5812c98), 0x57cea68 (guard 0x57cea60), 0x58103a0
 * (guard 0x5810398), 0x57ceac8 (guard 0x57ceac0)), each registered with Name's destructor 0x1331800
 * */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &gcPathNodeName() /* derived name */
{
    static Name D_5812c90("GcPathNode", false);
    return D_5812c90;
}

inline const Name &pathNodeName() /* derived name */
{
    static Name D_57ce920("PathNode", false);
    return D_57ce920;
}

inline const Name &gcPathEdgeName() /* derived name */
{
    static Name D_5812ca0("GcPathEdge", false);
    return D_5812ca0;
}

inline const Name &pathEdgeName() /* derived name */
{
    static Name D_57cea68("PathEdge", false);
    return D_57cea68;
}

inline const Name &gcPathName() /* derived name */
{
    static Name D_58103a0("GcPath", false);
    return D_58103a0;
}

inline const Name &pathName() /* derived name */
{
    static Name D_57ceac8("Path", false);
    return D_57ceac8;
}

/* derived names: the named values of "spFlags": guarded static tables (0x5812cb0, guard 0x5812ca8,
 * vtable 0x16c7020; each registered with its destructor through __cxa_atexit) */
inline Object016c7020 &spFlagsNames() /* derived name */
{
    static Object016c7020 D_5812cb0;
    return D_5812cb0;
}

/* derived names: the registration of the class "GcPathNode" under "PathNode" (0x270 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "edgeIdx" at +0x248 (kind 0x1, flags 0x10000); "targetDist" at +0x260 (kind 0x4);
 * "leaveDist" at +0x264 (kind 0x4); then the registry's entry (0x6727c9) */
inline void registerGcPathNode()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5812c70) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x1, 0x10000, Name("edgeIdx", false), noTypeName(), 0x248);
        fields.push(field);
        field.set(0x4, 0x0, Name("targetDist", false), noTypeName(), 0x260);
        fields.push(field);
        field.set(0x4, 0x0, Name("leaveDist", false), noTypeName(), 0x264);
        fields.push(field);
        fields.lock.unlock();
        D_5812c70 = FUN_00cbb0e0(D_5945a38, gcPathNodeName(), pathNodeName().index, 0x270, &fields,
                                 0x100, FUN_006703a0, FUN_00670550, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "GcPathEdge" under "PathEdge" (0x270 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "isInside" at +0x25c (kind 0x0, flags 0x3); "idx" at +0x258 (kind 0x1, flags 0x3);
 * then the registry's entry (0x672e77) */
inline void registerGcPathEdge()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5812c78) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x3, Name("isInside", false), noTypeName(), 0x25c);
        fields.push(field);
        field.set(0x1, 0x3, Name("idx", false), noTypeName(), 0x258);
        fields.push(field);
        fields.lock.unlock();
        D_5812c78 = FUN_00cbb0e0(D_5945a38, gcPathEdgeName(), pathEdgeName().index, 0x270, &fields,
                                 0x100, FUN_00670560, FUN_006706d0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "GcPath" under "Path" (0x300 bytes), once, on the
 * heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "spFlags" at +0x29c (kind 0x1), on the table spFlagsNames; "paramName" at +0x2a0
 * (kind 0xa); "targetName" at +0x2a4 (kind 0xa); "enableFuncName" at +0x2a8 (kind 0xa);
 * "enableFuncArg" at +0x2ac (kind 0xa); "radius" at +0x2b0 (kind 0x4); "targetDist" at +0x2b4 (kind
 * 0x4); "leaveDist" at +0x2b8 (kind 0x4); "againstAddDist" at +0x2bc (kind 0x4); "activeTimeMin" at
 * +0x2c0 (kind 0x4); then the registry's entry (0x67422b) */
inline void registerGcPath()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5812c80) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &spFlagsTable = spFlagsNames();
        if (spFlagsTable.size() == 0)
            spFlagsTable.set(Name("NoCheckColl"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &spFlagsTable, Name("spFlags", false), 0x29c);
        fields.push(field);
        field.set(0xa, 0x0, Name("paramName", false), noTypeName(), 0x2a0);
        fields.push(field);
        field.set(0xa, 0x0, Name("targetName", false), noTypeName(), 0x2a4);
        fields.push(field);
        field.set(0xa, 0x0, Name("enableFuncName", false), noTypeName(), 0x2a8);
        fields.push(field);
        field.set(0xa, 0x0, Name("enableFuncArg", false), noTypeName(), 0x2ac);
        fields.push(field);
        field.set(0x4, 0x0, Name("radius", false), noTypeName(), 0x2b0);
        fields.push(field);
        field.set(0x4, 0x0, Name("targetDist", false), noTypeName(), 0x2b4);
        fields.push(field);
        field.set(0x4, 0x0, Name("leaveDist", false), noTypeName(), 0x2b8);
        fields.push(field);
        field.set(0x4, 0x0, Name("againstAddDist", false), noTypeName(), 0x2bc);
        fields.push(field);
        field.set(0x4, 0x0, Name("activeTimeMin", false), noTypeName(), 0x2c0);
        fields.push(field);
        fields.lock.unlock();
        D_5812c80 = FUN_00cbb0e0(D_5945a38, gcPathName(), pathName().index, 0x300, &fields, 0x100,
                                 FUN_006706e0, FUN_00670830, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: the registrations of "GcPathNode" and "GcPathEdge" and "GcPath", in this order */
// NONMATCHING: 1848/1883 in the wide mini (8946 bytes, base 8962): the three-set reload class of the
// single registrations with three fields (tree f's notes): in GcPathNode's record sets the base compares
// the field's old name from memory (`cmp dword ptr [rbp - N], ebx`) and reloads it after the release
// (`mov edi, [rbp - N]; test rdi, rdi`), the build loads it once into edi first; the same with the
// type name's set. GcPathEdge and GcPath equal. Body form (one function's blocks): the same.
void FUN_006720d0()
{
    registerGcPathNode();
    registerGcPathEdge();
    registerGcPath();
}
