/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"
#include "tlg_game_registertype.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00e016b0.cpp, leaf_00e01810.cpp) */
Object016b9108 *FUN_00e016b0(void *, const Name &name);
void FUN_00e01810(Object00cb65f0 *object);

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
 * no field (the local array locked and given back empty), then the registry's entry (0xe01a7c) */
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
        fields.lock.lock();
        fields.lock.unlock();
        D_598c810 =
            registerRootType(D_5945a38, animationCondNodeName(), 0x28, &fields, flags,
                             create ? create : FUN_00e016b0, destroy ? destroy : FUN_00e01810);
    }
    D_16dc090 = saved;
}
