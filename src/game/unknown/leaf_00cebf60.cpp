/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00cebf40.cpp, leaf_00cebf50.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00cebf40(void *, const Name &name);
void FUN_00cebf50(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of VolumeExt */
extern Type00503fb0 *D_5946600; /* derived name */

/* derived names: the named groups of a collision filter (func_00ce2e60.cpp) */
extern Object016c7020 D_59460d0;
extern Object016c7020 D_59461f0;
extern Object016c7020 D_5946310;

/* derived names: guarded name statics (0x5826a08 (guard 0x5826a00), 0x57c9dc8 (guard 0x57c9dc0),
 * 0x5945c10 (guard 0x5945c08), 0x5945c50 (guard 0x5945c48)), each registered with Name's
 * destructor 0x1331800 */
inline const Name &physicsShapeName() /* derived name */
{
    static Name D_5826a08("PhysicsShape", false);
    return D_5826a08;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &volumeExtName() /* derived name */
{
    static Name D_5945c10("VolumeExt", false);
    return D_5945c10;
}

inline const Name &physicsExtName() /* derived name */
{
    static Name D_5945c50("PhysicsExt", false);
    return D_5945c50;
}

/* derived names: the named bits of "volumeFlags" and "impulseFlags": guarded static slot tables
 * (0x5946680, guard 0x5946678; 0x59467a8, guard 0x59467a0; vtable 0x16c7020, the destructor
 * 0x1331ee0 registered with __cxa_atexit) */
inline Object016c7020 &volumeFlagsNames05946680() /* derived name */
{
    static Object016c7020 D_5946680;
    return D_5946680;
}

inline Object016c7020 &impulseFlagsNames059467a8() /* derived name */
{
    static Object016c7020 D_59467a8;
    return D_59467a8;
}

/* derived names: the registration of the class "VolumeExt" under "PhysicsExt" (0xb0 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under
 * the array's lock: "selfFilter" at +0x5c and "targetFilter" at +0x60 (kind 1, third word 4, the
 * filter's groups D_59460d0), "nonContactGroup" at +0x64 (the same, D_5946310); the two tables
 * filled when empty (six bits from 0xcec591, three from 0xcec93b); "shape" at +0x68 (kind 0xc,
 * third word 8, of "PhysicsShape"); "centerOfMass" at +0x80 and "invInertiaTensor" at +0x90 (kind
 * 7, flags 3); "volumeFlags" at +0xa0 (kind 1, third word 2), "impulseFlags" at +0xa4 (kind 1) on
 * the tables, "userFlags" at +0xa8 (kind 1, D_59461f0); then the registry's entry (0xced3c4) */
// NONMATCHING: module only: 1178/1181 in the wide mini with leaf_00d0c810.cpp, 5634 bytes as the base: the
// family's post-RA residual (the record's names zero store after `mov r13d, 1`)
void FUN_00cebf60(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5946600) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.setNamed(0x1, 0x0, &D_59460d0, Name("selfFilter", false), 0x5c, 4);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("targetFilter", false), 0x60, 4);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_5946310, Name("nonContactGroup", false), 0x64, 4);
        fields.push(field);
        Object016c7020 &volumeNames = volumeFlagsNames05946680();
        if (volumeNames.size() == 0) {
            volumeNames.set(Name("ReportContacts"), 0, 0, 0);
            volumeNames.set(Name("ReportImpulses"), 1, 0, 0);
            volumeNames.set(Name("CollideWithCloth"), 2, 0, 0);
            volumeNames.set(Name("DontTriggerEvents"), 3, 0, 0);
            volumeNames.set(Name("KeepActive"), 4, 0, 0);
            volumeNames.set(Name("UseFilterFromRawMesh"), 5, 0, 0);
        }
        Object016c7020 &impulseNames = impulseFlagsNames059467a8();
        if (impulseNames.size() == 0) {
            impulseNames.set(Name("CalculateManifold"), 0, 0, 0);
            impulseNames.set(Name("InvokeDelete"), 1, 0, 0);
            impulseNames.set(Name("InvokeUpdate"), 2, 0, 0);
        }
        field.set(0xc, 0x0, Name("shape", false), physicsShapeName(), 0x68, 8);
        fields.push(field);
        field.set(0x7, 0x3, Name("centerOfMass", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x7, 0x3, Name("invInertiaTensor", false), noTypeName(), 0x90);
        fields.push(field);
        field.setNamed(0x1, 0x0, &volumeNames, Name("volumeFlags", false), 0xa0, 2);
        fields.push(field);
        field.setNamed(0x1, 0x0, &impulseNames, Name("impulseFlags", false), 0xa4);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59461f0, Name("userFlags", false), 0xa8);
        fields.push(field);
        fields.lock.unlock();
        D_5946600 =
            FUN_00cbb0e0(D_5945a38, volumeExtName(), physicsExtName().index, 0xb0, &fields, flags,
                         create ? create : FUN_00cebf40, destroy ? destroy : FUN_00cebf50, 0, 0);
    }
    D_16dc090 = saved;
}
