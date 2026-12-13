/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00cea730.cpp, leaf_00cea8b0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00cea730(void *, const Name &name);
void FUN_00cea8b0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PhysicsAttributeLib */
extern Type00503fb0 *D_5946578;

/* derived names: guarded name statics (0x59465e0 (guard 0x59465d8), 0x59465f0 (guard 0x59465e8)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &physicsAttributeName() /* derived name */
{
    static Name D_59465e0("PhysicsAttribute", false);
    return D_59465e0;
}

inline const Name &physicsAttributeLibName() /* derived name */
{
    static Name D_59465f0("PhysicsAttributeLib", false);
    return D_59465f0;
}

/* derived names: the registration of the class "PhysicsAttributeLib" under "Object", the first of the names at 0x5949950 (0x40 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "attributes" at +0x28 (kind 0xc, flags 0x10001); then the registry's entry (0xceacbf) */
// NONMATCHING: module only: the family's post-RA residual (round 1850F, leaf_007b1760.cpp)
void FUN_00cea8c0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5946578) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10001, Name("attributes", false), physicsAttributeName(), 0x28);
        fields.push(field);
        fields.lock.unlock();
        D_5946578 = FUN_00cbb0e0(D_5945a38, physicsAttributeLibName(), D_5949950[0].index, 0x40,
                                 &fields, flags, create ? create : FUN_00cea730,
                                 destroy ? destroy : FUN_00cea8b0, 0, 2);
    }
    D_16dc090 = saved;
}
