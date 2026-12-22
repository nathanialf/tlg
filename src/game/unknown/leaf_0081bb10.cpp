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
 * (leaf_0081af10.cpp, leaf_0081b060.cpp, leaf_0081ac60.cpp, leaf_0081af00.cpp, leaf_0081b200.cpp,
 * leaf_0081b350.cpp, leaf_0081b070.cpp, leaf_0081b1f0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_0081af10(void *, const Name &name);
void FUN_0081b060(Object00cb65f0 *object);
Object016b9108 *FUN_0081ac60(void *, const Name &name);
void FUN_0081af00(Object00cb65f0 *object);
Object016b9108 *FUN_0081b200(void *, const Name &name);
void FUN_0081b350(Object00cb65f0 *object);
Object016b9108 *FUN_0081b070(void *, const Name &name);
void FUN_0081b1f0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* derived names: the object at 0x17ac670, passed with the registration of "MeshCombiner" as the
 * ninth argument: its first quadword is the vptr 0x16ae968 (the vtable at 0x16ae958, no type
 * information); not traced */
class Object016ae958;
extern Object016ae958 D_17ac670;

/* derived names: the object at 0x17ac668, passed with the registration of "CustomRenderExt" as the
 * ninth argument: its first quadword is the vptr 0x16ae8c8 (the vtable at 0x16ae8b8, no type
 * information); not traced */
class Object016ae8b8;
extern Object016ae8b8 D_17ac668;

/* the registered types of MeshCombiner, MeshCombinerSourceInfo, CustomRenderExt, Combiner2BBC */
extern Type00503fb0 *D_581b788; /* derived name */
extern Type00503fb0 *D_581b780; /* derived name */
extern Type00503fb0 *D_581b798; /* derived name */
extern Type00503fb0 *D_581b790; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x581b7a8 (guard 0x581b7a0),
 * 0x57ca528 (guard 0x57ca520), 0x581b8e0 (guard 0x581b8d8), 0x57ca868 (guard 0x57ca860), 0x581b910
 * (guard 0x581b908), 0x581b920 (guard 0x581b918), 0x581b8f0 (guard 0x581b8e8), 0x581b900 (guard
 * 0x581b8f8)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &meshCombinerSourceInfoName() /* derived name */
{
    static Name D_581b7a8("MeshCombinerSourceInfo", false);
    return D_581b7a8;
}

inline const Name &streamBufferName() /* derived name */
{
    static Name D_57ca528("StreamBuffer", false);
    return D_57ca528;
}

inline const Name &meshCombinerName() /* derived name */
{
    static Name D_581b8e0("MeshCombiner", false);
    return D_581b8e0;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &customRenderExtName() /* derived name */
{
    static Name D_581b910("CustomRenderExt", false);
    return D_581b910;
}

inline const Name &renderExtName() /* derived name */
{
    static Name D_581b920("RenderExt", false);
    return D_581b920;
}

inline const Name &combiner2BBCName() /* derived name */
{
    static Name D_581b8f0("Combiner2BBC", false);
    return D_581b8f0;
}

inline const Name &boundingBoxCalculatorName() /* derived name */
{
    static Name D_581b900("BoundingBoxCalculator", false);
    return D_581b900;
}

/* derived names: the named values of "flags": guarded static tables (0x581b7b8, guard 0x581b7b0,
 * vtable 0x16c7020; each registered with its destructor through __cxa_atexit) */
inline Object016c7020 &flagsNames0581b7b8() /* derived name */
{
    static Object016c7020 D_581b7b8;
    return D_581b7b8;
}

/* derived names: the registration of the class "MeshCombiner" under "Entity" (0x260 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "Flags" at +0x238 (kind 0x1), on the table flagsNames0581b7b8; "gridSize" at +0x23c
 * (kind 0x0, flags 0x2); "sources" at +0x240 (kind 0xc, flags 0x1); "indirect" at +0x248 (kind 0xc,
 * flags 0x1); "numVerts" at +0x250 (kind 0x0, flags 0x1); "numTris" at +0x254 (kind 0x0, flags
 * 0x1); then the registry's entry (0x81cab4) */
inline void registerMeshCombiner()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581b788) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames0581b7b8();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Combine"), 0, 1, 0);
            flagsTable.set(Name("BakedGeometry"), 1, 1, 0);
            flagsTable.set(Name("ReserveIndirect"), 2, 0, 0);
            flagsTable.set(Name("NoShadow"), 3, 0, 0);
            flagsTable.set(Name("NoSunShadow"), 4, 0, 0);
            flagsTable.set(Name("LOD05"), 5, 0, 0);
            flagsTable.set(Name("NoScreening"), 6, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("Flags", false), 0x238);
        fields.push(field);
        field.set(0x0, 0x2, Name("gridSize", false), noTypeName(), 0x23c);
        fields.push(field);
        field.set(0xc, 0x1, Name("sources", false), meshCombinerSourceInfoName(), 0x240);
        fields.push(field);
        field.set(0xc, 0x1, Name("indirect", false), streamBufferName(), 0x248);
        fields.push(field);
        field.set(0x0, 0x1, Name("numVerts", false), noTypeName(), 0x250);
        fields.push(field);
        field.set(0x0, 0x1, Name("numTris", false), noTypeName(), 0x254);
        fields.push(field);
        fields.lock.unlock();
        D_581b788 = FUN_00cbb0e0(D_5945a38, meshCombinerName(), entityName().index, 0x260, &fields,
                                 0x100, FUN_0081af10, FUN_0081b060, &D_17ac670, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "MeshCombinerSourceInfo" under "Object" (0xb8
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local array
 * under the array's lock: "resObj" at +0x28 (kind 0xc, flags 0x10005); "resname" at +0x40 (kind
 * 0xa, flags 0x10001); "parent" at +0x58 (kind 0xa, flags 0x10001); "pos" at +0x70 (kind 0x7, flags
 * 0x10001); "rot" at +0x88 (kind 0x7, flags 0x10021); "scl" at +0xa0 (kind 0x7, flags 0x10001);
 * then the registry's entry (0x81d6cf) */
inline void registerMeshCombinerSourceInfo()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581b780) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10005, Name("resObj", false), D_5949950[0], 0x28);
        fields.push(field);
        field.set(0xa, 0x10001, Name("resname", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0xa, 0x10001, Name("parent", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x7, 0x10001, Name("pos", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x7, 0x10021, Name("rot", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0x7, 0x10001, Name("scl", false), noTypeName(), 0xa0);
        fields.push(field);
        fields.lock.unlock();
        D_581b780 = FUN_00cbb0e0(D_5945a38, meshCombinerSourceInfoName(), D_5949950[0].index, 0xb8,
                                 &fields, 0x100, FUN_0081ac60, FUN_0081af00, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CustomRenderExt" under "RenderExt" (0x100 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x81daa8) */
inline void registerCustomRenderExt()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581b798) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_581b798 = FUN_00cbb0e0(D_5945a38, customRenderExtName(), renderExtName().index, 0x100,
                                 &fields, 0x100, FUN_0081b200, FUN_0081b350, &D_17ac668, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "Combiner2BBC" under "BoundingBoxCalculator" (0x40
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local array
 * under the array's lock: "meshes" at +0x28 (kind 0xc, flags 0x10001); then the registry's entry
 * (0x81df95) */
inline void registerCombiner2BBC()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581b790) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10001, Name("meshes", false), entityName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_581b790 = FUN_00cbb0e0(D_5945a38, combiner2BBCName(), boundingBoxCalculatorName().index,
                                 0x40, &fields, 0x100, FUN_0081b070, FUN_0081b1f0, 0, 0);
    }
    D_16dc090 = saved;
}

// NONMATCHING: 2061/2072 in the wide mini (r80/run80.sh, after D115): the third registration's
// creators (0x81da89, 0x81da95) both go through rax in the base after the object's lea; here they
// are loaded into rdi and rsi first (as leaf_00a2b8c0.cpp).
/* derived name: the registrations of "MeshCombiner" and "MeshCombinerSourceInfo" and "CustomRenderExt" and "Combiner2BBC", in this order */
void FUN_0081bb10()
{
    registerMeshCombiner();
    registerMeshCombinerSourceInfo();
    registerCustomRenderExt();
    registerCombiner2BBC();
}
