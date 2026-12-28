/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00cfa710.cpp, leaf_00cfa900.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00cfa710(void *, const Name &name);
void FUN_00cfa900(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, RecordList002033c0 *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PhysicsShapeCylinder */
extern Type00503fb0 *D_5946d10; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5946d20 (guard 0x5946d18), 0x5826a08 (guard 0x5826a00)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &physicsShapeCylinderName() /* derived name */
{
    static Name D_5946d20("PhysicsShapeCylinder", false);
    return D_5946d20;
}

inline const Name &physicsShapeName() /* derived name */
{
    static Name D_5826a08("PhysicsShape", false);
    return D_5826a08;
}

/* derived names: the registration of the class "PhysicsShapeCylinder" under "PhysicsShape" (0xe0 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "halfHeight" at +0xc8, "radius" at +0xcc, "tesselation" at +0xd0; then the registry's entry (0xcfb049) */
// NONMATCHING: 2258 bytes for 2258 (round 2936F, a mini): the creator is kept on the stack and the deleter's
// store ordered the other way at the entry, as in the rows FUN_00cd2de0 and FUN_00ced910 in the same mini;
// not compared in the whole module
void FUN_00cfa910(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5946d10) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("halfHeight", false), noTypeName(), 0xc8, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("radius", false), noTypeName(), 0xcc, 1);
        fields.push(field);
        field.set(0x1, 0x0, Name("tesselation", false), noTypeName(), 0xd0, 1);
        fields.push(field);
        fields.lock.unlock();
        D_5946d10 = FUN_00cbb0e0(D_5945a38, physicsShapeCylinderName(), physicsShapeName().index,
                                 0xe0, &fields, flags, create ? create : FUN_00cfa710,
                                 destroy ? destroy : FUN_00cfa900, 0, 0);
    }
    D_16dc090 = saved;
}
