/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00bdb9d0.cpp, leaf_00bdbb40.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00bdb9d0(void *, const Name &name);
void FUN_00bdbb40(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of AnimationBhvExtern (Object016b7860) */
extern Type00503fb0 *D_58b6258;

/* derived names: the class's name, and its parent's: guarded statics
 * (0x58b6268, guard 0x58b6260; 0x58b6278, guard 0x58b6270), each registered
 * with Name's destructor 0x1331800 */
static const Name &animationBhvExternName() /* derived name */
{
    static Name D_58b6268("AnimationBhvExtern", false);
    return D_58b6268;
}

inline const Name &bhvExternName() /* derived name */
{
    static Name D_58b6278("BhvExtern", false);
    return D_58b6278;
}

/* derived names: the registration of the class "AnimationBhvExtern"
 * under "BhvExtern" (0x50 bytes), once, on the heap of the table's third
 * owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * no fields (the local array locked and given back empty), then the
 * registry's entry (0xbdbe12), then the array's destructor in line, each
 * record's names released (0xbdbe17 to 0xbdbf0e; the record's destructor is
 * out of line at the unit stage, leaf_002033c0.cpp) */
void FUN_00bdbb50(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58b6258) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_58b6258 = FUN_00cbb0e0(D_5945a38, animationBhvExternName(), bhvExternName().index, 0x50,
                                 &fields, flags, create ? create : FUN_00bdb9d0,
                                 destroy ? destroy : FUN_00bdbb40, 0, 0);
    }
    D_16dc090 = saved;
}
