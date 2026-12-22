/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00cd3940.cpp, leaf_00cd3b30.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00cd3940(void *, const Name &name);
void FUN_00cd3b30(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of ConstraintRagdoll */
extern Type00503fb0 *D_5945de0; /* derived name */

/* derived names: guarded name statics (0x5945d98 (guard 0x5945d90), 0x57c9dc8 (guard 0x57c9dc0), 0x58188c0 (guard 0x58188b8), 0x5945c78 (guard 0x5945c70)), each registered with Name's destructor 0x1331800 */
inline const Name &constraintMotorName() /* derived name */
{
    static Name D_5945d98("ConstraintMotor", false);
    return D_5945d98;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &constraintRagdollName() /* derived name */
{
    static Name D_58188c0("ConstraintRagdoll", false);
    return D_58188c0;
}

inline const Name &constraintPivotName() /* derived name */
{
    static Name D_5945c78("ConstraintPivot", false);
    return D_5945c78;
}

/* derived names: the registration of the class "ConstraintRagdoll" under "ConstraintPivot" (0x110 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "planeMotor" at +0x80 (kind 0xc, third word 1); "twistMotor" at +0x88 (kind 0xc, third word 1);
 * "coneMotor" at +0x90 (kind 0xc, third word 1); "motorAngle" at +0xa0 (kind 0x7, flags 0x20, third
 * word 1); "planeAxis0" at +0xb0 (kind 0x7, third word 1); "planeAxis1" at +0xc0 (kind 0x7, third
 * word 1); "planeAngleLimits" at +0xf0 (kind 0x5, third word 1); "twistAxis0" at +0xd0 (kind 0x7,
 * third word 1); "twistAxis1" at +0xe0 (kind 0x7, third word 1); "twistAngleLimits" at +0xf8 (kind
 * 0x5, third word 1); "coneHalfAngle" at +0x100 (kind 0x4, third word 1); "maxFrictionTorque" at
 * +0x104 (kind 0x4, third word 1); "angularLimitsTauFactor" at +0x108 (kind 0x4, third word 1);
 * then the registry's entry (0xcd51d5) */
void FUN_00cd3b40(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5945de0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x0, Name("planeMotor", false), constraintMotorName(), 0x80, 1);
        fields.push(field);
        field.set(0xc, 0x0, Name("twistMotor", false), constraintMotorName(), 0x88, 1);
        fields.push(field);
        field.set(0xc, 0x0, Name("coneMotor", false), constraintMotorName(), 0x90, 1);
        fields.push(field);
        field.set(0x7, 0x20, Name("motorAngle", false), noTypeName(), 0xa0, 1);
        fields.push(field);
        field.set(0x7, 0x0, Name("planeAxis0", false), noTypeName(), 0xb0, 1);
        fields.push(field);
        field.set(0x7, 0x0, Name("planeAxis1", false), noTypeName(), 0xc0, 1);
        fields.push(field);
        field.set(0x5, 0x0, Name("planeAngleLimits", false), noTypeName(), 0xf0, 1);
        fields.push(field);
        field.set(0x7, 0x0, Name("twistAxis0", false), noTypeName(), 0xd0, 1);
        fields.push(field);
        field.set(0x7, 0x0, Name("twistAxis1", false), noTypeName(), 0xe0, 1);
        fields.push(field);
        field.set(0x5, 0x0, Name("twistAngleLimits", false), noTypeName(), 0xf8, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("coneHalfAngle", false), noTypeName(), 0x100, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("maxFrictionTorque", false), noTypeName(), 0x104, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("angularLimitsTauFactor", false), noTypeName(), 0x108, 1);
        fields.push(field);
        fields.lock.unlock();
        D_5945de0 = FUN_00cbb0e0(D_5945a38, constraintRagdollName(), constraintPivotName().index,
                                 0x110, &fields, flags, create ? create : FUN_00cd3940,
                                 destroy ? destroy : FUN_00cd3b30, 0, 0);
    }
    D_16dc090 = saved;
}
