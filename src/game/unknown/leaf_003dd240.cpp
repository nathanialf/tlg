/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_003dd060.cpp, leaf_003dd230.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_003dd060(void *, const Name &name);
void FUN_003dd230(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of CondorMoveRegulationExt */
extern Type00503fb0 *D_57d1ec0; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57d2120 (guard 0x57d2118), 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &condorMoveRegulationExtName() /* derived name */
{
    static Name D_57d2120("CondorMoveRegulationExt", false);
    return D_57d2120;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the named values of "debugFlags", "dispFlags": guarded static tables (0x57d1ed0, guard 0x57d1ec8, vtable 0x16c7020; 0x57d1ff8, guard 0x57d1ff0, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &debugFlagsNames057d1ed0() /* derived name */
{
    static Object016c7020 D_57d1ed0;
    return D_57d1ed0;
}

inline Object016c7020 &dispFlagsNames057d1ff8() /* derived name */
{
    static Object016c7020 D_57d1ff8;
    return D_57d1ff8;
}

/* derived names: the registration of the class "CondorMoveRegulationExt" under "EntityExt" (0xa0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "checkInterval" at +0x38 (kind 0x4); "geoOffsetY" at +0x94 (kind 0x4); "minNmWidth" at +0x3c
 * (kind 0x4); "debugFlags" at +0x40 (kind 0x1, on the table debugFlagsNames); "dispFlags" at +0x98
 * (kind 0x1, on the table dispFlagsNames); then the registry's entry (0x3ddef7) */
void FUN_003dd240(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d1ec0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("checkInterval", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("geoOffsetY", false), noTypeName(), 0x94);
        fields.push(field);
        field.set(0x4, 0x0, Name("minNmWidth", false), noTypeName(), 0x3c);
        fields.push(field);
        Object016c7020 &debugFlagsTable = debugFlagsNames057d1ed0();
        if (debugFlagsTable.size() == 0)
            debugFlagsTable.set(Name("Reset"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &debugFlagsTable, Name("debugFlags", false), 0x40);
        fields.push(field);
        Object016c7020 &dispFlagsTable = dispFlagsNames057d1ff8();
        if (dispFlagsTable.size() == 0) {
            dispFlagsTable.set(Name("NavmeshSpace"), 0, 0, 0);
            dispFlagsTable.set(Name("GeometrySpace"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &dispFlagsTable, Name("dispFlags", false), 0x98);
        fields.push(field);
        fields.lock.unlock();
        D_57d1ec0 = FUN_00cbb0e0(D_5945a38, condorMoveRegulationExtName(), entityExtName().index,
                                 0xa0, &fields, flags, create ? create : FUN_003dd060,
                                 destroy ? destroy : FUN_003dd230, 0, 0);
    }
    D_16dc090 = saved;
}
