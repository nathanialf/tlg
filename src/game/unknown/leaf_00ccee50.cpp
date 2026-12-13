/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their
 * translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00ccee30.cpp, leaf_00ccee40.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00ccee30(void *, const Name &name);
void FUN_00ccee40(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of ConstraintPivot */
extern Type00503fb0 *D_5945c88;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5945c78 (guard 0x5945c70),
 * 0x5945c30 (guard 0x5945c28)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &constraintPivotName() /* derived name */
{
    static Name D_5945c78("ConstraintPivot", false);
    return D_5945c78;
}

inline const Name &constraintDataName() /* derived name */
{
    static Name D_5945c30("ConstraintData", false);
    return D_5945c30;
}

/* derived names: the registration of the class "ConstraintPivot" under "ConstraintData" (0x80
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): its fields, each set on one record and appended to a locked local array
 * under the array's lock: "pivot0" at +0x60 (kind 0x7, flags 0); "pivot1" at +0x70 (kind 0x7,
 * flags 0x0); then the registry's entry (0xccf407) */
// NONMATCHING: module only: 391/410 in the wide mini, the family's post-RA residual only
// (round 1850F, leaf_007b1760.cpp)
void FUN_00ccee50(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5945c88) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x7, 0, Name("pivot0", false), noTypeName(), 0x60, 1);
        fields.push(field);
        field.set(0x7, 0, Name("pivot1", false), noTypeName(), 0x70, 1);
        fields.push(field);
        fields.lock.unlock();
        D_5945c88 = FUN_00cbb0e0(D_5945a38, constraintPivotName(), constraintDataName().index, 0x80,
                                 &fields, flags, create ? create : FUN_00ccee30,
                                 destroy ? destroy : FUN_00ccee40, 0, 0);
    }
    D_16dc090 = saved;
}
