/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016cac28.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00cf67d0.cpp, leaf_00cf67e0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00cf67d0(void *, const Name &name);
void FUN_00cf67e0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PhysicsShape */
extern Type00503fb0 *D_5946c48; /* derived name */

/* derived names: the object the registration hands the registry as its ninth argument (lea at
 * 0xcf7dae): D_17ac818, its vptr 0x16b9b68 (read at 0x17ac818), an 8-byte object: the next word,
 * 0x17ac820, is another such object's (lea at 0xcfc1ea); no other reference in the text; its class
 * is not modelled here, so it is declared and its address passed */
class Object016b9b58;
extern Object016b9b58 D_17ac818;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5826a08 (guard 0x5826a00)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &physicsShapeName() /* derived name */
{
    static Name D_5826a08("PhysicsShape", false);
    return D_5826a08;
}

/* derived names: the named values of "type": guarded static tables (0x5946c58, guard 0x5946c50, vtable 0x16cac28; each registered
 * with its destructor through __cxa_atexit) */
inline Object016cac28 &typeNames05946c58() /* derived name */
{
    static Object016cac28 D_5946c58;
    return D_5946c58;
}

/* derived names: the registration of the class "PhysicsShape" under "Object" (0xd0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "type" at +0xb0 (kind 0x0, flags 0x3, on the table typeNames); "translation" at +0x40 (kind 0x7,
 * third word 1); "rotation" at +0x50 (kind 0x7, flags 0x20, third word 1); "scale" at +0x60 (kind
 * 0x4, third word 1); "density" at +0x64 (kind 0x4, third word 1); "inertiaFactor" at +0x68 (kind
 * 0x4, third word 1); "centerOfMassOffset" at +0x70 (kind 0x7, third word 1); "attribValue" at
 * +0x80 (kind 0x0); "boxMin" at +0x90 (kind 0x7, flags 0x3); "boxMax" at +0xa0 (kind 0x7, flags
 * 0x3); then the registry's entry (0xcf7df9) */
void FUN_00cf67f0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5946c48) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016cac28 &typeTable = typeNames05946c58();
        if (typeTable.size() == 0) {
            typeTable.add(Name("Sphere"), 0);
            typeTable.add(Name("Box"), 1);
            typeTable.add(Name("Capsule"), 2);
            typeTable.add(Name("Cylinder"), 3);
            typeTable.add(Name("Convex"), 4);
            typeTable.add(Name("Mesh"), 5);
            typeTable.add(Name("RawMesh"), 6);
            typeTable.add(Name("Compound"), 7);
        }
        field.setNamed(0x0, 0x3, &typeTable, Name("type", false), 0xb0);
        fields.push(field);
        field.set(0x7, 0x0, Name("translation", false), noTypeName(), 0x40, 1);
        fields.push(field);
        field.set(0x7, 0x20, Name("rotation", false), noTypeName(), 0x50, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("scale", false), noTypeName(), 0x60, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("density", false), noTypeName(), 0x64, 1);
        fields.push(field);
        field.set(0x4, 0x0, Name("inertiaFactor", false), noTypeName(), 0x68, 1);
        fields.push(field);
        field.set(0x7, 0x0, Name("centerOfMassOffset", false), noTypeName(), 0x70, 1);
        fields.push(field);
        field.set(0x0, 0x0, Name("attribValue", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0x7, 0x3, Name("boxMin", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x7, 0x3, Name("boxMax", false), noTypeName(), 0xa0);
        fields.push(field);
        fields.lock.unlock();
        D_5946c48 = FUN_00cbb0e0(D_5945a38, physicsShapeName(), D_5949950[0].index, 0xd0, &fields,
                                 flags, create ? create : FUN_00cf67d0,
                                 destroy ? destroy : FUN_00cf67e0, &D_17ac818, 0);
    }
    D_16dc090 = saved;
}
