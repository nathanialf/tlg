/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object016c74e0.h"
#include "tlg_game_object016cb078.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00bf1b20.cpp, leaf_00bf1e20.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00bf1b20(void *, const Name &name);
void FUN_00bf1e20(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of AnimationState */
extern Type00503fb0 *D_58b6970;

/* derived names: guarded name statics (0x580e638 (guard 0x580e630), 0x57fc330 (guard 0x57fc328), 0x57c9dc8 (guard 0x57c9dc0), 0x57fbff0 (guard 0x57fbfe8), 0x58b65d8 (guard 0x58b65d0), 0x57fc058 (guard 0x57fc050), 0x58b6860 (guard 0x58b6858), 0x58b6c88 (guard 0x58b6c80), 0x58b6c98 (guard 0x58b6c90)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &animationStateLinkName() /* derived name */
{
    static Name D_580e638("AnimationStateLink", false);
    return D_580e638;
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

inline const Name &bhvNodeName() /* derived name */
{
    static Name D_57fbff0("BhvNode", false);
    return D_57fbff0;
}

inline const Name &animationInputName() /* derived name */
{
    static Name D_58b65d8("AnimationInput", false);
    return D_58b65d8;
}

inline const Name &flowPlugName() /* derived name */
{
    static Name D_57fc058("FlowPlug", false);
    return D_57fc058;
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

inline const Name &animationStateName() /* derived name */
{
    static Name D_58b6c98("AnimationState", false);
    return D_58b6c98;
}

/* derived names: the named values of "linMotion", "ignoreLinMotion", "rotMotion", "ignoreRotMotion", "conditionOp", "motionOp", "ratioOp", "flags": guarded static tables (0x58b6980, guard 0x58b6978, vtable 0x16cb078; 0x58b69d0, guard 0x58b69c8, vtable 0x16cb078; 0x58b6a20, guard 0x58b6a18, vtable 0x16c74e0; 0x58b6a68, guard 0x58b6a60, vtable 0x16c74e0; 0x58b6ab0, guard 0x58b6aa8, vtable 0x16c72e0; 0x58b6ae0, guard 0x58b6ad8, vtable 0x16c73a8; 0x58b6b20, guard 0x58b6b18, vtable 0x16c73a8; 0x58b6b60, guard 0x58b6b58, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016cb078 &linMotionNames058b6980() /* derived name */
{
    static Object016cb078 D_58b6980;
    return D_58b6980;
}

inline Object016cb078 &ignoreLinMotionNames058b69d0() /* derived name */
{
    static Object016cb078 D_58b69d0;
    return D_58b69d0;
}

inline Object016c74e0 &rotMotionNames058b6a20() /* derived name */
{
    static Object016c74e0 D_58b6a20;
    return D_58b6a20;
}

inline Object016c74e0 &ignoreRotMotionNames058b6a68() /* derived name */
{
    static Object016c74e0 D_58b6a68;
    return D_58b6a68;
}

inline Object016c72e0 &conditionOpNames058b6ab0() /* derived name */
{
    static Object016c72e0 D_58b6ab0;
    return D_58b6ab0;
}

inline Object016c73a8 &motionOpNames058b6ae0() /* derived name */
{
    static Object016c73a8 D_58b6ae0;
    return D_58b6ae0;
}

inline Object016c73a8 &ratioOpNames058b6b20() /* derived name */
{
    static Object016c73a8 D_58b6b20;
    return D_58b6b20;
}

inline Object016c7020 &flagsNames058b6b60() /* derived name */
{
    static Object016c7020 D_58b6b60;
    return D_58b6b60;
}

/* derived names: the registration of the class "AnimationState" under "BhvNode" (0x110 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0):its
 * fields, each set on one record and appended to a locked local array under
 * the array's lock: "flags" at +0x84 (kind 0x1, flags 0x0, on the table flagsNames); "linMotion" at +0x68 (kind 0x0, flags 0x0, on the table linMotionNames); "ignoreLinMotion" at +0x6c (kind 0x0, flags 0x0, on the table ignoreLinMotionNames); "rotMotion" at +0x70 (kind 0x0, flags 0x0, on the table rotMotionNames); "ignoreRotMotion" at +0x74 (kind 0x0, flags 0x0, on the table ignoreRotMotionNames); "conditionOp" at +0x78 (kind 0x0, flags 0x0, on the table conditionOpNames); "motionOp" at +0x7c (kind 0x0, flags 0x0, on the table motionOpNames); "ratioOp" at +0x80 (kind 0x0, flags 0x0, on the table ratioOpNames); "links" at +0x28 (kind 0xc, flags 0x10000); "conditions" at +0x40 (kind 0xc, flags 0x10000); "transitionTime" at +0x60 (kind 0x4, flags 0x0); "distance" at +0x64 (kind 0x4, flags 0x0); "input" at +0x58 (kind 0xc, flags 0x0); "modifiers" at +0x98 (kind 0xc, flags 0x10000); "inputs" at +0xb0 (kind 0xc, flags 0x10000); "plugs" at +0xc8 (kind 0xc, flags 0x10000); "destinationPlugs" at +0xe0 (kind 0xc, flags 0x10002); "ratiosOverride" at +0x88 (kind 0xc, flags 0x0); "blendOpOverride" at +0x90 (kind 0xc, flags 0x0); "userData" at +0xf8 (kind 0xa, flags 0x10000); then the registry's entry (0xbf561e) */
void FUN_00bf1e30(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58b6970) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016cb078 &linMotionTable = linMotionNames058b6980();
        if (linMotionTable.size() == 0) {
            linMotionTable.add(Name("None"), 0);
            linMotionTable.add(Name("XYZ"), 1);
            linMotionTable.add(Name("XZ"), 2);
            linMotionTable.add(Name("Y"), 3);
            linMotionTable.add(Name("PassThrough"), 4);
            linMotionTable.add(Name("Snapshot"), 5);
        }
        Object016cb078 &ignoreLinMotionTable = ignoreLinMotionNames058b69d0();
        if (ignoreLinMotionTable.size() == 0) {
            ignoreLinMotionTable.add(Name("None"), 0);
            ignoreLinMotionTable.add(Name("XYZ"), 1);
            ignoreLinMotionTable.add(Name("XZ"), 2);
            ignoreLinMotionTable.add(Name("Y"), 3);
        }
        Object016c74e0 &rotMotionTable = rotMotionNames058b6a20();
        if (rotMotionTable.size() == 0) {
            rotMotionTable.add(Name("None"), 0);
            rotMotionTable.add(Name("XYZ"), 1);
            rotMotionTable.add(Name("Y"), 2);
            rotMotionTable.add(Name("PassThrough"), 3);
            rotMotionTable.add(Name("Snapshot"), 4);
        }
        Object016c74e0 &ignoreRotMotionTable = ignoreRotMotionNames058b6a68();
        if (ignoreRotMotionTable.size() == 0) {
            ignoreRotMotionTable.add(Name("None"), 0);
            ignoreRotMotionTable.add(Name("XYZ"), 1);
            ignoreRotMotionTable.add(Name("Y"), 2);
        }
        Object016c72e0 &conditionOpTable = conditionOpNames058b6ab0();
        if (conditionOpTable.size() == 0) {
            conditionOpTable.add(Name("And"), 0);
            conditionOpTable.add(Name("Or"), 1);
        }
        Object016c73a8 &motionOpTable = motionOpNames058b6ae0();
        if (motionOpTable.size() == 0) {
            motionOpTable.add(Name("Lerp AB"), 0);
            motionOpTable.add(Name("NLerp AB"), 1);
            motionOpTable.add(Name("A"), 2);
            motionOpTable.add(Name("B"), 3);
        }
        Object016c73a8 &ratioOpTable = ratioOpNames058b6b20();
        if (ratioOpTable.size() == 0) {
            ratioOpTable.add(Name("EaseInOut"), 0);
            ratioOpTable.add(Name("EaseIn"), 1);
            ratioOpTable.add(Name("EaseOut"), 2);
            ratioOpTable.add(Name("Linear"), 3);
        }
        Object016c7020 &flagsTable = flagsNames058b6b60();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("NoInterrupt"), 0, 0, 0);
            flagsTable.set(Name("NoImplicitTransition"), 1, 0, 0);
            flagsTable.set(Name("DisableState"), 23, 0, 0);
            flagsTable.set(Name("Break on StateCondition check"), 24, 0, 0);
            flagsTable.set(Name("Break on LinkCondition check"), 25, 0, 0);
            flagsTable.set(Name("Break on StateCondition is True"), 26, 0, 0);
            flagsTable.set(Name("Break on LinkCondition is True"), 27, 0, 0);
            flagsTable.set(Name("Break on enter"), 28, 0, 0);
            flagsTable.set(Name("Break on leave"), 29, 0, 0);
            flagsTable.set(Name("Break on queued"), 30, 0, 0);
            flagsTable.set(Name("Break on dequeued"), 31, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x84);
        fields.push(field);
        field.setNamed(0x0, 0x0, &linMotionTable, Name("linMotion", false), 0x68);
        fields.push(field);
        field.setNamed(0x0, 0x0, &ignoreLinMotionTable, Name("ignoreLinMotion", false), 0x6c);
        fields.push(field);
        field.setNamed(0x0, 0x0, &rotMotionTable, Name("rotMotion", false), 0x70);
        fields.push(field);
        field.setNamed(0x0, 0x0, &ignoreRotMotionTable, Name("ignoreRotMotion", false), 0x74);
        fields.push(field);
        field.setNamed(0x0, 0x0, &conditionOpTable, Name("conditionOp", false), 0x78);
        fields.push(field);
        field.setNamed(0x0, 0x0, &motionOpTable, Name("motionOp", false), 0x7c);
        fields.push(field);
        field.setNamed(0x0, 0x0, &ratioOpTable, Name("ratioOp", false), 0x80);
        fields.push(field);
        field.set(0xc, 0x10000, Name("links", false), animationStateLinkName(), 0x28);
        fields.push(field);
        field.set(0xc, 0x10000, Name("conditions", false), animationCondNodeName(), 0x40);
        fields.push(field);
        field.set(0x4, 0x0, Name("transitionTime", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x4, 0x0, Name("distance", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0xc, 0x0, Name("input", false), bhvNodeName(), 0x58);
        fields.push(field);
        field.set(0xc, 0x10000, Name("modifiers", false), bhvNodeName(), 0x98);
        fields.push(field);
        field.set(0xc, 0x10000, Name("inputs", false), animationInputName(), 0xb0);
        fields.push(field);
        field.set(0xc, 0x10000, Name("plugs", false), flowPlugName(), 0xc8);
        fields.push(field);
        field.set(0xc, 0x10002, Name("destinationPlugs", false), flowPlugName(), 0xe0);
        fields.push(field);
        field.set(0xc, 0x0, Name("ratiosOverride", false), animationRatiosOverrideName(), 0x88);
        fields.push(field);
        field.set(0xc, 0x0, Name("blendOpOverride", false), animationBlendOpOverrideName(), 0x90);
        fields.push(field);
        field.set(0xa, 0x10000, Name("userData", false), noTypeName(), 0xf8);
        fields.push(field);
        fields.lock.unlock();
        D_58b6970 = FUN_00cbb0e0(D_5945a38, animationStateName(), bhvNodeName().index, 0x110,
                                 &fields, flags, create ? create : FUN_00bf1b20,
                                 destroy ? destroy : FUN_00bf1e20, 0, 0);
    }
    D_16dc090 = saved;
}
