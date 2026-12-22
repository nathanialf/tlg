/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c7498.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00ceb090.cpp, leaf_00ceb0a0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00ceb090(void *, const Name &name);
void FUN_00ceb0a0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PhysicsExt */
extern Type00503fb0 *D_59465f8; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5945c50 (guard 0x5945c48), 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &physicsExtName() /* derived name */
{
    static Name D_5945c50("PhysicsExt", false);
    return D_5945c50;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the named values of "physicsType": guarded static tables (0x5946618, guard 0x5946610, vtable 0x16c7498; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7498 &physicsTypeNames05946618() /* derived name */
{
    static Object016c7498 D_5946618;
    return D_5946618;
}

/* derived names: the registration of the class "PhysicsExt" under "EntityExt" (0x60 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "phase" at +0x54 (kind 0x0); "active" at +0x58 (kind 0x0, third word 1); "physicsType" at +0x50
 * (kind 0x0, flags 0x3, on the table physicsTypeNames); then the registry's entry (0xcebc99) */
// NONMATCHING: module only: 675/721 in the wide mini with leaf_00d0c810.cpp and
// leaf_0134c7d0.cpp, 3442 bytes for the base's 3458: the three-set reload of the three-field
// registrations (the record's old name indices read again after the lock inc at the first two
// sets: leaf_00ced910.cpp) and the family's post-RA residual
void FUN_00ceb0b0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_59465f8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7498 &physicsTypeTable = physicsTypeNames05946618();
        if (physicsTypeTable.size() == 0) {
            physicsTypeTable.add(Name("RigidBody"), 0);
            physicsTypeTable.add(Name("OverlapSensor"), 1);
            physicsTypeTable.add(Name("CharacterProxy"), 2);
            physicsTypeTable.add(Name("CharacterBody"), 3);
            physicsTypeTable.add(Name("Constraint"), 4);
            physicsTypeTable.add(Name("World"), 6);
            physicsTypeTable.add(Name("LedgeData"), 7);
            physicsTypeTable.add(Name("RawData"), 8);
        }
        field.set(0x0, 0x0, Name("phase", false), noTypeName(), 0x54);
        fields.push(field);
        field.set(0x0, 0x0, Name("active", false), noTypeName(), 0x58, 1);
        fields.push(field);
        field.setNamed(0x0, 0x3, &physicsTypeTable, Name("physicsType", false), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_59465f8 =
            FUN_00cbb0e0(D_5945a38, physicsExtName(), entityExtName().index, 0x60, &fields, flags,
                         create ? create : FUN_00ceb090, destroy ? destroy : FUN_00ceb0a0, 0, 0);
    }
    D_16dc090 = saved;
}
