/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00ceea00.cpp, leaf_00ceeb90.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00ceea00(void *, const Name &name);
void FUN_00ceeb90(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PhysicsRawDataExt */
extern Type00503fb0 *D_59468d8;

/* derived names: guarded name statics (0x59468e8 (guard 0x59468e0), 0x59468f8 (guard 0x59468f0), 0x5945c50 (guard 0x5945c48)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &physicsRawDataName() /* derived name */
{
    static Name D_59468e8("PhysicsRawData", false);
    return D_59468e8;
}

inline const Name &physicsRawDataExtName() /* derived name */
{
    static Name D_59468f8("PhysicsRawDataExt", false);
    return D_59468f8;
}

inline const Name &physicsExtName() /* derived name */
{
    static Name D_5945c50("PhysicsExt", false);
    return D_5945c50;
}

/* derived names: the registration of the class "PhysicsRawDataExt" under "PhysicsExt" (0x68 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "rawData" at +0x60 (kind 0xc, flags 0x0); then the registry's entry (0xcef005) */
// NONMATCHING: module only: the family's post-RA residual (round 1850F, leaf_007b1760.cpp)
void FUN_00ceeba0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_59468d8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x0, Name("rawData", false), physicsRawDataName(), 0x60);
        fields.push(field);
        fields.lock.unlock();
        D_59468d8 = FUN_00cbb0e0(D_5945a38, physicsRawDataExtName(), physicsExtName().index, 0x68,
                                 &fields, flags, create ? create : FUN_00ceea00,
                                 destroy ? destroy : FUN_00ceeb90, 0, 0);
    }
    D_16dc090 = saved;
}
