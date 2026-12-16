/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00b828e0.cpp, leaf_00b82a60.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00b828e0(void *, const Name &name);
void FUN_00b82a60(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of ShockDamper */
extern Type00503fb0 *D_5835dc8; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5835f00 (guard 0x5835ef8), 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &shockDamperName() /* derived name */
{
    static Name D_5835f00("ShockDamper", false);
    return D_5835f00;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the named bits of "flag": guarded static slot tables (0x5835dd8, guard 0x5835dd0; vtable 0x16c7020, the
 * destructor 0x1331ee0 registered with __cxa_atexit) */
inline Object016c7020 &flagNames05835dd8() /* derived name */
{
    static Object016c7020 D_5835dd8;
    return D_5835dd8;
}

/* derived names: the registration of the class "ShockDamper" under "EntityExt" (0x60 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "flag" at +0x34 (kind 0x1, its table filled first when it is empty: "Disable" bit 0);
 * "minImpulse" at +0x38 (kind 0x4); "linearVelocity" at +0x3c (kind 0x4); "angularVelocity" at
 * +0x40 (kind 0x4); "maxImpulseReceived" at +0x44 (kind 0x4, flags 0x3); "numImpulseReceived" at
 * +0x48 (kind 0x0, flags 0x3); then the registry's entry (0xb83733) */
// NONMATCHING: module only: 762/765 in the wide mini with leaf_00d0c810.cpp, 3682 bytes as the base: the
// family's post-RA residual (the record's names zero store after `mov r13d, 1`)
void FUN_00b82a70(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5835dc8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &names = flagNames05835dd8();
        if (names.size() == 0)
            names.set(Name("Disable"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &names, Name("flag", false), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("minImpulse", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x4, 0x0, Name("linearVelocity", false), noTypeName(), 0x3c);
        fields.push(field);
        field.set(0x4, 0x0, Name("angularVelocity", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x3, Name("maxImpulseReceived", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x0, 0x3, Name("numImpulseReceived", false), noTypeName(), 0x48);
        fields.push(field);
        fields.lock.unlock();
        D_5835dc8 =
            FUN_00cbb0e0(D_5945a38, shockDamperName(), entityExtName().index, 0x60, &fields, flags,
                         create ? create : FUN_00b828e0, destroy ? destroy : FUN_00b82a60, 0, 0);
    }
    D_16dc090 = saved;
}
