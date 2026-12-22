/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00a02870.cpp, leaf_00a029e0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00a02870(void *, const Name &name);
void FUN_00a029e0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of ForceFieldProbe */
extern Type00503fb0 *D_5826358; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5826490 (guard 0x5826488),
 * 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &forceFieldProbeName() /* derived name */
{
    static Name D_5826490("ForceFieldProbe", false);
    return D_5826490;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the named bits of "flags": a guarded static slot table
 * (0x5826368, guard 0x5826360, vtable 0x16c7020; its destructor 0x1331ee0
 * registered with __cxa_atexit at 0xa02c39) */
inline Object016c7020 &flagsNames05826368() /* derived name */
{
    static Object016c7020 D_5826368;
    return D_5826368;
}

/* derived names: the registration of the class "ForceFieldProbe" under "EntityExt" (0x60 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line,
 * as FUN_00d457d0): its fields, each set on one record and appended to a locked local array under
 * the array's lock: "flags" at +0x34 (kind 1, the table, filled first when it is empty: 0xa02c4a);
 * "forceScale" at +0x38 (kind 4); "forceOffset" at +0x40 (kind 7); then the registry's entry
 * (0xa0321d) */
// NONMATCHING: module only: 177/531 in the wide mini with leaf_00d0c810.cpp, 2466 bytes for the
// base's 2498: the three-set reload of the three-field registrations (the record's old name
// indices read again after the lock inc, `cmp [rbp-N], ebx` and `cmp [rbp-N], 0` at the first
// two sets: leaf_00ced910.cpp) and the family's post-RA residual
void FUN_00a029f0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5826358) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagNames = flagsNames05826368();
        if (flagNames.size() == 0)
            flagNames.set(Name("Disable"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &flagNames, Name("flags", false), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("forceScale", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x7, 0x0, Name("forceOffset", false), noTypeName(), 0x40);
        fields.push(field);
        fields.lock.unlock();
        D_5826358 = FUN_00cbb0e0(D_5945a38, forceFieldProbeName(), entityExtName().index, 0x60,
                                 &fields, flags, create ? create : FUN_00a02870,
                                 destroy ? destroy : FUN_00a029e0, 0, 0);
    }
    D_16dc090 = saved;
}
