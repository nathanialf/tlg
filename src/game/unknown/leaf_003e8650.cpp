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
 * (leaf_003e84f0.cpp, leaf_003e8640.cpp, leaf_003e7730.cpp, leaf_003e78c0.cpp, leaf_003e79d0.cpp,
 * leaf_003e7b20.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_003e84f0(void *, const Name &name);
void FUN_003e8640(Object00cb65f0 *object);
Object016b9108 *FUN_003e7730(void *, const Name &name);
void FUN_003e78c0(Object00cb65f0 *object);
Object016b9108 *FUN_003e79d0(void *, const Name &name);
void FUN_003e7b20(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of Ai2ObstacleMngr, Ai2Obstacle, Ai2ObstacleExt */
extern Type00503fb0 *D_57d2438; /* derived name */
extern Type00503fb0 *D_57d2428; /* derived name */
extern Type00503fb0 *D_57d2430; /* derived name */

/* derived names: guarded name statics (0x57d2a30 (guard 0x57d2a28), 0x57c9dc8 (guard 0x57c9dc0),
 * 0x57d2448 (guard 0x57d2440), 0x57d2a20 (guard 0x57d2a18), 0x57ca3b8 (guard 0x57ca3b0)), each
 * registered with Name's destructor 0x1331800 */
inline const Name &ai2ObstacleMngrName() /* derived name */
{
    static Name D_57d2a30("Ai2ObstacleMngr", false);
    return D_57d2a30;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &ai2ObstacleName() /* derived name */
{
    static Name D_57d2448("Ai2Obstacle", false);
    return D_57d2448;
}

inline const Name &ai2ObstacleExtName() /* derived name */
{
    static Name D_57d2a20("Ai2ObstacleExt", false);
    return D_57d2a20;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the named values of "navmeshType", "attribute", "launcher", "drawChara",
 * "drawFlags": guarded static tables (0x57d2458, guard 0x57d2450, vtable 0x16c7020; 0x57d2580,
 * guard 0x57d2578, vtable 0x16c7020; 0x57d26a8, guard 0x57d26a0, vtable 0x16c7020; 0x57d27d0, guard
 * 0x57d27c8, vtable 0x16c7020; 0x57d28f8, guard 0x57d28f0, vtable 0x16c7020; each registered with
 * its destructor through __cxa_atexit) */
inline Object016c7020 &navmeshTypeNames057d2458() /* derived name */
{
    static Object016c7020 D_57d2458;
    return D_57d2458;
}

inline Object016c7020 &attributeNames057d2580() /* derived name */
{
    static Object016c7020 D_57d2580;
    return D_57d2580;
}

inline Object016c7020 &launcherNames057d26a8() /* derived name */
{
    static Object016c7020 D_57d26a8;
    return D_57d26a8;
}

inline Object016c7020 &drawCharaNames057d27d0() /* derived name */
{
    static Object016c7020 D_57d27d0;
    return D_57d27d0;
}

inline Object016c7020 &drawFlagsNames057d28f8() /* derived name */
{
    static Object016c7020 D_57d28f8;
    return D_57d28f8;
}

/* derived names: the registration of the class "Ai2ObstacleMngr" under "Object" (0x6070 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): no fields; the local array locked and unlocked, then the registry's entry
 * (0x3e886f) */
inline void registerAi2ObstacleMngr()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d2438) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_57d2438 = FUN_00cbb0e0(D_5945a38, ai2ObstacleMngrName(), D_5949950[0].index, 0x6070,
                                 &fields, 0x100, FUN_003e84f0, FUN_003e8640, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "Ai2Obstacle" under "Object" (0xb0 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "offsetTrs" at +0x30 (kind 0x7); "offsetDist" at +0x40 (kind 0x4, flags 0x1);
 * "offsetRot" at +0x50 (kind 0x7, flags 0x1); "radius" at +0x60 (kind 0x4); "height" at +0x64 (kind
 * 0x4); then the registry's entry (0x3e92db) */
inline void registerAi2Obstacle()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d2428) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x7, 0x0, Name("offsetTrs", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0x1, Name("offsetDist", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x7, 0x1, Name("offsetRot", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x4, 0x0, Name("radius", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("height", false), noTypeName(), 0x64);
        fields.push(field);
        fields.lock.unlock();
        D_57d2428 = FUN_00cbb0e0(D_5945a38, ai2ObstacleName(), D_5949950[0].index, 0xb0, &fields,
                                 0x100, FUN_003e7730, FUN_003e78c0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "Ai2ObstacleExt" under "EntityExt" (0xc0 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "valid" at +0x50 (kind 0x0); "childObstacles" at +0x38 (kind 0xc, flags 0x10000);
 * "navmeshType" at +0x80 (kind 0x1), on the table navmeshTypeNames057d2458; "attribute" at +0xa8 (kind
 * 0x1), on the table attributeNames057d2580; "launcher" at +0xa4 (kind 0x1, flags 0x12), on the table
 * launcherNames057d26a8; "drawChara" at +0xb8 (kind 0x1, flags 0x12), on the table drawCharaNames057d27d0;
 * "drawFlags" at +0xbc (kind 0x1, flags 0x12), on the table drawFlagsNames057d28f8; then the registry's
 * entry (0x3ea7fd) */
inline void registerAi2ObstacleExt()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d2430) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x0, Name("valid", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0xc, 0x10000, Name("childObstacles", false), ai2ObstacleName(), 0x38);
        fields.push(field);
        Object016c7020 &navmeshTypeTable = navmeshTypeNames057d2458();
        if (navmeshTypeTable.size() == 0) {
            navmeshTypeTable.set(Name("Condor"), 0, 0, 0);
            navmeshTypeTable.set(Name("Soldier"), 1, 0, 0);
            navmeshTypeTable.set(Name("Footstep"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x0, &navmeshTypeTable, Name("navmeshType", false), 0x80);
        fields.push(field);
        Object016c7020 &attributeTable = attributeNames057d2580();
        if (attributeTable.size() == 0)
            attributeTable.set(Name("FootstepPriority"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &attributeTable, Name("attribute", false), 0xa8);
        fields.push(field);
        Object016c7020 &launcherTable = launcherNames057d26a8();
        if (launcherTable.size() == 0)
            launcherTable.set(Name("Refresh"), 0, 0, 0);
        field.setNamed(0x1, 0x12, &launcherTable, Name("launcher", false), 0xa4);
        fields.push(field);
        Object016c7020 &drawCharaTable = drawCharaNames057d27d0();
        if (drawCharaTable.size() == 0) {
            drawCharaTable.set(Name("Condor"), 0, 0, 0);
            drawCharaTable.set(Name("Soldier"), 1, 0, 0);
            drawCharaTable.set(Name("Footstep"), 2, 0, 0);
        }
        field.setNamed(0x1, 0x12, &drawCharaTable, Name("drawChara", false), 0xb8);
        fields.push(field);
        Object016c7020 &drawFlagsTable = drawFlagsNames057d28f8();
        if (drawFlagsTable.size() == 0)
            drawFlagsTable.set(Name("Ref"), 0, 0, 0);
        field.setNamed(0x1, 0x12, &drawFlagsTable, Name("drawFlags", false), 0xbc);
        fields.push(field);
        fields.lock.unlock();
        D_57d2430 = FUN_00cbb0e0(D_5945a38, ai2ObstacleExtName(), entityExtName().index, 0xc0,
                                 &fields, 0x100, FUN_003e79d0, FUN_003e7b20, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: the registrations of "Ai2ObstacleMngr" and "Ai2Obstacle" and "Ai2ObstacleExt", in this order */
void FUN_003e8650()
{
    registerAi2ObstacleMngr();
    registerAi2Obstacle();
    registerAi2ObstacleExt();
}
