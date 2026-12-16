/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
// NONMATCHING: 198/204 in its wide mini (round 1874F): the parent index load `mov edx, [rip]` (the parent's index) is scheduled before the create/destroy selects where the base loads it after them (0xe01a57); the registrations with fields have the base order
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00e016b0.cpp, leaf_00e01810.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00e016b0(void *, const Name &name);
void FUN_00e01810(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of AnimationCondNode */
extern Type00503fb0 *D_598c810; /* derived name */

/* derived names: guarded name statics (0x57fc330 (guard 0x57fc328)), each registered with Name's destructor 0x1331800 */
inline const Name &animationCondNodeName() /* derived name */
{
    static Name D_57fc330("AnimationCondNode", false);
    return D_57fc330;
}

/* derived names: the registration of the class "AnimationCondNode" under "Object" (0x28 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * ; then the registry's entry (0xe01a7c) */
void FUN_00e01820(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_598c810) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        fields.lock.unlock();
        D_598c810 = FUN_00cbb0e0(D_5945a38, animationCondNodeName(), D_5949950[0].index, 0x28,
                                 &fields, flags, create ? create : FUN_00e016b0,
                                 destroy ? destroy : FUN_00e01810, 0, 0);
    }
    D_16dc090 = saved;
}
