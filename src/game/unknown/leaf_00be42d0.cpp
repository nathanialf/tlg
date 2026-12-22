/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00be4000.cpp, leaf_00be42c0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00be4000(void *, const Name &name);
void FUN_00be42c0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of RawAnimationDataBind */
extern Type00503fb0 *D_58b6450; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x58b65a8 (guard 0x58b65a0), 0x58b6598 (guard 0x58b6590)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &rawAnimationDataBindName() /* derived name */
{
    static Name D_58b65a8("RawAnimationDataBind", false);
    return D_58b65a8;
}

inline const Name &animationDataBindName() /* derived name */
{
    static Name D_58b6598("AnimationDataBind", false);
    return D_58b6598;
}

/* derived names: the registration of the class "RawAnimationDataBind" under "AnimationDataBind" (0x108 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "data" at +0xd8 (kind 0xb, flags 0x1); then the registry's entry (0xbe4719) */
void FUN_00be42d0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58b6450) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xb, 0x1, Name("data", false), noTypeName(), 0xd8);
        fields.push(field);
        fields.lock.unlock();
        D_58b6450 = FUN_00cbb0e0(
            D_5945a38, rawAnimationDataBindName(), animationDataBindName().index, 0x108, &fields,
            flags, create ? create : FUN_00be4000, destroy ? destroy : FUN_00be42c0, 0, 2);
    }
    D_16dc090 = saved;
}
