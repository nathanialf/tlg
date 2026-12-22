/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00cd0730.cpp, leaf_00cd0740.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00cd0730(void *, const Name &name);
void FUN_00cd0740(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of ConstraintMotor */
extern Type00503fb0 *D_5945d28; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5945d98 (guard 0x5945d90)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &constraintMotorName() /* derived name */
{
    static Name D_5945d98("ConstraintMotor", false);
    return D_5945d98;
}

/* derived names: the named values of "type": guarded static tables (0x5945d58, guard 0x5945d50, vtable 0x16c73a8; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c73a8 &typeNames05945d58() /* derived name */
{
    static Object016c73a8 D_5945d58;
    return D_5945d58;
}

/* derived names: the registration of the class "ConstraintMotor" under "Object" (0x50 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "type" at +0x40 (kind 0x0, flags 0x3, on the table typeNames); "minForce" at +0x38 (kind 0x4,
 * third word 1); "maxForce" at +0x3c (kind 0x4, third word 1); then the registry's entry (0xcd1078)
 * */
// NONMATCHING: module only: 251/584 in the wide mini with leaf_00d0c810.cpp and leaf_0134ae30.cpp,
// 2722 bytes for the base's 2754: the three-set reload of the three-field registrations (the
// record's old name indices read again after the lock inc at the first two sets:
// leaf_00ced910.cpp) and the family's post-RA residual
void FUN_00cd0750(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5945d28) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c73a8 &typeTable = typeNames05945d58();
        if (typeTable.size() == 0) {
            typeTable.add(Name("Callback"), 0);
            typeTable.add(Name("Position"), 1);
            typeTable.add(Name("SpringDamper"), 2);
            typeTable.add(Name("Velocity"), 3);
        }
        field.setNamed(0x0, 0x3, &typeTable, Name("type", false), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("minForce", false), noTypeName(), 0x38, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("maxForce", false), noTypeName(), 0x3c, 1);
        fields.push(field);
        fields.lock.unlock();
        D_5945d28 =
            FUN_00cbb0e0(D_5945a38, constraintMotorName(), D_5949950[0].index, 0x50, &fields, flags,
                         create ? create : FUN_00cd0730, destroy ? destroy : FUN_00cd0740, 0, 0);
    }
    D_16dc090 = saved;
}
