/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b79a8.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00be1030.cpp, leaf_00be1040.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00be1030(void *, const Name &name);
void FUN_00be1040(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of AnimationDataBind */
extern Type00503fb0 *D_58b6448;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x58b6598 (guard 0x58b6590)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &animationDataBindName() /* derived name */
{
    static Name D_58b6598("AnimationDataBind", false);
    return D_58b6598;
}

/* derived names: the named bits of "flags": a guarded static slot table
 * (0x58b6470, guard 0x58b6468, vtable 0x16c7020; its destructor 0x1331ee0
 * registered with __cxa_atexit at 0xbe1549) */
inline Object016c7020 &flagsNames058b6470() /* derived name */
{
    static Object016c7020 D_58b6470;
    return D_58b6470;
}

/* derived names: the registration of the class "AnimationDataBind" under "Object", the first of the names at 0x5949950 (0xd8 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "animName" at +0x24 (kind 0xa); "attributes" at +0x28
 * (kind 0xc, flags 0x10000, of the first name at 0x5949950); "flags" at +0x40
 * (kind 1, flags 2, the table, filled first when it is empty: 0xbe155a);
 * then the registry's entry (0xbe17c5) */
// NONMATCHING: module only: 365/494 in the wide mini with leaf_00d0c810.cpp, 2322 bytes as
// the base: the three-set reload of the three-field registrations (the old name index read
// again after the lock inc, `cmp [rbp-0xac], ebx` then `test rdi, rdi` at the first two
// sets: leaf_00ced910.cpp), the register assignment shifted with it (r13 and r14 swapped
// from 0xbe1069), and the family's post-RA residual
void FUN_00be1050(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58b6448) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("animName", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0xc, 0x10000, Name("attributes", false), D_5949950[0], 0x28);
        fields.push(field);
        Object016c7020 &flagNames = flagsNames058b6470();
        if (flagNames.size() == 0)
            flagNames.set(Name("UseAnimDataNumTracks"), 0, 0, 0);
        field.setNamed(0x1, 0x2, &flagNames, Name("flags", false), 0x40);
        fields.push(field);
        fields.lock.unlock();
        D_58b6448 = FUN_00cbb0e0(D_5945a38, animationDataBindName(), D_5949950[0].index, 0xd8,
                                 &fields, flags, create ? create : FUN_00be1030,
                                 destroy ? destroy : FUN_00be1040, &D_17ac748, 2);
    }
    D_16dc090 = saved;
}
