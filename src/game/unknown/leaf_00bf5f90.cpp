/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00bf5de0.cpp, leaf_00bf5f80.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00bf5de0(void *, const Name &name);
void FUN_00bf5f80(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of AnimationStateLink */
extern Type00503fb0 *D_58b6ca0; /* derived name */

/* derived names: guarded name statics (0x58b6c98 (guard 0x58b6c90), 0x57fc330 (guard 0x57fc328), 0x57c9dc8 (guard 0x57c9dc0), 0x58b6860 (guard 0x58b6858), 0x58b6c88 (guard 0x58b6c80), 0x580e638 (guard 0x580e630)), each registered with Name's destructor 0x1331800 */
inline const Name &animationStateName() /* derived name */
{
    static Name D_58b6c98("AnimationState", false);
    return D_58b6c98;
}

inline const Name &animationCondNodeName() /* derived name */
{
    static Name D_57fc330("AnimationCondNode", false);
    return D_57fc330;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &animationRatiosOverrideName() /* derived name */
{
    static Name D_58b6860("AnimationRatiosOverride", false);
    return D_58b6860;
}

inline const Name &animationBlendOpOverrideName() /* derived name */
{
    static Name D_58b6c88("AnimationBlendOpOverride", false);
    return D_58b6c88;
}

inline const Name &animationStateLinkName() /* derived name */
{
    static Name D_580e638("AnimationStateLink", false);
    return D_580e638;
}

/* derived names: the named values of "flags", "conditionOp", "motionOp", "ratioOp": guarded static tables (0x58b6cb0, guard 0x58b6ca8, vtable 0x16c7020; 0x58b6dd8, guard 0x58b6dd0, vtable 0x16c72e0; 0x58b6e08, guard 0x58b6e00, vtable 0x16c73a8; 0x58b6e48, guard 0x58b6e40, vtable 0x16c73a8; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &flagsNames058b6cb0() /* derived name */
{
    static Object016c7020 D_58b6cb0;
    return D_58b6cb0;
}

inline Object016c72e0 &conditionOpNames058b6dd8() /* derived name */
{
    static Object016c72e0 D_58b6dd8;
    return D_58b6dd8;
}

inline Object016c73a8 &motionOpNames058b6e08() /* derived name */
{
    static Object016c73a8 D_58b6e08;
    return D_58b6e08;
}

inline Object016c73a8 &ratioOpNames058b6e48() /* derived name */
{
    static Object016c73a8 D_58b6e48;
    return D_58b6e48;
}

/* derived names: the registration of the class "AnimationStateLink" under "Object" (0x70 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "flags" at +0x50 (kind 0x1, on the table flagsNames); "conditionOp" at +0x54 (kind 0x0, on the
 * table conditionOpNames); "motionOp" at +0x58 (kind 0x0, on the table motionOpNames); "ratioOp" at
 * +0x5c (kind 0x0, on the table ratioOpNames); "destination" at +0x40 (kind 0xc, flags 0x20004);
 * "conditions" at +0x28 (kind 0xc, flags 0x10000); "transitionTime" at +0x48 (kind 0x4); "distance"
 * at +0x4c (kind 0x4); "ratiosOverride" at +0x60 (kind 0xc); "blendOpOverride" at +0x68 (kind 0xc);
 * then the registry's entry (0xbf7928) */
void FUN_00bf5f90(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58b6ca0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames058b6cb0();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Interrupt"), 0, 0, 0);
            flagsTable.set(Name("Break on LinkCondition check"), 29, 0, 0);
            flagsTable.set(Name("Break on LinkCondition is True"), 30, 0, 0);
        }
        Object016c72e0 &conditionOpTable = conditionOpNames058b6dd8();
        if (conditionOpTable.size() == 0) {
            conditionOpTable.add(Name("And"), 0);
            conditionOpTable.add(Name("Or"), 1);
        }
        Object016c73a8 &motionOpTable = motionOpNames058b6e08();
        if (motionOpTable.size() == 0) {
            motionOpTable.add(Name("Lerp AB"), 0);
            motionOpTable.add(Name("NLerp AB"), 1);
            motionOpTable.add(Name("A"), 2);
            motionOpTable.add(Name("B"), 3);
        }
        Object016c73a8 &ratioOpTable = ratioOpNames058b6e48();
        if (ratioOpTable.size() == 0) {
            ratioOpTable.add(Name("EaseInOut"), 0);
            ratioOpTable.add(Name("EaseIn"), 1);
            ratioOpTable.add(Name("EaseOut"), 2);
            ratioOpTable.add(Name("Linear"), 3);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x50);
        fields.push(field);
        field.setNamed(0x0, 0x0, &conditionOpTable, Name("conditionOp", false), 0x54);
        fields.push(field);
        field.setNamed(0x0, 0x0, &motionOpTable, Name("motionOp", false), 0x58);
        fields.push(field);
        field.setNamed(0x0, 0x0, &ratioOpTable, Name("ratioOp", false), 0x5c);
        fields.push(field);
        field.set(0xc, 0x20004, Name("destination", false), animationStateName(), 0x40);
        fields.push(field);
        field.set(0xc, 0x10000, Name("conditions", false), animationCondNodeName(), 0x28);
        fields.push(field);
        field.set(0x4, 0x0, Name("transitionTime", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x4, 0x0, Name("distance", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0xc, 0x0, Name("ratiosOverride", false), animationRatiosOverrideName(), 0x60);
        fields.push(field);
        field.set(0xc, 0x0, Name("blendOpOverride", false), animationBlendOpOverrideName(), 0x68);
        fields.push(field);
        fields.lock.unlock();
        D_58b6ca0 = FUN_00cbb0e0(D_5945a38, animationStateLinkName(), D_5949950[0].index, 0x70,
                                 &fields, flags, create ? create : FUN_00bf5de0,
                                 destroy ? destroy : FUN_00bf5f80, 0, 0);
    }
    D_16dc090 = saved;
}
