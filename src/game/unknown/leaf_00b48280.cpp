/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00b480b0.cpp, leaf_00b48270.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00b480b0(void *, const Name &name);
void FUN_00b48270(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of RBRelocateExt */
extern Type00503fb0 *D_5833b28; /* derived name */

/* derived names: guarded name statics (0x57cd9e0 (guard 0x57cd9d8), 0x5833b38 (guard 0x5833b30), 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's destructor 0x1331800 */
inline const Name &rigidBodyExtName() /* derived name */
{
    static Name D_57cd9e0("RigidBodyExt", false);
    return D_57cd9e0;
}

inline const Name &rBRelocateExtName() /* derived name */
{
    static Name D_5833b38("RBRelocateExt", false);
    return D_5833b38;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the registration of the class "RBRelocateExt" under "EntityExt" (0x90 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "rigidBodies" at +0x48 (kind 0xc, flags 0x10000); then the registry's entry (0xb486e5) */
void FUN_00b48280(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5833b28) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x10000, Name("rigidBodies", false), rigidBodyExtName(), 0x48);
        fields.push(field);
        fields.lock.unlock();
        D_5833b28 = FUN_00cbb0e0(D_5945a38, rBRelocateExtName(), entityExtName().index, 0x90,
                                 &fields, flags, create ? create : FUN_00b480b0,
                                 destroy ? destroy : FUN_00b48270, 0, 0);
    }
    D_16dc090 = saved;
}
