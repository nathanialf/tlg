/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_005a8340.cpp, leaf_005a8510.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_005a8340(void *, const Name &name);
void FUN_005a8510(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of RdNodeRigidBodyParameter */
extern Type00503fb0 *D_57fcd88; /* derived name */

/* derived names: tables defined elsewhere (func_00ce2e60.cpp) */
extern Object016c7020 D_59460d0;
extern Object016c7020 D_5946310;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57fcee8 (guard 0x57fcee0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &rdNodeRigidBodyParameterName() /* derived name */
{
    static Name D_57fcee8("RdNodeRigidBodyParameter", false);
    return D_57fcee8;
}

/* derived names: the named bits of "validPropertyFlags": guarded static slot tables (0x57fcdc0, guard 0x57fcdb8; vtable 0x16c7020, the
 * destructor 0x1331ee0 registered with __cxa_atexit) */
inline Object016c7020 &validPropertyFlagsNames057fcdc0() /* derived name */
{
    static Object016c7020 D_57fcdc0;
    return D_57fcdc0;
}

/* derived names: the registration of the class "RdNodeRigidBodyParameter" under "Object" (0xb0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "RdNodeBoneName" at +0x24 (kind 0xa); "ValidPropertyFlags" at +0x28 (kind 0x1, on the table
 * validPropertyFlagsNames); "TargetFilter" at +0x38 (kind 0x1, on the table D_59460d0);
 * "NonContactGroup" at +0x3c (kind 0x1, on the table D_5946310); "Mass" at +0x40 (kind 0x4);
 * "LinearDamping" at +0x44 (kind 0x4); "AngularDamping" at +0x48 (kind 0x4); "MaxLinearVelocity" at
 * +0x4c (kind 0x4); "MaxAngularVelocity" at +0x50 (kind 0x4); "InverseInertia" at +0x60 (kind 0x7);
 * "InverseInertiaRatio" at +0x70 (kind 0x7); "Restitution" at +0x80 (kind 0x4); "Friction" at +0x84
 * (kind 0x4); "GravityFactor" at +0x88 (kind 0x4); "ShapeTranslation" at +0x90 (kind 0x7);
 * "ShapeRotation" at +0xa0 (kind 0x7, flags 0x20); then the registry's entry (0x5aa5c2) */
// NONMATCHING: module only: 1840/1843 in the wide mini with leaf_00d0c810.cpp, 8770 bytes as the base: the
// family's post-RA residual (the record's names zero store after `mov r13d, 1`)
void FUN_005a8520()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_57fcd88) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &validPropertyFlagsTable = validPropertyFlagsNames057fcdc0();
        if (validPropertyFlagsTable.size() == 0) {
            validPropertyFlagsTable.set(Name("TargetFilter"), 1, 0, 0);
            validPropertyFlagsTable.set(Name("NonContactGroup"), 2, 0, 0);
            validPropertyFlagsTable.set(Name("Mass"), 3, 0, 0);
            validPropertyFlagsTable.set(Name("LinearDamping"), 4, 0, 0);
            validPropertyFlagsTable.set(Name("AngularDamping"), 5, 0, 0);
            validPropertyFlagsTable.set(Name("MaxLinearVelocity"), 6, 0, 0);
            validPropertyFlagsTable.set(Name("MaxAngularVelocity"), 7, 0, 0);
            validPropertyFlagsTable.set(Name("InverseInertia"), 8, 0, 0);
            validPropertyFlagsTable.set(Name("InverseInertiaRatio"), 9, 0, 0);
            validPropertyFlagsTable.set(Name("Restitution"), 10, 0, 0);
            validPropertyFlagsTable.set(Name("Friction"), 11, 0, 0);
            validPropertyFlagsTable.set(Name("GravityFactor"), 12, 0, 0);
            validPropertyFlagsTable.set(Name("ShapeTranslation"), 13, 0, 0);
            validPropertyFlagsTable.set(Name("ShapeRotation"), 14, 0, 0);
        }
        field.set(0xa, 0x0, Name("RdNodeBoneName", false), noTypeName(), 0x24);
        fields.push(field);
        field.setNamed(0x1, 0x0, &validPropertyFlagsTable, Name("ValidPropertyFlags", false), 0x28);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("TargetFilter", false), 0x38);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_5946310, Name("NonContactGroup", false), 0x3c);
        fields.push(field);
        field.set(0x4, 0x0, Name("Mass", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("LinearDamping", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x4, 0x0, Name("AngularDamping", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x4, 0x0, Name("MaxLinearVelocity", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x4, 0x0, Name("MaxAngularVelocity", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x7, 0x0, Name("InverseInertia", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x7, 0x0, Name("InverseInertiaRatio", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0x0, Name("Restitution", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x4, 0x0, Name("Friction", false), noTypeName(), 0x84);
        fields.push(field);
        field.set(0x4, 0x0, Name("GravityFactor", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0x7, 0x0, Name("ShapeTranslation", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x7, 0x20, Name("ShapeRotation", false), noTypeName(), 0xa0);
        fields.push(field);
        fields.lock.unlock();
        D_57fcd88 = FUN_00cbb0e0(D_5945a38, rdNodeRigidBodyParameterName(), D_5949950[0].index,
                                 0xb0, &fields, 0x100, FUN_005a8340, FUN_005a8510, 0, 0);
    }
    D_16dc090 = saved;
}
