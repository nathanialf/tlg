/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_00823f50.cpp, leaf_00824110.cpp, leaf_00821ea0.cpp, leaf_00821ff0.cpp, leaf_00822000.cpp,
 * leaf_00822160.cpp, leaf_00822170.cpp, leaf_00822180.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00823f50(void *, const Name &name);
void FUN_00824110(Object00cb65f0 *object);
Object016b9108 *FUN_00821ea0(void *, const Name &name);
void FUN_00821ff0(Object00cb65f0 *object);
Object016b9108 *FUN_00822000(void *, const Name &name);
void FUN_00822160(Object00cb65f0 *object);
Object016b9108 *FUN_00822170(void *, const Name &name);
void FUN_00822180(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of PathManager, PathNode, PathEdge, Path */
extern Type00503fb0 *D_581bb90; /* derived name */
extern Type00503fb0 *D_581b928; /* derived name */
extern Type00503fb0 *D_581b930; /* derived name */
extern Type00503fb0 *D_581b938; /* derived name */

/* derived names: guarded name statics (0x57ceac8 (guard 0x57ceac0), 0x57c9dc8 (guard 0x57c9dc0),
 * 0x581bcc8 (guard 0x581bcc0), 0x581bcd8 (guard 0x581bcd0), 0x57c93b0 (guard 0x57c93a8), 0x57c9c48
 * (guard 0x57c9c40), 0x57ce920 (guard 0x57ce918), 0x57ca868 (guard 0x57ca860), 0x57cea68 (guard
 * 0x57cea60)), each registered with Name's destructor 0x1331800 */
inline const Name &pathName() /* derived name */
{
    static Name D_57ceac8("Path", false);
    return D_57ceac8;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &pathEditorName() /* derived name */
{
    static Name D_581bcc8("PathEditor", false);
    return D_581bcc8;
}

inline const Name &pathManagerName() /* derived name */
{
    static Name D_581bcd8("PathManager", false);
    return D_581bcd8;
}

inline const Name &taskName() /* derived name */
{
    static Name D_57c93b0("Task", false);
    return D_57c93b0;
}

inline const Name &debugGeometryName() /* derived name */
{
    static Name D_57c9c48("DebugGeometry", false);
    return D_57c9c48;
}

inline const Name &pathNodeName() /* derived name */
{
    static Name D_57ce920("PathNode", false);
    return D_57ce920;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &pathEdgeName() /* derived name */
{
    static Name D_57cea68("PathEdge", false);
    return D_57cea68;
}

/* derived names: the named values of "condition": guarded static tables (0x581bba0, guard
 * 0x581bb98, vtable 0x16c7020; each registered with its destructor through __cxa_atexit) */
inline Object016c7020 &conditionNames0581bba0() /* derived name */
{
    static Object016c7020 D_581bba0;
    return D_581bba0;
}

/* derived names: the named values of "attr": guarded static tables (0x581b948, guard 0x581b940,
 * vtable 0x16c7020; each registered with its destructor through __cxa_atexit) */
inline Object016c7020 &attrNames0581b948() /* derived name */
{
    static Object016c7020 D_581b948;
    return D_581b948;
}

/* derived names: the named values of "flags": guarded static tables (0x581ba70, guard 0x581ba68,
 * vtable 0x16c7020; each registered with its destructor through __cxa_atexit) */
inline Object016c7020 &flagsNames0581ba70() /* derived name */
{
    static Object016c7020 D_581ba70;
    return D_581ba70;
}

/* derived names: the registration of the class "PathManager" under "Task" (0xd8 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "condition" at +0x98 (kind 0x1, flags 0x1), on the table conditionNames0581bba0;
 * "paths" at +0xa0 (kind 0xc, flags 0x10000); "latestPath" at +0xb8 (kind 0xc); "reserveName" at
 * +0xc0 (kind 0xa); "editor" at +0xc8 (kind 0xc); then the registry's entry (0x824cf7) */
inline void registerPathManager()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581bb90) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &conditionTable = conditionNames0581bba0();
        if (conditionTable.size() == 0) {
            conditionTable.set(Name("Ticked"), 0, 0, 0);
            conditionTable.set(Name("LoadReserved"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x1, &conditionTable, Name("condition", false), 0x98);
        fields.push(field);
        field.set(0xc, 0x10000, Name("paths", false), pathName(), 0xa0);
        fields.push(field);
        field.set(0xc, 0x0, Name("latestPath", false), pathName(), 0xb8);
        fields.push(field);
        field.set(0xa, 0x0, Name("reserveName", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0xc, 0x0, Name("editor", false), pathEditorName(), 0xc8);
        fields.push(field);
        fields.lock.unlock();
        D_581bb90 = FUN_00cbb0e0(D_5945a38, pathManagerName(), taskName().index, 0xd8, &fields,
                                 0x100, FUN_00823f50, FUN_00824110, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "PathNode" under "Entity" (0x250 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "dbgGeom" at +0x240 (kind 0xc, flags 0x2); then the registry's entry (0x825255) */
inline void registerPathNode()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581b928) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x2, Name("dbgGeom", false), debugGeometryName(), 0x240);
        fields.push(field);
        fields.lock.unlock();
        D_581b928 = FUN_00cbb0e0(D_5945a38, pathNodeName(), entityName().index, 0x250, &fields,
                                 0x100, FUN_00821ea0, FUN_00821ff0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "PathEdge" under "Entity" (0x260 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "attr" at +0x248 (kind 0x1), on the table attrNames0581b948; "start" at +0x238
 * (kind 0xc, flags 0x4); "end" at +0x240 (kind 0xc, flags 0x4); "selected" at +0x24c (kind 0x0,
 * flags 0x2); "dbgGeom" at +0x250 (kind 0xc, flags 0x2); then the registry's entry (0x825fe1) */
inline void registerPathEdge()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581b930) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &attrTable = attrNames0581b948();
        if (attrTable.size() == 0) {
            attrTable.set(Name("Valid"), 0, 0, 0);
            attrTable.set(Name("Forward"), 1, 0, 0);
            attrTable.set(Name("Backward"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &attrTable, Name("attr", false), 0x248);
        fields.push(field);
        field.set(0xc, 0x4, Name("start", false), pathNodeName(), 0x238);
        fields.push(field);
        field.set(0xc, 0x4, Name("end", false), pathNodeName(), 0x240);
        fields.push(field);
        field.set(0x0, 0x2, Name("selected", false), noTypeName(), 0x24c);
        fields.push(field);
        field.set(0xc, 0x2, Name("dbgGeom", false), debugGeometryName(), 0x250);
        fields.push(field);
        fields.lock.unlock();
        D_581b930 = FUN_00cbb0e0(D_5945a38, pathEdgeName(), entityName().index, 0x260, &fields,
                                 0x100, FUN_00822000, FUN_00822160, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "Path" under "Entity" (0x2a0 bytes), once, on the
 * heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "flags" at +0x250 (kind 0x1), on the table flagsNames0581ba70; "nodes" at +0x258
 * (kind 0xc, flags 0x10004, third word 16); "edges" at +0x270 (kind 0xc, flags 0x10004, third word
 * 16); "folder" at +0x288 (kind 0xa, flags 0x2); then the registry's entry (0x826adf) */
inline void registerPath()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581b938) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames0581ba70();
        if (flagsTable.size() == 0)
            flagsTable.set(Name("Disable"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x250);
        fields.push(field);
        field.set(0xc, 0x10004, Name("nodes", false), pathNodeName(), 0x258, 16);
        fields.push(field);
        field.set(0xc, 0x10004, Name("edges", false), pathEdgeName(), 0x270, 16);
        fields.push(field);
        field.set(0xa, 0x2, Name("folder", false), noTypeName(), 0x288);
        fields.push(field);
        fields.lock.unlock();
        D_581b938 = FUN_00cbb0e0(D_5945a38, pathName(), entityName().index, 0x2a0, &fields, 0x100,
                                 FUN_00822170, FUN_00822180, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: the registrations of "PathManager" and "PathNode" and "PathEdge" and "Path", in this order */
void FUN_00824120()
{
    registerPathManager();
    registerPathNode();
    registerPathEdge();
    registerPath();
}
