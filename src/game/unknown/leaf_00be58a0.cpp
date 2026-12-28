/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b7a90.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00be56b0.cpp, leaf_00be5890.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00be56b0(void *, const Name &name);
void FUN_00be5890(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, RecordList002033c0 *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of MultipleAnimationDataBind */
extern Type00503fb0 *D_58b6460; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x58b6440 (guard 0x58b6438)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &multipleAnimationDataBindName() /* derived name */
{
    static Name D_58b6440("MultipleAnimationDataBind", false);
    return D_58b6440;
}

/* derived names: the registration of the class "MultipleAnimationDataBind" under "Object" (0x88 bytes), once, on
 * the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "data" at +0x28, "packedAttributes" at +0x58, "names" at +0x70; then the registry's entry (0xbe5f2f) */
void FUN_00be58a0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58b6460) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xb, 0x1, Name("data", false), noTypeName(), 0x28);
        fields.push(field);
        field.set(0xc, 0x10000, Name("packedAttributes", false), D_5949950[0], 0x58);
        fields.push(field);
        field.set(0xa, 0x10002, Name("names", false), noTypeName(), 0x70);
        fields.push(field);
        fields.lock.unlock();
        D_58b6460 = FUN_00cbb0e0(D_5945a38, multipleAnimationDataBindName(), D_5949950[0].index,
                                 0x88, &fields, flags, create ? create : FUN_00be56b0,
                                 destroy ? destroy : FUN_00be5890, &D_17ac750, 2);
    }
    D_16dc090 = saved;
}
