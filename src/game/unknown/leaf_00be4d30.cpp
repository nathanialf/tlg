/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00be4a80.cpp, leaf_00be4d20.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00be4a80(void *, const Name &name);
void FUN_00be4d20(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PackedAnimationDataBind */
extern Type00503fb0 *D_58b6458;

/* derived names: guarded name statics (0x58b6440 (guard 0x58b6438), 0x57c9dc8 (guard 0x57c9dc0), 0x58b65b8 (guard 0x58b65b0), 0x58b6598 (guard 0x58b6590)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &multipleAnimationDataBindName() /* derived name */
{
    static Name D_58b6440("MultipleAnimationDataBind", false);
    return D_58b6440;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &packedAnimationDataBindName() /* derived name */
{
    static Name D_58b65b8("PackedAnimationDataBind", false);
    return D_58b65b8;
}

inline const Name &animationDataBindName() /* derived name */
{
    static Name D_58b6598("AnimationDataBind", false);
    return D_58b6598;
}

/* derived names: the registration of the class "PackedAnimationDataBind" under "AnimationDataBind" (0xe8 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "madb" at +0xd8 (kind 0xc, flags 0x4); "adbIndex" at +0xe0 (kind 0x1, flags 0x0); then the registry's entry (0xbe5303) */
// NONMATCHING: module only: the family's post-RA residual (round 1850F, leaf_007b1760.cpp)
void FUN_00be4d30(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_58b6458) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x4, Name("madb", false), multipleAnimationDataBindName(), 0xd8);
        fields.push(field);
        field.set(0x1, 0x0, Name("adbIndex", false), noTypeName(), 0xe0);
        fields.push(field);
        fields.lock.unlock();
        D_58b6458 = FUN_00cbb0e0(
            D_5945a38, packedAnimationDataBindName(), animationDataBindName().index, 0xe8, &fields,
            flags, create ? create : FUN_00be4a80, destroy ? destroy : FUN_00be4d20, 0, 2);
    }
    D_16dc090 = saved;
}
