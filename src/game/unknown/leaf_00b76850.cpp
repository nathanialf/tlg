/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00b766d0.cpp, leaf_00b76840.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00b766d0(void *, const Name &name);
void FUN_00b76840(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PostPhysicsPushExt */
extern Type00503fb0 *D_5835760; /* derived name */

/* derived names: guarded name statics (0x58358a0 (guard 0x5835898), 0x57ca3b8 (guard 0x57ca3b0)),
 * each registered with Name's destructor 0x1331800 */
inline const Name &postPhysicsPushExtName() /* derived name */
{
    static Name D_58358a0("PostPhysicsPushExt", false);
    return D_58358a0;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: named bits no field of the class refers to: a guarded static slot table
 * (0x5835778, guard 0x5835770, vtable 0x16c7020; its destructor 0x1331ee0 registered with
 * __cxa_atexit at 0xb76a89) */
inline Object016c7020 &bitNames05835778() /* derived name */
{
    static Object016c7020 D_5835778;
    return D_5835778;
}

/* derived names: the registration of the class "PostPhysicsPushExt" under "EntityExt" (0x70
 * bytes), once, on the heap of the table's third owner (the thread's heap switched and put back in
 * line, as FUN_00d457d0): no field; under the local array's lock only the table, filled when it is
 * empty ("ActivateOnPushDisabled" bit 1, 0xb76aed); then the registry's entry (0xb76c62) */
// NONMATCHING: module only: 78/288 in the wide mini with leaf_00d0c810.cpp, 1330 bytes for the
// base's 1346: the register assignment around the lock (the base's `mov r13d, 1` for the exchange
// and `lea r14, [rbp-N]` kept for the spin's call, `lea rcx` rematerialised at the second
// exchange; this build keeps the lock's address in r13 and the 1 in r14), as leaf_00be1050.cpp's
// r13/r14 shift; an unused record changes nothing (probe, round 1856F)
void FUN_00b76850(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5835760) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        Object016c7020 &names = bitNames05835778();
        if (names.size() == 0)
            names.set(Name("ActivateOnPushDisabled"), 1, 0, 0);
        fields.lock.unlock();
        D_5835760 = FUN_00cbb0e0(D_5945a38, postPhysicsPushExtName(), entityExtName().index, 0x70,
                                 &fields, flags, create ? create : FUN_00b766d0,
                                 destroy ? destroy : FUN_00b76840, 0, 0);
    }
    D_16dc090 = saved;
}
