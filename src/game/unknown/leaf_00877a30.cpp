/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their
 * translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_008778c0.cpp, leaf_00877a20.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_008778c0(void *, const Name &name);
void FUN_00877a20(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of Point */
extern Type00503fb0 *D_581e3e0;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x581e3f8 (guard 0x581e3f0)),
 * each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &pointName() /* derived name */
{
    static Name D_581e3f8("Point", false);
    return D_581e3f8;
}

/* derived names: the registration of the class "Point" under "Object", the first of the names at
 * 0x5949950 (0x38 bytes), once, on the heap of the table's third owner (the thread's heap switched
 * and put back in line, as FUN_00d457d0): its fields, each set on one record and appended to a
 * locked local array under the array's lock: "type" at +0x24 (kind 0x1, flags 0); "valueIndex" at
 * +0x28 (kind 0x1, flags 0); "m_startTangentIndex" at +0x2c (kind 0x1, flags 0);
 * "m_endTangentIndex" at +0x30 (kind 0x1, flags 0); "time" at +0x34 (kind 0x4, flags 0); then the
 * registry's entry (0x87841b) */
// NONMATCHING: module only: 619/622 in the wide mini, the family's post-RA residual only
// (round 1850F, leaf_007b1760.cpp)
void FUN_00877a30(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_581e3e0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x1, 0, Name("type", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x1, 0, Name("valueIndex", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0x1, 0, Name("m_startTangentIndex", false), noTypeName(), 0x2c);
        fields.push(field);
        field.set(0x1, 0, Name("m_endTangentIndex", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x4, 0, Name("time", false), noTypeName(), 0x34);
        fields.push(field);
        fields.lock.unlock();
        D_581e3e0 =
            FUN_00cbb0e0(D_5945a38, pointName(), D_5949950[0].index, 0x38, &fields, flags,
                         create ? create : FUN_008778c0, destroy ? destroy : FUN_00877a20, 0, 0);
    }
    D_16dc090 = saved;
}
