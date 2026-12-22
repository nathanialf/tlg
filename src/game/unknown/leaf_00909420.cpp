/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object016cac28.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_00908970.cpp, leaf_00908b70.cpp, leaf_0090ced0.cpp, leaf_00909410.cpp, leaf_00b36130.cpp, leaf_00b36280.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00908970(void *, const Name &name);
void FUN_00908b70(Object00cb65f0 *object);
Object016b9108 *FUN_009091b0(void *, const Name &name);
void FUN_00909410(Object00cb65f0 *object);
Object016b9108 *FUN_00b36130(void *, const Name &name);
void FUN_00b36280(Object00cb65f0 *object);

Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of Navmesh, NavmeshManager, NavmeshChecker */
extern Type00503fb0 *D_581fe00; /* derived name */
extern Type00503fb0 *D_5820098; /* derived name */
extern Type00503fb0 *D_5832e28; /* derived name */

/* derived names: guarded name statics (0x57ceac8 (guard 0x57ceac0), 0x57c9dc8 (guard 0x57c9dc0), 0x57d4a78 (guard 0x57d4a70), 0x57ca868 (guard 0x57ca860), 0x58200a8 (guard 0x58200a0), 0x57c93b0 (guard 0x57c93a8), 0x5832e98 (guard 0x5832e90)), each registered with
 * Name's destructor 0x1331800 */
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

inline const Name &navmeshName() /* derived name */
{
    static Name D_57d4a78("Navmesh", false);
    return D_57d4a78;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &navmeshManagerName() /* derived name */
{
    static Name D_58200a8("NavmeshManager", false);
    return D_58200a8;
}

inline const Name &taskName() /* derived name */
{
    static Name D_57c93b0("Task", false);
    return D_57c93b0;
}

inline const Name &navmeshCheckerName() /* derived name */
{
    static Name D_5832e98("NavmeshChecker", false);
    return D_5832e98;
}

/* derived names: the named values of "debugDraw", "creationFlags", "userFlagType", "queryType": guarded static tables (0x581fe10, guard 0x581fe08, vtable 0x16c7020; 0x581ff38, guard 0x581ff30, vtable 0x16c7020; 0x5820060, guard 0x5820058, vtable 0x16c73a8; 0x5832e38, guard 0x5832e30, vtable 0x16cac28; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &debugDrawNames0581fe10() /* derived name */
{
    static Object016c7020 D_581fe10;
    return D_581fe10;
}

inline Object016c7020 &creationFlagsNames0581ff38() /* derived name */
{
    static Object016c7020 D_581ff38;
    return D_581ff38;
}

inline Object016c73a8 &userFlagTypeNames05820060() /* derived name */
{
    static Object016c73a8 D_5820060;
    return D_5820060;
}

inline Object016cac28 &queryTypeNames05832e38() /* derived name */
{
    static Object016cac28 D_5832e38;
    return D_5832e38;
}

/* derived names: the registration of the class "Navmesh" under "Entity" (0x4e0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "creationFlags" at +0x4b8 (kind 0x1, flags 0x0, on the table creationFlagsNames); "userFlagType" at +0x4bc (kind 0x0, flags 0x0, on the table userFlagTypeNames); "DebugDraw" at +0x4c0 (kind 0x1, flags 0x0, on the table debugDrawNames); "Path" at +0x4a8 (kind 0xc, flags 0x0); "dispColor" at +0x4a0 (kind 0x9, flags 0x0); "agentHeight" at +0x4c4 (kind 0x4, flags 0x0); "agentRadius" at +0x4c8 (kind 0x4, flags 0x0); "agentMaxClimb" at +0x4cc (kind 0x4, flags 0x0); "agentMaxSlope" at +0x4d0 (kind 0x4, flags 0x0); "agentDisableRadiusOnTheCliff" at +0x4d8 (kind 0x1, flags 0x0); "regionMinSize" at +0x4d4 (kind 0x4, flags 0x0); "pathType" at +0x4b0 (kind 0xa, flags 0x0); "subType" at +0x4b4 (kind 0xa, flags 0x0); "Idle" at +0x4dc (kind 0x1, flags 0x3); then the registry's entry (0x90b3d0) */
inline void registerNavmesh()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_581fe00) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &debugDrawTable = debugDrawNames0581fe10();
        if (debugDrawTable.size() == 0) {
            debugDrawTable.set(Name("QueueUpdate"), 0, 0, 0);
            debugDrawTable.set(Name("ShowBoundingBox"), 1, 0, 0);
            debugDrawTable.set(Name("ShowMesh"), 2, 0, 0);
            debugDrawTable.set(Name("DisableDepthTest"), 3, 0, 0);
            debugDrawTable.set(Name("AlwaysDrawLine"), 4, 0, 0);
            debugDrawTable.set(Name("ShowInputBb"), 5, 0, 0);
            debugDrawTable.set(Name("ShowAllCutVolume"), 6, 0, 0);
            debugDrawTable.set(Name("ShowTileBound"), 7, 0, 0);
        }
        Object016c7020 &creationFlagsTable = creationFlagsNames0581ff38();
        if (creationFlagsTable.size() == 0) {
            creationFlagsTable.set(Name("ForceRefresh"), 0, 0, 0);
            creationFlagsTable.set(Name("NeedsVisibleMesh"), 2, 0, 0);
        }
        Object016c73a8 &userFlagTypeTable = userFlagTypeNames05820060();
        if (userFlagTypeTable.size() == 0) {
            userFlagTypeTable.add(Name("UseCollisionFilter"), 0);
            userFlagTypeTable.add(Name("Navmesh_CondorAI"), 1);
            userFlagTypeTable.add(Name("Navmesh_SoldierAI"), 2);
            userFlagTypeTable.add(Name("Navmesh_PA"), 3);
        }
        field.setNamed(0x1, 0x0, &creationFlagsTable, Name("creationFlags", false), 0x4b8);
        fields.push(field);
        field.setNamed(0x0, 0x0, &userFlagTypeTable, Name("userFlagType", false), 0x4bc);
        fields.push(field);
        field.setNamed(0x1, 0x0, &debugDrawTable, Name("DebugDraw", false), 0x4c0);
        fields.push(field);
        field.set(0xc, 0x0, Name("Path", false), pathName(), 0x4a8);
        fields.push(field);
        field.set(0x9, 0x0, Name("dispColor", false), noTypeName(), 0x4a0);
        fields.push(field);
        field.set(0x4, 0x0, Name("agentHeight", false), noTypeName(), 0x4c4);
        fields.push(field);
        field.set(0x4, 0x0, Name("agentRadius", false), noTypeName(), 0x4c8);
        fields.push(field);
        field.set(0x4, 0x0, Name("agentMaxClimb", false), noTypeName(), 0x4cc);
        fields.push(field);
        field.set(0x4, 0x0, Name("agentMaxSlope", false), noTypeName(), 0x4d0);
        fields.push(field);
        field.set(0x1, 0x0, Name("agentDisableRadiusOnTheCliff", false), noTypeName(), 0x4d8);
        fields.push(field);
        field.set(0x4, 0x0, Name("regionMinSize", false), noTypeName(), 0x4d4);
        fields.push(field);
        field.set(0xa, 0x0, Name("pathType", false), noTypeName(), 0x4b0);
        fields.push(field);
        field.set(0xa, 0x0, Name("subType", false), noTypeName(), 0x4b4);
        fields.push(field);
        field.set(0x1, 0x3, Name("Idle", false), noTypeName(), 0x4dc);
        fields.push(field);
        fields.lock.unlock();
        D_581fe00 = FUN_00cbb0e0(D_5945a38, navmeshName(), entityName().index, 0x4e0, &fields,
                                 0x100, FUN_00908970, FUN_00908b70, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "NavmeshManager" under "Task" (0x120 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry (0x90b7a5) */
inline void registerNavmeshManager()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5820098) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5820098 = FUN_00cbb0e0(D_5945a38, navmeshManagerName(), taskName().index, 0x120, &fields,
                                 0x100, FUN_009091b0, FUN_00909410, 0, 2);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "NavmeshChecker" under "Entity" (0x290 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "queryType" at +0x23c (kind 0x0, flags 0x0, on the table queryTypeNames); "inFromExtents" at +0x270 (kind 0x7, flags 0x0); "inToExtents" at +0x280 (kind 0x7, flags 0x0); "areaId" at +0x250 (kind 0x1, flags 0x0); "areaCost" at +0x254 (kind 0x4, flags 0x0); "yfit" at +0x258 (kind 0x0, flags 0x0); "raycastVUpperLimit" at +0x25c (kind 0x4, flags 0x0); "raycastVBack" at +0x260 (kind 0x0, flags 0x0); "navmeshName" at +0x238 (kind 0xa, flags 0x0); then the registry's entry (0x90cd1e) */
inline void registerNavmeshChecker()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5832e28) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016cac28 &queryTypeTable = queryTypeNames05832e38();
        if (queryTypeTable.size() == 0) {
            queryTypeTable.add(Name("NearestPosition"), 0);
            queryTypeTable.add(Name("Raycast"), 1);
            queryTypeTable.add(Name("RaycastV"), 2);
            queryTypeTable.add(Name("StraightPath"), 3);
            queryTypeTable.add(Name("DispHf"), 4);
            queryTypeTable.add(Name("DispChf"), 5);
            queryTypeTable.add(Name("DispLset"), 6);
            queryTypeTable.add(Name("AreaSize"), 7);
        }
        field.setNamed(0x0, 0x0, &queryTypeTable, Name("queryType", false), 0x23c);
        fields.push(field);
        field.set(0x7, 0x0, Name("inFromExtents", false), noTypeName(), 0x270);
        fields.push(field);
        field.set(0x7, 0x0, Name("inToExtents", false), noTypeName(), 0x280);
        fields.push(field);
        field.set(0x1, 0x0, Name("areaId", false), noTypeName(), 0x250);
        fields.push(field);
        field.set(0x4, 0x0, Name("areaCost", false), noTypeName(), 0x254);
        fields.push(field);
        field.set(0x0, 0x0, Name("yfit", false), noTypeName(), 0x258);
        fields.push(field);
        field.set(0x4, 0x0, Name("raycastVUpperLimit", false), noTypeName(), 0x25c);
        fields.push(field);
        field.set(0x0, 0x0, Name("raycastVBack", false), noTypeName(), 0x260);
        fields.push(field);
        field.set(0xa, 0x0, Name("navmeshName", false), noTypeName(), 0x238);
        fields.push(field);
        fields.lock.unlock();
        D_5832e28 = FUN_00cbb0e0(D_5945a38, navmeshCheckerName(), entityName().index, 0x290,
                                 &fields, 0x100, FUN_00b36130, FUN_00b36280, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: the registrations of "Navmesh" and "NavmeshManager" and "NavmeshChecker", in this order */
void FUN_00909420()
{
    registerNavmesh();
    registerNavmeshManager();
    registerNavmeshChecker();
}
