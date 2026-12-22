/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00e93310.cpp, leaf_00e93470.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00e93310(void *, const Name &name);
void FUN_00e93470(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of ConstraintMalleable */
extern Type00503fb0 *D_5a8d7b0; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5a8d7c8 (guard 0x5a8d7c0), 0x5945d08 (guard 0x5945d00)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &constraintMalleableName() /* derived name */
{
    static Name D_5a8d7c8("ConstraintMalleable", false);
    return D_5a8d7c8;
}

inline const Name &constraintWrapperName() /* derived name */
{
    static Name D_5945d08("ConstraintWrapper", false);
    return D_5945d08;
}

/* derived names: the registration of the class "ConstraintMalleable" under "ConstraintWrapper" (0x68 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "strength" at +0x60 (kind 0x4, third word 2); then the registry's entry (0xe938c9) */
void FUN_00e93480(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5a8d7b0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("strength", false), noTypeName(), 0x60, 2);
        fields.push(field);
        fields.lock.unlock();
        D_5a8d7b0 = FUN_00cbb0e0(
            D_5945a38, constraintMalleableName(), constraintWrapperName().index, 0x68, &fields,
            flags, create ? create : FUN_00e93310, destroy ? destroy : FUN_00e93470, 0, 0);
    }
    D_16dc090 = saved;
}
