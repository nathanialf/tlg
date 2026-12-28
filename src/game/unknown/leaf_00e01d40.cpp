/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00e01bb0.cpp, leaf_00e01d30.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00e01bb0(void *, const Name &name);
void FUN_00e01d30(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, RecordList002033c0 *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of AnimationCondExpr */
extern Type00503fb0 *D_598c818; /* derived name */

/* derived names: guarded name statics (0x57fc330 (guard 0x57fc328), 0x598c988 (guard 0x598c980)), each registered with Name's destructor 0x1331800 */
inline const Name &animationCondNodeName() /* derived name */
{
    static Name D_57fc330("AnimationCondNode", false);
    return D_57fc330;
}

inline const Name &animationCondExprName() /* derived name */
{
    static Name D_598c988("AnimationCondExpr", false);
    return D_598c988;
}

/* derived names: the named values of "operator": a guarded static table
 * (0x598c830, guard 0x598c828, vtable 0x16c72e0; registered with its destructor through __cxa_atexit) */
inline Object016c72e0 &operatorNames0598c830() /* derived name */
{
    static Object016c72e0 D_598c830;
    return D_598c830;
}

/* derived names: the named bits of "flags": a guarded static table
 * (0x598c860, guard 0x598c858, vtable 0x16c7020; registered with its destructor through __cxa_atexit) */
inline Object016c7020 &flagsNames0598c860() /* derived name */
{
    static Object016c7020 D_598c860;
    return D_598c860;
}

/* derived names: the registration of the class "AnimationCondExpr" under "AnimationCondNode" (0x48 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "operator" at +0x40 (kind 0, the first table); "conditions" at +0x28 (kind 0xc, flags 0x10000, of "AnimationCondNode"); "flags" at +0x44 (kind 1, the second table, filled behind the second field, 0xe023de); then the registry's entry (0xe026ac) */
// NONMATCHING: 2818 bytes for 2818 (round 2936F, a mini): the creator is kept on the stack and the deleter's
// store ordered the other way at the entry, as in the rows FUN_00cd2de0 and FUN_00ced910 in the same mini;
// not compared in the whole module
void FUN_00e01d40(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598c818) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c72e0 &operatorTable = operatorNames0598c830();
        if (operatorTable.size() == 0) {
            operatorTable.add(Name("And"), 0);
            operatorTable.add(Name("Or"), 1);
        }
        field.setNamed(0x0, 0x0, &operatorTable, Name("operator", false), 0x40);
        fields.push(field);
        field.set(0xc, 0x10000, Name("conditions", false), animationCondNodeName(), 0x28);
        fields.push(field);
        Object016c7020 &flagNames = flagsNames0598c860();
        if (flagNames.size() == 0) {
            flagNames.set(Name("Negate"), 0, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagNames, Name("flags", false), 0x44);
        fields.push(field);
        fields.lock.unlock();
        D_598c818 = FUN_00cbb0e0(D_5945a38, animationCondExprName(), animationCondNodeName().index,
                                 0x48, &fields, flags, create ? create : FUN_00e01bb0,
                                 destroy ? destroy : FUN_00e01d30, 0, 0);
    }
    D_16dc090 = saved;
}
