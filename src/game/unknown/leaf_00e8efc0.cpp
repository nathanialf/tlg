/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00e8ed90.cpp, leaf_00e8efb0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00e8ed90(void *, const Name &name);
void FUN_00e8efb0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of CharacterBodyExt */
extern Type00503fb0 *D_5a8d750;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5a8d760 (guard 0x5a8d758), 0x5945c10 (guard 0x5945c08)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &characterBodyExtName() /* derived name */
{
    static Name D_5a8d760("CharacterBodyExt", false);
    return D_5a8d760;
}

inline const Name &volumeExtName() /* derived name */
{
    static Name D_5945c10("VolumeExt", false);
    return D_5945c10;
}

/* derived names: the registration of the class "CharacterBodyExt" under "VolumeExt" (0xf0 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "velocity" at +0xb0 (kind 0x7, flags 0x0); "angularVelocity" at +0xc0 (kind 0x7, flags 0x0); "mass" at +0xd0 (kind 0x4, flags 0x0); "dynamicFriction" at +0xd4 (kind 0x4, flags 0x0); "staticFriction" at +0xd8 (kind 0x4, flags 0x0); "restitution" at +0xdc (kind 0x4, flags 0x0); "maxSlope" at +0xe0 (kind 0x4, flags 0x0); "maxForce" at +0xe4 (kind 0x4, flags 0x0); "maxSpeed" at +0xe8 (kind 0x4, flags 0x0); "supportDistance" at +0xec (kind 0x4, flags 0x0); then the registry's entry (0xe90187) */
void FUN_00e8efc0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8d750) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x7, 0x0, Name("velocity", false), noTypeName(), 0xb0);
        fields.push(field);
        field.set(0x7, 0x0, Name("angularVelocity", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0x4, 0x0, Name("mass", false), noTypeName(), 0xd0, 2);
        fields.push(field);
        field.set(0x4, 0x0, Name("dynamicFriction", false), noTypeName(), 0xd4, 2);
        fields.push(field);
        field.set(0x4, 0x0, Name("staticFriction", false), noTypeName(), 0xd8, 2);
        fields.push(field);
        field.set(0x4, 0x0, Name("restitution", false), noTypeName(), 0xdc, 2);
        fields.push(field);
        field.set(0x4, 0x0, Name("maxSlope", false), noTypeName(), 0xe0, 2);
        fields.push(field);
        field.set(0x4, 0x0, Name("maxForce", false), noTypeName(), 0xe4, 2);
        fields.push(field);
        field.set(0x4, 0x0, Name("maxSpeed", false), noTypeName(), 0xe8, 2);
        fields.push(field);
        field.set(0x4, 0x0, Name("supportDistance", false), noTypeName(), 0xec, 2);
        fields.push(field);
        fields.lock.unlock();
        D_5a8d750 = FUN_00cbb0e0(D_5945a38, characterBodyExtName(), volumeExtName().index, 0xf0,
                                 &fields, flags, create ? create : FUN_00e8ed90,
                                 destroy ? destroy : FUN_00e8efb0, 0, 0);
    }
    D_16dc090 = saved;
}
