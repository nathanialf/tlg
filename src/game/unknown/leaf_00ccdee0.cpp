/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c7498.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00ccdec0.cpp, leaf_00ccded0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00ccdec0(void *, const Name &name);
void FUN_00ccded0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of ConstraintData */
extern Type00503fb0 *D_5945c80; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5945c30 (guard 0x5945c28)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &constraintDataName() /* derived name */
{
    static Name D_5945c30("ConstraintData", false);
    return D_5945c30;
}

/* derived names: the named values of "type": guarded static tables (0x5945ca0, guard 0x5945c98, vtable 0x16c7498; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7498 &typeNames05945ca0() /* derived name */
{
    static Object016c7498 D_5945ca0;
    return D_5945ca0;
}

/* derived names: the registration of the class "ConstraintData" under "Object" (0x58 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "type" at +0x38 (kind 0x0, flags 0x3, on the table typeNames); "maxLinearImpulse" at +0x48 (kind
 * 0x4, third word 2); "maxAngularImpulse" at +0x4c (kind 0x4, third word 2);
 * "inertiaStabilizationFactor" at +0x50 (kind 0x4, third word 2); then the registry's entry
 * (0xccec84) */
// NONMATCHING: module only: 804/807 in the wide mini with leaf_00d0c810.cpp and
// leaf_0134c7d0.cpp, 3906 bytes as the base: the family's post-RA residual (the record's names
// zero store after `mov r13d, 1`)
void FUN_00ccdee0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5945c80) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7498 &typeTable = typeNames05945ca0();
        if (typeTable.size() == 0) {
            typeTable.add(Name("Fixed"), 0);
            typeTable.add(Name("BallSocket"), 1);
            typeTable.add(Name("StiffSpring"), 2);
            typeTable.add(Name("Hinge"), 3);
            typeTable.add(Name("LimitedHinge"), 4);
            typeTable.add(Name("Prismatic"), 5);
            typeTable.add(Name("Ragdoll"), 6);
            typeTable.add(Name("Malleable"), 7);
            typeTable.add(Name("Breakable"), 8);
        }
        field.setNamed(0x0, 0x3, &typeTable, Name("type", false), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("maxLinearImpulse", false), noTypeName(), 0x48, 2);
        fields.push(field);
        field.set(0x4, 0x0, Name("maxAngularImpulse", false), noTypeName(), 0x4c, 2);
        fields.push(field);
        field.set(0x4, 0x0, Name("inertiaStabilizationFactor", false), noTypeName(), 0x50, 2);
        fields.push(field);
        fields.lock.unlock();
        D_5945c80 =
            FUN_00cbb0e0(D_5945a38, constraintDataName(), D_5949950[0].index, 0x58, &fields, flags,
                         create ? create : FUN_00ccdec0, destroy ? destroy : FUN_00ccded0, 0, 0);
    }
    D_16dc090 = saved;
}
