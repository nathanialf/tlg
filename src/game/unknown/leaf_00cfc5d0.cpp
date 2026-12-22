/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00cfc3e0.cpp, leaf_00cfc5c0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00cfc3e0(void *, const Name &name);
void FUN_00cfc5c0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PhysicsShapeRawMesh */
extern Type00503fb0 *D_5946d38; /* derived name */

/* derived names: the object the registration hands the registry as its ninth argument (lea at
 * 0xcfccdd): D_17ac828, its vptr 0x16b9c38 (read at 0x17ac828), an 8-byte object: the next word,
 * 0x17ac830, is another such object's (lea at 0xd232a1); no other reference in the text; its class
 * is not modelled here, so it is declared and its address passed */
class Object016b9c28;
extern Object016b9c28 D_17ac828;

/* derived names: guarded name statics (0x5946c40 (guard 0x5946c38), 0x57c9dc8 (guard 0x57c9dc0), 0x5946d68 (guard 0x5946d60), 0x5826a08 (guard 0x5826a00)), each registered with Name's destructor 0x1331800 */
inline const Name &physicsMeshBufferName() /* derived name */
{
    static Name D_5946c40("PhysicsMeshBuffer", false);
    return D_5946c40;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &physicsShapeRawMeshName() /* derived name */
{
    static Name D_5946d68("PhysicsShapeRawMesh", false);
    return D_5946d68;
}

inline const Name &physicsShapeName() /* derived name */
{
    static Name D_5826a08("PhysicsShape", false);
    return D_5826a08;
}

/* derived names: the registration of the class "PhysicsShapeRawMesh" under "PhysicsShape" (0xe0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "pbuf" at +0xc8 (kind 0xc, flags 0x1); "meshIndex" at +0xd0 (kind 0x1, flags 0x41);
 * "physicsShapeIndex" at +0xd4 (kind 0x1, flags 0x1); then the registry's entry (0xcfcd28) */
void FUN_00cfc5d0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5946d38) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x1, Name("pbuf", false), physicsMeshBufferName(), 0xc8);
        fields.push(field);
        field.set(0x1, 0x41, Name("meshIndex", false), noTypeName(), 0xd0);
        fields.push(field);
        field.set(0x1, 0x1, Name("physicsShapeIndex", false), noTypeName(), 0xd4);
        fields.push(field);
        fields.lock.unlock();
        D_5946d38 = FUN_00cbb0e0(D_5945a38, physicsShapeRawMeshName(), physicsShapeName().index,
                                 0xe0, &fields, flags, create ? create : FUN_00cfc3e0,
                                 destroy ? destroy : FUN_00cfc5c0, &D_17ac828, 0);
    }
    D_16dc090 = saved;
}
