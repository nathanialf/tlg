/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016b9a90.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (FUN_00cf2bb0 not written yet;
 * leaf_00cf2e90.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00cf2bb0(void *, const Name &name);
void FUN_00cf2e90(Object00cb65f0 *object);

Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of RigidBodyExt */
extern Type00503fb0 *D_5946a58;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x59465d0 (guard 0x59465c8), 0x57cd9e0 (guard 0x57cd9d8), 0x5945c10 (guard 0x5945c08)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &physicsMaterialName() /* derived name */
{
    static Name D_59465d0("PhysicsMaterial", false);
    return D_59465d0;
}

inline const Name &rigidBodyExtName() /* derived name */
{
    static Name D_57cd9e0("RigidBodyExt", false);
    return D_57cd9e0;
}

inline const Name &volumeExtName() /* derived name */
{
    static Name D_5945c10("VolumeExt", false);
    return D_5945c10;
}

/* derived names: the named values of "isSleeping", "simulation": guarded static tables (0x5946ab8, guard 0x5946ab0, vtable 0x16c72e0; 0x5946ae8, guard 0x5946ae0, vtable 0x16c72e0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c72e0 &isSleepingNames05946ab8() /* derived name */
{
    static Object016c72e0 D_5946ab8;
    return D_5946ab8;
}

inline Object016c72e0 &simulationNames05946ae8() /* derived name */
{
    static Object016c72e0 D_5946ae8;
    return D_5946ae8;
}

// NONMATCHING: EQUAL (2004 instructions, 9730 bytes) in round 2080C's mini once the creator
// FUN_00cf2bb0 is defined in the module (it needs RigidBodyExt's constructor declared in
// tlg_game_rigidbodyext.h: 421 rowed includers to hash). Drafts in scratch c2080/r2080/new (*.m6):
// with the table D_5946a60 defined here (Object016b9a90's constructor appending the four motion
// types, with the inline keyword in its header) and this unit's 19 header statics rowed, VECTOR_W
// stays a load and the creator is 141/143 (724 = 724 B): restitution, friction and dynfric_coeff are
// set in the constructor's body (stored after errorResetCount, 0xcf2e47); left: the base splits the
// constant run at +0xd8 (dword) / +0xdc (16 bytes) / +0xec where the build gives +0xd8 (16) / +0xe8 /
// +0xec: SLP's 16-store chunk (the link's block holds two stores more than the base's before +0xd8).
// The initializer FUN_00cf5710 is 184/200 (1002 for 1003 B): all equal but the table's __cxa_atexit,
// which the build tail-calls after the canary (the constructor is not inlined at the unit stage, so
// no temporary escapes before the registration and TailCallElim marks it tail).
/* derived names: the registration of the class "RigidBodyExt" under "VolumeExt" (0x160 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "motionType" at +0xac (kind 0x0, flags 0x0, on the table motionTypeNames); "useBodyQuality" at +0xb4 (kind 0x0, flags 0x0); "mass" at +0xb8 (kind 0x4, flags 0x0); "gravityFactor" at +0xbc (kind 0x4, flags 0x0); "linearDamping" at +0xc0 (kind 0x4, flags 0x0); "angularDamping" at +0xc4 (kind 0x4, flags 0x0); "maxLinearVelocity" at +0xc8 (kind 0x4, flags 0x0); "maxAngularVelocity" at +0xcc (kind 0x4, flags 0x0); "inverseInertia" at +0xd0 (kind 0x7, flags 0x0); "inverseInertiaRatio" at +0xe0 (kind 0x7, flags 0x0); "restitution" at +0xf0 (kind 0x4, flags 0x0); "friction" at +0xf4 (kind 0x4, flags 0x0); "dynfric_coeff" at +0xf8 (kind 0x4, flags 0x0); "material" at +0x100 (kind 0xc, flags 0x7); "originalPosition" at +0x110 (kind 0x7, flags 0x2); "originalRotation" at +0x120 (kind 0x7, flags 0x22); "velocity" at +0x130 (kind 0x7, flags 0x2); "angularVelocity" at +0x140 (kind 0x7, flags 0x2); "isSleeping" at +0x150 (kind 0x0, flags 0x3, on the table isSleepingNames); "simulation" at +0xb0 (kind 0x0, flags 0x3, on the table simulationNames); "errorResetCount" at +0x154 (kind 0x1, flags 0x3); then the registry's entry (0xcf52ff) */
void FUN_00cf2ea0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5946a58) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.setNamed(0x0, 0x0, &D_5946a60, Name("motionType", false), 0xac, 16);
        fields.push(field);
        field.set(0x0, 0x0, Name("useBodyQuality", false), noTypeName(), 0xb4, 2);
        fields.push(field);
        field.set(0x4, 0x0, Name("mass", false), noTypeName(), 0xb8, 2);
        fields.push(field);
        field.set(0x4, 0x0, Name("gravityFactor", false), noTypeName(), 0xbc, 2);
        fields.push(field);
        field.set(0x4, 0x0, Name("linearDamping", false), noTypeName(), 0xc0, 2);
        fields.push(field);
        field.set(0x4, 0x0, Name("angularDamping", false), noTypeName(), 0xc4, 2);
        fields.push(field);
        field.set(0x4, 0x0, Name("maxLinearVelocity", false), noTypeName(), 0xc8, 2);
        fields.push(field);
        field.set(0x4, 0x0, Name("maxAngularVelocity", false), noTypeName(), 0xcc, 2);
        fields.push(field);
        field.set(0x7, 0x0, Name("inverseInertia", false), noTypeName(), 0xd0, 2);
        fields.push(field);
        field.set(0x7, 0x0, Name("inverseInertiaRatio", false), noTypeName(), 0xe0, 2);
        fields.push(field);
        field.set(0x4, 0x0, Name("restitution", false), noTypeName(), 0xf0, 32);
        fields.push(field);
        field.set(0x4, 0x0, Name("friction", false), noTypeName(), 0xf4, 32);
        fields.push(field);
        field.set(0x4, 0x0, Name("dynfric_coeff", false), noTypeName(), 0xf8, 32);
        fields.push(field);
        field.set(0xc, 0x7, Name("material", false), physicsMaterialName(), 0x100, 2);
        fields.push(field);
        field.set(0x7, 0x2, Name("originalPosition", false), noTypeName(), 0x110);
        fields.push(field);
        field.set(0x7, 0x22, Name("originalRotation", false), noTypeName(), 0x120);
        fields.push(field);
        field.set(0x7, 0x2, Name("velocity", false), noTypeName(), 0x130);
        fields.push(field);
        field.set(0x7, 0x2, Name("angularVelocity", false), noTypeName(), 0x140);
        fields.push(field);
        Object016c72e0 &isSleepingTable = isSleepingNames05946ab8();
        if (isSleepingTable.size() == 0) {
            isSleepingTable.add(Name("Active"), 0);
            isSleepingTable.add(Name("Sleeping"), 1);
        }
        field.setNamed(0x0, 0x3, &isSleepingTable, Name("isSleeping", false), 0x150);
        fields.push(field);
        Object016c72e0 &simulationTable = simulationNames05946ae8();
        if (simulationTable.size() == 0) {
            simulationTable.add(Name("Off"), 0);
            simulationTable.add(Name("On"), 1);
        }
        field.setNamed(0x0, 0x3, &simulationTable, Name("simulation", false), 0xb0);
        fields.push(field);
        field.set(0x1, 0x3, Name("errorResetCount", false), noTypeName(), 0x154);
        fields.push(field);
        fields.lock.unlock();
        D_5946a58 = FUN_00cbb0e0(D_5945a38, rigidBodyExtName(), volumeExtName().index, 0x160,
                                 &fields, flags, create ? create : FUN_00cf2bb0,
                                 destroy ? destroy : FUN_00cf2e90, 0, 0);
    }
    D_16dc090 = saved;
}
