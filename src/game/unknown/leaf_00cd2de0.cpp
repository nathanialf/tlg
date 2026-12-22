/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
// NONMATCHING: 452/488 in its wide mini (round 1874F), 2242 bytes for 2258: the three-set reload class (the base re-reads the record's name indices after the lock inc; stage 2's GVN drops them here: scratch reload.md)
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00cd2c70.cpp, leaf_00cd2dd0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00cd2c70(void *, const Name &name);
void FUN_00cd2dd0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of ConstraintMotorVelocity */
extern Type00503fb0 *D_5945d48; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5945dd8 (guard 0x5945dd0), 0x5945d98 (guard 0x5945d90)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &constraintMotorVelocityName() /* derived name */
{
    static Name D_5945dd8("ConstraintMotorVelocity", false);
    return D_5945dd8;
}

inline const Name &constraintMotorName() /* derived name */
{
    static Name D_5945d98("ConstraintMotor", false);
    return D_5945d98;
}

/* derived names: the registration of the class "ConstraintMotorVelocity" under "ConstraintMotor" (0x60 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "tau" at +0x50 (kind 0x4, third word 1); "velocityTarget" at +0x54 (kind 0x4, third word 1);
 * "useVelocityTargetFromConstraintTargets" at +0x58 (kind 0x4, third word 1); then the registry's
 * entry (0xcd3519) */
void FUN_00cd2de0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5945d48) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("tau", false), noTypeName(), 0x50, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("velocityTarget", false), noTypeName(), 0x54, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("useVelocityTargetFromConstraintTargets", false), noTypeName(),
                  0x58, 1);
        fields.push(field);
        fields.lock.unlock();
        D_5945d48 = FUN_00cbb0e0(
            D_5945a38, constraintMotorVelocityName(), constraintMotorName().index, 0x60, &fields,
            flags, create ? create : FUN_00cd2c70, destroy ? destroy : FUN_00cd2dd0, 0, 0);
    }
    D_16dc090 = saved;
}
