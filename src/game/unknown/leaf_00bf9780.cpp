/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016cb078.h"
#include "tlg_game_object016d0298.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00bf9760.cpp, leaf_00bf9770.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00bf9760(void *, const Name &name);
void FUN_00bf9770(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of CurveData */
extern Type00503fb0 *D_58b6fc0; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x58b70a0 (guard 0x58b7098)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &curveDataName() /* derived name */
{
    static Name D_58b70a0("CurveData", false);
    return D_58b70a0;
}

/* derived names: the named values of "type", "points": guarded static tables (0x58b7000, guard 0x58b6ff8, vtable 0x16cb078; 0x58b7050, guard 0x58b7048, vtable 0x16d0298; each registered
 * with its destructor through __cxa_atexit) */
inline Object016cb078 &typeNames058b7000() /* derived name */
{
    static Object016cb078 D_58b7000;
    return D_58b7000;
}

inline Object016d0298 &pointsNames058b7050() /* derived name */
{
    static Object016d0298 D_58b7050;
    return D_58b7050;
}

/* derived names: the registration of the class "CurveData" under "Object" (0x50 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "type" at +0x24 (kind 0x0, flags 0x3, on the table typeNames); "points" at +0x28 (kind 0xe, flags
 * 0x10201, on the table pointsNames); "fps" at +0x40 (kind 0x4); "maxTime" at +0x44 (kind 0x4,
 * flags 0x1); then the registry's entry (0xbfa68f) */
void FUN_00bf9780(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58b6fc0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016cb078 &typeTable = typeNames058b7000();
        if (typeTable.size() == 0) {
            typeTable.add(Name("Float"), 0);
            typeTable.add(Name("Vector2"), 1);
            typeTable.add(Name("Vector3"), 2);
            typeTable.add(Name("Vector4"), 3);
            typeTable.add(Name("Quaternion"), 4);
            typeTable.add(Name("Color"), 5);
        }
        Object016d0298 &pointsTable = pointsNames058b7050();
        if (pointsTable.size() == 0) {
            pointsTable.add(Name("type", false), 2, 1, 2, 0);
            pointsTable.add(Name("valueIndex", false), 2, 1, 2, 2);
            pointsTable.add(Name("tangentIndices", false), 2, 2, 2, 4);
            pointsTable.add(Name("time", false), 8, 1, 4, 8);
        }
        field.setNamed(0x0, 0x3, &typeTable, Name("type", false), 0x24);
        fields.push(field);
        field.setNamed(0xe, 0x10201, &pointsTable, Name("points", false), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("fps", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x1, Name("maxTime", false), noTypeName(), 0x44);
        fields.push(field);
        fields.lock.unlock();
        D_58b6fc0 =
            FUN_00cbb0e0(D_5945a38, curveDataName(), D_5949950[0].index, 0x50, &fields, flags,
                         create ? create : FUN_00bf9760, destroy ? destroy : FUN_00bf9770, 0, 0);
    }
    D_16dc090 = saved;
}
