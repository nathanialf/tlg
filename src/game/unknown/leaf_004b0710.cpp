/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_004b0570.cpp, leaf_004b0700.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_004b0570(void *, const Name &name);
void FUN_004b0700(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of SoldierTargetCaptureDoor (Object016aa140) */
extern Type00503fb0 *D_57d79c0;

/* derived names: the class's name, and its parent's: guarded statics
 * (0x57d79e0, guard 0x57d79d8; 0x57d7888, guard 0x57d7880), each registered
 * with Name's destructor 0x1331800 */
static const Name &soldierTargetCaptureDoorName() /* derived name */
{
    static Name D_57d79e0("SoldierTargetCaptureDoor", false);
    return D_57d79e0;
}

inline const Name &soldierTargetName() /* derived name */
{
    static Name D_57d7888("SoldierTarget", false);
    return D_57d7888;
}

/* derived names: the registration of the class "SoldierTargetCaptureDoor"
 * under "SoldierTarget" (0x90 bytes), once, on the heap of the table's third
 * owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * no fields (the local array locked and given back empty), then the
 * registry's entry (0x4b09d2), then the array's destructor in line, each
 * record's names released (0x4b09d7 to 0x4b0ace; the record's destructor is
 * out of line at the unit stage, leaf_002033c0.cpp) */
void FUN_004b0710(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57d79c0) {
        Array01343a80<Record002033c0> fields;
        fields.lock.lock();
        fields.lock.unlock();
        D_57d79c0 = FUN_00cbb0e0(
            D_5945a38, soldierTargetCaptureDoorName(), soldierTargetName().index, 0x90, &fields,
            flags, create ? create : FUN_004b0570, destroy ? destroy : FUN_004b0700, 0, 0);
    }
    D_16dc090 = saved;
}
