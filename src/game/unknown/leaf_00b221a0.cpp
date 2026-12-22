/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00b22030.cpp, leaf_00b22190.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00b22030(void *, const Name &name);
void FUN_00b22190(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of CustomWaterModifierGroup (Object016b5530) */
extern Type00503fb0 *D_5832e10;

/* derived names: the class's name, and its parent's: guarded statics
 * (0x5832e20, guard 0x5832e18; 0x581fc38, guard 0x581fc30), each registered
 * with Name's destructor 0x1331800 */
static const Name &customWaterModifierGroupName() /* derived name */
{
    static Name D_5832e20("CustomWaterModifierGroup", false);
    return D_5832e20;
}

inline const Name &modifierGroupName() /* derived name */
{
    static Name D_581fc38("ModifierGroup", false);
    return D_581fc38;
}

/* derived names: the registration of the class "CustomWaterModifierGroup"
 * under "ModifierGroup" (0x80 bytes), once, on the heap of the table's third
 * owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * no fields (the local array locked and given back empty), then the
 * registry's entry (0xb22462), then the array's destructor in line, each
 * record's names released (0xb22467 to 0xb2255e; the record's destructor is
 * out of line at the unit stage, leaf_002033c0.cpp) */
void FUN_00b221a0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5832e10) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_5832e10 = FUN_00cbb0e0(
            D_5945a38, customWaterModifierGroupName(), modifierGroupName().index, 0x80, &fields,
            flags, create ? create : FUN_00b22030, destroy ? destroy : FUN_00b22190, 0, 0);
    }
    D_16dc090 = saved;
}
