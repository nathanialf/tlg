/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00cccbd0.cpp, leaf_00cccd30.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00cccbd0(void *, const Name &name);
void FUN_00cccd30(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of ConstraintTargetExt */
extern Type00503fb0 *D_5945c20; /* derived name */

/* derived names: guarded name statics (0x58188d0 (guard 0x58188c8), 0x5945c40 (guard 0x5945c38), 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's destructor 0x1331800 */
inline const Name &constraintName() /* derived name */
{
    static Name D_58188d0("Constraint", false);
    return D_58188d0;
}

inline const Name &constraintTargetExtName() /* derived name */
{
    static Name D_5945c40("ConstraintTargetExt", false);
    return D_5945c40;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the registration of the class "ConstraintTargetExt" under "EntityExt" (0x40 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "constraint" at +0x38 (kind 0xc, flags 0x20007); then the registry's entry (0xccd1a5) */
void FUN_00cccd40(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5945c20) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x20007, Name("constraint", false), constraintName(), 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_5945c20 = FUN_00cbb0e0(D_5945a38, constraintTargetExtName(), entityExtName().index, 0x40,
                                 &fields, flags, create ? create : FUN_00cccbd0,
                                 destroy ? destroy : FUN_00cccd30, 0, 3);
    }
    D_16dc090 = saved;
}
