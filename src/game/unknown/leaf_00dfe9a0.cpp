/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00dfe810.cpp, leaf_00dfe990.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00dfe810(void *, const Name &name);
void FUN_00dfe990(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of AnimationBlendOpOverride */
extern Type00503fb0 *D_598c628;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x58b6c88 (guard 0x58b6c80)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &animationBlendOpOverrideName() /* derived name */
{
    static Name D_58b6c88("AnimationBlendOpOverride", false);
    return D_58b6c88;
}

/* derived names: the named values of "motionOp": a guarded static list
 * (0x598c638, guard 0x598c630, vtable 0x16c73a8; its destructor 0xcf5c20
 * registered with __cxa_atexit at 0xdfeb9a) */
inline Object016c73a8 &motionOpNames0598c638() /* derived name */
{
    static Object016c73a8 D_598c638;
    return D_598c638;
}

/* derived names: the registration of the class "AnimationBlendOpOverride" under "Object", the first of the names at 0x5949950 (0x48 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): under
 * the array's lock, the table of motionOp's names first, then the fields,
 * each set on one record and appended to a locked local array: "indices" at
 * +0x28 (kind 0x1, flags 0x10000); "motionOp" at +0x40 (kind 0, flags 0,
 * the table); then the registry's entry (0xdff149) */
// NONMATCHING: module only: 489/504 in the wide mini, 2370 bytes as the base: the family's
// post-RA residual (round 1850F, leaf_007b1760.cpp), and the deleter's reload
// and the registry's load allocated rbx and r15 where the base has r13 and rbx
// (0xdfefe2, 0xdff080, 0xdff10f, 0xdff11c); not a post-RA renaming (the link
// IR's code generator keeps it with -break-anti-dependencies=all and =none)
void FUN_00dfe9a0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598c628) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        /* the list filled through its slot 2 when it is empty, each name a
         * literal one (0xdfebb8 to 0xdfedd4): no call of the append in the
         * executable is direct */
        Object016c73a8 &motionOps = motionOpNames0598c638();
        if (motionOps.size() == 0) {
            motionOps.add(Name("Lerp AB"), 0);
            motionOps.add(Name("NLerp AB"), 1);
            motionOps.add(Name("A"), 2);
            motionOps.add(Name("B"), 3);
        }
        field.set(0x1, 0x10000, Name("indices", false), noTypeName(), 0x28);
        fields.push(field);
        field.setNamed(0, 0, &motionOps, Name("motionOp", false), 0x40);
        fields.push(field);
        fields.lock.unlock();
        D_598c628 = FUN_00cbb0e0(D_5945a38, animationBlendOpOverrideName(), D_5949950[0].index,
                                 0x48, &fields, flags, create ? create : FUN_00dfe810,
                                 destroy ? destroy : FUN_00dfe990, 0, 0);
    }
    D_16dc090 = saved;
}
