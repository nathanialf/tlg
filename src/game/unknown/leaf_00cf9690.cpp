/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00cf9470.cpp, leaf_00cf9680.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00cf9470(void *, const Name &name);
void FUN_00cf9680(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PhysicsShapeCompound */
extern Type00503fb0 *D_5946ce0; /* derived name */

/* derived names: guarded name statics (0x5826a08 (guard 0x5826a00), 0x5946cf0 (guard 0x5946ce8)), each registered with Name's destructor 0x1331800 */
inline const Name &physicsShapeName() /* derived name */
{
    static Name D_5826a08("PhysicsShape", false);
    return D_5826a08;
}

inline const Name &physicsShapeCompoundName() /* derived name */
{
    static Name D_5946cf0("PhysicsShapeCompound", false);
    return D_5946cf0;
}

/* derived names: the registration of the class "PhysicsShapeCompound" under "PhysicsShape" (0xf0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "shapes" at +0xc8 (kind 0xc, flags 0x10000, third word 1); "tensorShape" at +0xe0 (kind 0xc,
 * third word 1); then the registry's entry (0xcf9c7f) */
void FUN_00cf9690(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5946ce0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10000, Name("shapes", false), physicsShapeName(), 0xc8, 1);
        fields.push(field);
        field.set(0xc, 0x0, Name("tensorShape", false), physicsShapeName(), 0xe0, 1);
        fields.push(field);
        fields.lock.unlock();
        D_5946ce0 = FUN_00cbb0e0(D_5945a38, physicsShapeCompoundName(), physicsShapeName().index,
                                 0xf0, &fields, flags, create ? create : FUN_00cf9470,
                                 destroy ? destroy : FUN_00cf9680, 0, 0);
    }
    D_16dc090 = saved;
}
