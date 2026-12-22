/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00bdd0d0.cpp, leaf_00bdd2e0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00bdd0d0(void *, const Name &name);
void FUN_00bdd2e0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of AnimationBlend2N */
extern Type00503fb0 *D_58b62c0;

/* derived names: guarded name statics (0x57fbff0 (guard 0x57fbfe8), 0x57c9dc8 (guard 0x57c9dc0), 0x582e8d0 (guard 0x582e8c8)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &bhvNodeName() /* derived name */
{
    static Name D_57fbff0("BhvNode", false);
    return D_57fbff0;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &animationBlend2NName() /* derived name */
{
    static Name D_582e8d0("AnimationBlend2N", false);
    return D_582e8d0;
}

/* derived names: the named values of "motionOp": guarded static tables (0x58b62d0, guard 0x58b62c8, vtable 0x16c72e0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c72e0 &motionOpNames058b62d0() /* derived name */
{
    static Object016c72e0 D_58b62d0;
    return D_58b62d0;
}

/* derived names: the registration of the class "AnimationBlend2N" under "BhvNode" (0x80 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "children" at +0x28 (kind 0xc, flags 0x10000); "min" at +0x40 (kind 0x4, flags 0x0); "max" at +0x44 (kind 0x4, flags 0x0); "startRanges" at +0x48 (kind 0x4, flags 0x10000); "endRanges" at +0x60 (kind 0x4, flags 0x10000); "motionOp" at +0x78 (kind 0x0, flags 0x0, on the table motionOpNames); then the registry's entry (0xbde00c) */
void FUN_00bdd2f0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58b62c0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c72e0 &motionOpTable = motionOpNames058b62d0();
        if (motionOpTable.size() == 0) {
            motionOpTable.add(Name("Lerp AB"), 0);
            motionOpTable.add(Name("NLerp AB"), 1);
        }
        field.set(0xc, 0x10000, Name("children", false), bhvNodeName(), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("min", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("max", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x4, 0x10000, Name("startRanges", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x4, 0x10000, Name("endRanges", false), noTypeName(), 0x60);
        fields.push(field);
        field.setNamed(0x0, 0x0, &motionOpTable, Name("motionOp", false), 0x78);
        fields.push(field);
        fields.lock.unlock();
        D_58b62c0 = FUN_00cbb0e0(D_5945a38, animationBlend2NName(), bhvNodeName().index, 0x80,
                                 &fields, flags, create ? create : FUN_00bdd0d0,
                                 destroy ? destroy : FUN_00bdd2e0, 0, 0);
    }
    D_16dc090 = saved;
}
