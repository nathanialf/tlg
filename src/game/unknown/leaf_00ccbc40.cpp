/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00ccbae0.cpp, leaf_00ccbc30.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00ccbae0(void *, const Name &name);
void FUN_00ccbc30(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of Constraint */
extern Type00503fb0 *D_5945c18;

/* derived names: guarded name statics (0x5945c30 (guard 0x5945c28), 0x57cd9e0 (guard 0x57cd9d8), 0x5945c40 (guard 0x5945c38), 0x57c9dc8 (guard 0x57c9dc0), 0x58188d0 (guard 0x58188c8), 0x5945c50 (guard 0x5945c48)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &constraintDataName() /* derived name */
{
    static Name D_5945c30("ConstraintData", false);
    return D_5945c30;
}

inline const Name &rigidBodyExtName() /* derived name */
{
    static Name D_57cd9e0("RigidBodyExt", false);
    return D_57cd9e0;
}

inline const Name &constraintTargetExtName() /* derived name */
{
    static Name D_5945c40("ConstraintTargetExt", false);
    return D_5945c40;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &constraintName() /* derived name */
{
    static Name D_58188d0("Constraint", false);
    return D_58188d0;
}

inline const Name &physicsExtName() /* derived name */
{
    static Name D_5945c50("PhysicsExt", false);
    return D_5945c50;
}

/* derived names: the registration of the class "Constraint" under "PhysicsExt" (0x90 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "data" at +0x60 (kind 0xc, flags 0x0); "body0" at +0x68 (kind 0xc, flags 0x4); "body1" at +0x70 (kind 0xc, flags 0x4); "target0" at +0x78 (kind 0xc, flags 0x3); "target1" at +0x80 (kind 0xc, flags 0x3); "broken" at +0x88 (kind 0x0, flags 0x3); "userData" at +0x8c (kind 0x1, flags 0x0); then the registry's entry (0xccca19) */
void FUN_00ccbc40(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5945c18) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x0, Name("data", false), constraintDataName(), 0x60);
        fields.push(field);
        field.set(0xc, 0x4, Name("body0", false), rigidBodyExtName(), 0x68, 8);
        fields.push(field);
        field.set(0xc, 0x4, Name("body1", false), rigidBodyExtName(), 0x70, 8);
        fields.push(field);
        field.set(0xc, 0x3, Name("target0", false), constraintTargetExtName(), 0x78);
        fields.push(field);
        field.set(0xc, 0x3, Name("target1", false), constraintTargetExtName(), 0x80);
        fields.push(field);
        field.set(0x0, 0x3, Name("broken", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0x1, 0x0, Name("userData", false), noTypeName(), 0x8c);
        fields.push(field);
        fields.lock.unlock();
        D_5945c18 =
            FUN_00cbb0e0(D_5945a38, constraintName(), physicsExtName().index, 0x90, &fields, flags,
                         create ? create : FUN_00ccbae0, destroy ? destroy : FUN_00ccbc30, 0, 0);
    }
    D_16dc090 = saved;
}
