/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00cfba50.cpp, leaf_00cfbc30.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00cfba50(void *, const Name &name);
void FUN_00cfbc30(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PhysicsShapeMesh */
extern Type00503fb0 *D_5946d30; /* derived name */

/* derived names: the object the registration hands the registry as its ninth argument (lea at
 * 0xcfc1e7): D_17ac820, its vptr 0x16b9bf0 (read at 0x17ac820), an 8-byte object: the next word,
 * 0x17ac828, is another such object's (lea at 0xcfcce0); no other reference in the text; its class
 * is not modelled here, so it is declared and its address passed */
class Object016b9be0;
extern Object016b9be0 D_17ac820;

/* derived names: guarded name statics (0x581b920 (guard 0x581b918), 0x5946d48 (guard 0x5946d40), 0x5946d58 (guard 0x5946d50), 0x5826a08 (guard 0x5826a00)), each registered with Name's destructor 0x1331800 */
inline const Name &renderExtName() /* derived name */
{
    static Name D_581b920("RenderExt", false);
    return D_581b920;
}

inline const Name &convexMeshParamsName() /* derived name */
{
    static Name D_5946d48("ConvexMeshParams", false);
    return D_5946d48;
}

inline const Name &physicsShapeMeshName() /* derived name */
{
    static Name D_5946d58("PhysicsShapeMesh", false);
    return D_5946d58;
}

inline const Name &physicsShapeName() /* derived name */
{
    static Name D_5826a08("PhysicsShape", false);
    return D_5826a08;
}

/* derived names: the registration of the class "PhysicsShapeMesh" under "PhysicsShape" (0xe0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "renderable" at +0xd0 (kind 0xc, flags 0x5); "convexParams" at +0xd8 (kind 0xc, third word 1);
 * then the registry's entry (0xcfc232) */
void FUN_00cfbc40(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5946d30) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x5, Name("renderable", false), renderExtName(), 0xd0);
        fields.push(field);
        field.set(0xc, 0x0, Name("convexParams", false), convexMeshParamsName(), 0xd8, 1);
        fields.push(field);
        fields.lock.unlock();
        D_5946d30 = FUN_00cbb0e0(D_5945a38, physicsShapeMeshName(), physicsShapeName().index, 0xe0,
                                 &fields, flags, create ? create : FUN_00cfba50,
                                 destroy ? destroy : FUN_00cfbc30, &D_17ac820, 0);
    }
    D_16dc090 = saved;
}
