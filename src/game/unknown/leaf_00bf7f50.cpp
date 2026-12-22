/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00bf7d70.cpp, leaf_00bf7f40.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00bf7d70(void *, const Name &name);
void FUN_00bf7f40(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of AnimationStateMachine */
extern Type00503fb0 *D_58b6e80; /* derived name */

/* derived names: guarded name statics (0x58b6c98 (guard 0x58b6c90), 0x57c9dc8 (guard 0x57c9dc0), 0x58b6fb8 (guard 0x58b6fb0), 0x57fbff0 (guard 0x57fbfe8)), each registered with Name's destructor 0x1331800 */
inline const Name &animationStateName() /* derived name */
{
    static Name D_58b6c98("AnimationState", false);
    return D_58b6c98;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &animationStateMachineName() /* derived name */
{
    static Name D_58b6fb8("AnimationStateMachine", false);
    return D_58b6fb8;
}

inline const Name &bhvNodeName() /* derived name */
{
    static Name D_57fbff0("BhvNode", false);
    return D_57fbff0;
}

/* derived names: the named values of "debugFlags": guarded static tables (0x58b6e90, guard 0x58b6e88, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &debugFlagsNames058b6e90() /* derived name */
{
    static Object016c7020 D_58b6e90;
    return D_58b6e90;
}

/* derived names: the registration of the class "AnimationStateMachine" under "BhvNode" (0x70 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "debugFlags" at +0x28 (kind 0x1, on the table debugFlagsNames); "states" at +0x30 (kind 0xc,
 * flags 0x10000); "defaultState" at +0x48 (kind 0xc, flags 0x20004); "endStates" at +0x50 (kind
 * 0xc, flags 0x10004); "stateConditionDistanceBoost" at +0x68 (kind 0x4);
 * "linkConditionDistanceBoost" at +0x6c (kind 0x4); then the registry's entry (0xbf8c67) */
void FUN_00bf7f50(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58b6e80) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &debugFlagsTable = debugFlagsNames058b6e90();
        if (debugFlagsTable.size() == 0)
            debugFlagsTable.set(Name("ReportTransitAvailableStates"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &debugFlagsTable, Name("debugFlags", false), 0x28);
        fields.push(field);
        field.set(0xc, 0x10000, Name("states", false), animationStateName(), 0x30);
        fields.push(field);
        field.set(0xc, 0x20004, Name("defaultState", false), animationStateName(), 0x48);
        fields.push(field);
        field.set(0xc, 0x10004, Name("endStates", false), animationStateName(), 0x50);
        fields.push(field);
        field.set(0x4, 0x0, Name("stateConditionDistanceBoost", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x4, 0x0, Name("linkConditionDistanceBoost", false), noTypeName(), 0x6c);
        fields.push(field);
        fields.lock.unlock();
        D_58b6e80 = FUN_00cbb0e0(D_5945a38, animationStateMachineName(), bhvNodeName().index, 0x70,
                                 &fields, flags, create ? create : FUN_00bf7d70,
                                 destroy ? destroy : FUN_00bf7f40, 0, 0);
    }
    D_16dc090 = saved;
}
