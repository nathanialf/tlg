/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their
 * translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00e90cb0.cpp, leaf_00e90e80.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00e90cb0(void *, const Name &name);
void FUN_00e90e80(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of ConstraintLimitedHinge */
extern Type00503fb0 *D_5a8d780;

/* derived names: guarded name statics (0x5945d98 (guard 0x5945d90), 0x57c9dc8 (guard 0x57c9dc0),
 * 0x5a8d790 (guard 0x5a8d788), 0x5945c78 (guard 0x5945c70)), each registered with Name's
 * destructor 0x1331800 */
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

inline const Name &constraintLimitedHingeName() /* derived name */
{
    static Name D_5a8d790("ConstraintLimitedHinge", false);
    return D_5a8d790;
}

inline const Name &constraintPivotName() /* derived name */
{
    static Name D_5945c78("ConstraintPivot", false);
    return D_5945c78;
}

/* derived names: the registration of the class "ConstraintLimitedHinge" under "ConstraintPivot"
 * (0xe0 bytes), once, on the heap of the table's third owner (the thread's heap switched and put
 * back in line, as FUN_00d457d0): its fields, each set on one record and appended to a locked
 * local array under the array's lock: "motor" at +0x80 (kind 0xc, flags 0); "motorAngle" at +0x88
 * (kind 0x4, flags 0); "axis0" at +0x90 (kind 0x7, flags 0); "axis1" at +0xa0 (kind 0x7, flags 0);
 * "perpAxis0" at +0xb0 (kind 0x7, flags 0); "perpAxis1" at +0xc0 (kind 0x7, flags 0);
 * "angleLimits" at +0xd0 (kind 0x5, flags 0); "maxFrictionTorque" at +0xd8 (kind 0x4, flags 0);
 * then the registry's entry (0xe91d77) */
// NONMATCHING: module only: 883/886 in the wide mini, the family's post-RA residual only
// (round 1850F, leaf_007b1760.cpp)
void FUN_00e90e90(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5a8d780) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0, Name("motor", false), constraintMotorName(), 0x80, 1);
        fields.push(field);
        field.set(0x4, 0, Name("motorAngle", false), noTypeName(), 0x88, 1);
        fields.push(field);
        field.set(0x7, 0, Name("axis0", false), noTypeName(), 0x90, 1);
        fields.push(field);
        field.set(0x7, 0, Name("axis1", false), noTypeName(), 0xa0, 1);
        fields.push(field);
        field.set(0x7, 0, Name("perpAxis0", false), noTypeName(), 0xb0, 1);
        fields.push(field);
        field.set(0x7, 0, Name("perpAxis1", false), noTypeName(), 0xc0, 1);
        fields.push(field);
        field.set(0x5, 0, Name("angleLimits", false), noTypeName(), 0xd0, 1);
        fields.push(field);
        field.set(0x4, 0, Name("maxFrictionTorque", false), noTypeName(), 0xd8, 1);
        fields.push(field);
        fields.lock.unlock();
        D_5a8d780 = FUN_00cbb0e0(
            D_5945a38, constraintLimitedHingeName(), constraintPivotName().index, 0xe0, &fields,
            flags, create ? create : FUN_00e90cb0, destroy ? destroy : FUN_00e90e80, 0, 0);
    }
    D_16dc090 = saved;
}
