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
 * (leaf_003442a0.cpp, leaf_00344440.cpp, leaf_00344510.cpp, leaf_00344660.cpp, leaf_00344900.cpp,
 * leaf_00344a50.cpp, leaf_00351a80.cpp, leaf_00351bd0.cpp, leaf_003518e0.cpp, leaf_00351a70.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_003442a0(void *, const Name &name);
void FUN_00344440(Object00cb65f0 *object);
Object016b9108 *FUN_00344510(void *, const Name &name);
void FUN_00344660(Object00cb65f0 *object);
Object016b9108 *FUN_00344900(void *, const Name &name);
void FUN_00344a50(Object00cb65f0 *object);
Object016b9108 *FUN_00351a80(void *, const Name &name);
void FUN_00351bd0(Object00cb65f0 *object);
Object016b9108 *FUN_003518e0(void *, const Name &name);
void FUN_00351a70(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of CondorCmnNode, CondorCmnEdge, CondorCmnPath, CondorCmnPathTool, CondorCmnPathSpchkVol */
extern Type00503fb0 *D_57ce8f0; /* derived name */
extern Type00503fb0 *D_57ce8f8; /* derived name */
extern Type00503fb0 *D_57ce900; /* derived name */
extern Type00503fb0 *D_57cebe8; /* derived name */
extern Type00503fb0 *D_57cebe0; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57ce910 (guard 0x57ce908),
 * 0x57ce920 (guard 0x57ce918), 0x57cea58 (guard 0x57cea50), 0x57cea68 (guard 0x57cea60), 0x57ceab8
 * (guard 0x57ceab0), 0x57ceac8 (guard 0x57ceac0), 0x57cebf8 (guard 0x57cebf0), 0x57cef80 (guard
 * 0x57cef78), 0x57ca868 (guard 0x57ca860)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &condorCmnNodeName() /* derived name */
{
    static Name D_57ce910("CondorCmnNode", false);
    return D_57ce910;
}

inline const Name &pathNodeName() /* derived name */
{
    static Name D_57ce920("PathNode", false);
    return D_57ce920;
}

inline const Name &condorCmnEdgeName() /* derived name */
{
    static Name D_57cea58("CondorCmnEdge", false);
    return D_57cea58;
}

inline const Name &pathEdgeName() /* derived name */
{
    static Name D_57cea68("PathEdge", false);
    return D_57cea68;
}

inline const Name &condorCmnPathName() /* derived name */
{
    static Name D_57ceab8("CondorCmnPath", false);
    return D_57ceab8;
}

inline const Name &pathName() /* derived name */
{
    static Name D_57ceac8("Path", false);
    return D_57ceac8;
}

inline const Name &condorCmnPathSpchkVolName() /* derived name */
{
    static Name D_57cebf8("CondorCmnPathSpchkVol", false);
    return D_57cebf8;
}

inline const Name &condorCmnPathToolName() /* derived name */
{
    static Name D_57cef80("CondorCmnPathTool", false);
    return D_57cef80;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

/* derived names: the named values of "aiFlags": guarded static tables (0x57ce930, guard 0x57ce928,
 * vtable 0x16c7020; each registered with its destructor through __cxa_atexit) */
inline Object016c7020 &aiFlagsNames057ce930() /* derived name */
{
    static Object016c7020 D_57ce930;
    return D_57ce930;
}

/* derived names: the named values of "execFlags", "dispFlags", "rayFilter": guarded static tables
 * (0x57cec08, guard 0x57cec00, vtable 0x16c7020; 0x57ced30, guard 0x57ced28, vtable 0x16c7020;
 * 0x57cee58, guard 0x57cee50, vtable 0x16c7020; each registered with its destructor through
 * __cxa_atexit) */
inline Object016c7020 &execFlagsNames057cec08() /* derived name */
{
    static Object016c7020 D_57cec08;
    return D_57cec08;
}

inline Object016c7020 &dispFlagsNames057ced30() /* derived name */
{
    static Object016c7020 D_57ced30;
    return D_57ced30;
}

inline Object016c7020 &rayFilterNames057cee58() /* derived name */
{
    static Object016c7020 D_57cee58;
    return D_57cee58;
}

/* derived names: the registration of the class "CondorCmnNode" under "PathNode" (0x260 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "edgeIdx" at +0x248 (kind 0x1, flags 0x10000); then the registry's entry (0x345399)
 * */
inline void registerCondorCmnNode()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57ce8f0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x1, 0x10000, Name("edgeIdx", false), noTypeName(), 0x248);
        fields.push(field);
        fields.lock.unlock();
        D_57ce8f0 = FUN_00cbb0e0(D_5945a38, condorCmnNodeName(), pathNodeName().index, 0x260,
                                 &fields, 0x100, FUN_003442a0, FUN_00344440, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CondorCmnEdge" under "PathEdge" (0x2a0 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "aiFlags" at +0x280 (kind 0x1), on the table aiFlagsNames057ce930; "pathWalkDoorPos" at
 * +0x288 (kind 0x4); "spaceInfo" at +0x260 (kind 0x7, flags 0x10000); "isFocus" at +0x28c (kind
 * 0x0, flags 0x12); "isStrong" at +0x290 (kind 0x0, flags 0x12); then the registry's entry
 * (0x3461c1) */
inline void registerCondorCmnEdge()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57ce8f8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &aiFlagsTable = aiFlagsNames057ce930();
        if (aiFlagsTable.size() == 0) {
            aiFlagsTable.set(Name("Turn"), 0, 0, 0);
            aiFlagsTable.set(Name("Crawl"), 1, 0, 0);
            aiFlagsTable.set(Name("PathFit"), 2, 0, 0);
            aiFlagsTable.set(Name("SearchOnly"), 3, 0, 0);
            aiFlagsTable.set(Name("Pillar"), 4, 0, 0);
        }
        field.setNamed(0x1, 0x0, &aiFlagsTable, Name("aiFlags", false), 0x280);
        fields.push(field);
        field.set(0x4, 0x0, Name("pathWalkDoorPos", false), noTypeName(), 0x288);
        fields.push(field);
        field.set(0x7, 0x10000, Name("spaceInfo", false), noTypeName(), 0x260);
        fields.push(field);
        field.set(0x0, 0x12, Name("isFocus", false), noTypeName(), 0x28c);
        fields.push(field);
        field.set(0x0, 0x12, Name("isStrong", false), noTypeName(), 0x290);
        fields.push(field);
        fields.lock.unlock();
        D_57ce8f8 = FUN_00cbb0e0(D_5945a38, condorCmnEdgeName(), pathEdgeName().index, 0x2a0,
                                 &fields, 0x100, FUN_00344510, FUN_00344660, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CondorCmnPath" under "Path" (0x2f0 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "isFocus" at +0x2a4 (kind 0x0, flags 0x12); "pathWalk" at +0x2a8 (kind 0x0);
 * "pathWalkRequest" at +0x2ac (kind 0x0, flags 0x12); "pathWalkBhvPathReady" at +0x2b0 (kind 0x0,
 * flags 0x12); "pathWalkIndex" at +0x2b4 (kind 0x1, flags 0x12); "pathWalkType" at +0x2b8 (kind
 * 0xa, flags 0x12); "pathWalkStartIndex" at +0x2bc (kind 0x0, flags 0x12); "pathWalkGoalIndex" at
 * +0x2c0 (kind 0x0, flags 0x12); "pathWalkIsLoop" at +0x2c4 (kind 0x0, flags 0x12);
 * "pathWalkIsGoal" at +0x2c8 (kind 0x0, flags 0x12); "pathWalkIsNeckSupport" at +0x2cc (kind 0x0,
 * flags 0x12); "pathWalkPivotSetName" at +0x2d0 (kind 0xa, flags 0x12); "pathWalkLookAtLength" at
 * +0x2d4 (kind 0x4, flags 0x12); then the registry's entry (0x347901) */
inline void registerCondorCmnPath()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57ce900) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x12, Name("isFocus", false), noTypeName(), 0x2a4);
        fields.push(field);
        field.set(0x0, 0x0, Name("pathWalk", false), noTypeName(), 0x2a8);
        fields.push(field);
        field.set(0x0, 0x12, Name("pathWalkRequest", false), noTypeName(), 0x2ac);
        fields.push(field);
        field.set(0x0, 0x12, Name("pathWalkBhvPathReady", false), noTypeName(), 0x2b0);
        fields.push(field);
        field.set(0x1, 0x12, Name("pathWalkIndex", false), noTypeName(), 0x2b4);
        fields.push(field);
        field.set(0xa, 0x12, Name("pathWalkType", false), noTypeName(), 0x2b8);
        fields.push(field);
        field.set(0x0, 0x12, Name("pathWalkStartIndex", false), noTypeName(), 0x2bc);
        fields.push(field);
        field.set(0x0, 0x12, Name("pathWalkGoalIndex", false), noTypeName(), 0x2c0);
        fields.push(field);
        field.set(0x0, 0x12, Name("pathWalkIsLoop", false), noTypeName(), 0x2c4);
        fields.push(field);
        field.set(0x0, 0x12, Name("pathWalkIsGoal", false), noTypeName(), 0x2c8);
        fields.push(field);
        field.set(0x0, 0x12, Name("pathWalkIsNeckSupport", false), noTypeName(), 0x2cc);
        fields.push(field);
        field.set(0xa, 0x12, Name("pathWalkPivotSetName", false), noTypeName(), 0x2d0);
        fields.push(field);
        field.set(0x4, 0x12, Name("pathWalkLookAtLength", false), noTypeName(), 0x2d4);
        fields.push(field);
        fields.lock.unlock();
        D_57ce900 = FUN_00cbb0e0(D_5945a38, condorCmnPathName(), pathName().index, 0x2f0, &fields,
                                 0x100, FUN_00344900, FUN_00344a50, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CondorCmnPathTool" under "Object" (0x110 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "execFlags" at +0x28 (kind 0x1, flags 0x12), on the table execFlagsNames057cec08;
 * "dispFlags" at +0x2c (kind 0x1, flags 0x12), on the table dispFlagsNames057ced30; "rayFilter" at +0xb4
 * (kind 0x1, flags 0x12), on the table rayFilterNames057cee58; "raySpan" at +0xb0 (kind 0x4, flags 0x12);
 * "dispAreaEdges" at +0xd0 (kind 0xa, flags 0x10012); "selectedPathName" at +0x3c (kind 0xa, flags
 * 0x12); "spchkVolHalfScl" at +0x40 (kind 0x7, flags 0x12); "spchkVols" at +0x50 (kind 0xc, flags
 * 0x10012); "nearSpaceEdgeQueryCheckPos" at +0xf0 (kind 0x7, flags 0x12);
 * "nearSpaceEdgeQueryCheckDir" at +0x100 (kind 0x7, flags 0x12); then the registry's entry
 * (0x3491bb) */
inline void registerCondorCmnPathTool()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57cebe8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &execFlagsTable = execFlagsNames057cec08();
        if (execFlagsTable.size() == 0) {
            execFlagsTable.set(Name("SpaceCheck"), 0, 0, 0);
            execFlagsTable.set(Name("FitGeometry"), 1, 0, 0);
            execFlagsTable.set(Name("BuildSpaceInfo"), 2, 0, 0);
            execFlagsTable.set(Name("NearSpaceEdgeQueryCheck"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x12, &execFlagsTable, Name("execFlags", false), 0x28);
        fields.push(field);
        Object016c7020 &dispFlagsTable = dispFlagsNames057ced30();
        if (dispFlagsTable.size() == 0) {
            dispFlagsTable.set(Name("SpaceCheck"), 0, 0, 0);
            dispFlagsTable.set(Name("FitGeometry"), 1, 0, 0);
            dispFlagsTable.set(Name("EdgeSpaceInfo"), 2, 0, 0);
            dispFlagsTable.set(Name("EdgeOnNavmeshCheck"), 3, 0, 0);
        }
        field.setNamed(0x1, 0x12, &dispFlagsTable, Name("dispFlags", false), 0x2c);
        fields.push(field);
        Object016c7020 &rayFilterTable = rayFilterNames057cee58();
        if (rayFilterTable.size() == 0) {
            rayFilterTable.set(Name("World"), 0, 0, 0);
            rayFilterTable.set(Name("CondorSpaceCheck"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x12, &rayFilterTable, Name("rayFilter", false), 0xb4);
        fields.push(field);
        field.set(0x4, 0x12, Name("raySpan", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0xa, 0x10012, Name("dispAreaEdges", false), noTypeName(), 0xd0);
        fields.push(field);
        field.set(0xa, 0x12, Name("selectedPathName", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x7, 0x12, Name("spchkVolHalfScl", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0xc, 0x10012, Name("spchkVols", false), condorCmnPathSpchkVolName(), 0x50);
        fields.push(field);
        field.set(0x7, 0x12, Name("nearSpaceEdgeQueryCheckPos", false), noTypeName(), 0xf0);
        fields.push(field);
        field.set(0x7, 0x12, Name("nearSpaceEdgeQueryCheckDir", false), noTypeName(), 0x100);
        fields.push(field);
        fields.lock.unlock();
        D_57cebe8 = FUN_00cbb0e0(D_5945a38, condorCmnPathToolName(), D_5949950[0].index, 0x110,
                                 &fields, 0x100, FUN_00351a80, FUN_00351bd0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "CondorCmnPathSpchkVol" under "Entity" (0x260
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x349595) */
inline void registerCondorCmnPathSpchkVol()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57cebe0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_57cebe0 = FUN_00cbb0e0(D_5945a38, condorCmnPathSpchkVolName(), entityName().index, 0x260,
                                 &fields, 0x100, FUN_003518e0, FUN_00351a70, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: the registrations of "CondorCmnNode" and "CondorCmnEdge" and "CondorCmnPath" and "CondorCmnPathTool" and "CondorCmnPathSpchkVol", in this order */
void FUN_00344f90()
{
    registerCondorCmnNode();
    registerCondorCmnEdge();
    registerCondorCmnPath();
    registerCondorCmnPathTool();
    registerCondorCmnPathSpchkVol();
}
