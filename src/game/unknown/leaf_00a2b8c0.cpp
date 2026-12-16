/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object016cac28.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creators and the deleters the registrations hand the registry
 * (leaf_00a29d60.cpp, leaf_00a29d70.cpp, leaf_00a29d80.cpp, leaf_00a29f20.cpp, leaf_00a29f30.cpp,
 * leaf_00a2a0e0.cpp, leaf_00a2a0f0.cpp, leaf_00a2a280.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00a29d60(void *, const Name &name);
void FUN_00a29d70(Object00cb65f0 *object);
Object016b9108 *FUN_00a29d80(void *, const Name &name);
void FUN_00a29f20(Object00cb65f0 *object);
Object016b9108 *FUN_00a29f30(void *, const Name &name);
void FUN_00a2a0e0(Object00cb65f0 *object);
Object016b9108 *FUN_00a2a0f0(void *, const Name &name);
void FUN_00a2a280(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered types of ConditionBase, ConditionObj, ConditionExpr, ConditionEvaluator */
extern Type00503fb0 *D_5827310; /* derived name */
extern Type00503fb0 *D_5827318; /* derived name */
extern Type00503fb0 *D_5827320; /* derived name */
extern Type00503fb0 *D_5827328; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x581d9f8 (guard 0x581d9f0),
 * 0x58274c0 (guard 0x58274b8), 0x5827510 (guard 0x5827508), 0x5827648 (guard 0x5827640), 0x57ca3b8
 * (guard 0x57ca3b0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &conditionBaseName() /* derived name */
{
    static Name D_581d9f8("ConditionBase", false);
    return D_581d9f8;
}

inline const Name &conditionObjName() /* derived name */
{
    static Name D_58274c0("ConditionObj", false);
    return D_58274c0;
}

inline const Name &conditionExprName() /* derived name */
{
    static Name D_5827510("ConditionExpr", false);
    return D_5827510;
}

inline const Name &conditionEvaluatorName() /* derived name */
{
    static Name D_5827648("ConditionEvaluator", false);
    return D_5827648;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the named values of "flags": guarded static tables (0x5827338, guard 0x5827330,
 * vtable 0x16c7020; each registered with its destructor through __cxa_atexit) */
inline Object016c7020 &flagsNames05827338() /* derived name */
{
    static Object016c7020 D_5827338;
    return D_5827338;
}

/* derived names: the named values of "query": guarded static tables (0x5827460, guard 0x5827458,
 * vtable 0x16cac28; each registered with its destructor through __cxa_atexit) */
inline Object016cac28 &queryNames05827460() /* derived name */
{
    static Object016cac28 D_5827460;
    return D_5827460;
}

/* derived names: the named values of "operator": guarded static tables (0x58274d0, guard 0x58274c8,
 * vtable 0x16c73a8; each registered with its destructor through __cxa_atexit) */
inline Object016c73a8 &operatorNames058274d0() /* derived name */
{
    static Object016c73a8 D_58274d0;
    return D_58274d0;
}

/* derived names: the named values of "flags": guarded static tables (0x5827520, guard 0x5827518,
 * vtable 0x16c7020; each registered with its destructor through __cxa_atexit) */
inline Object016c7020 &flagsNames05827520() /* derived name */
{
    static Object016c7020 D_5827520;
    return D_5827520;
}

/* derived names: the registration of the class "ConditionBase" under "Object" (0x50 bytes), once,
 * on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "value" at +0x48 (kind 0x0, flags 0x3); "flags" at +0x28 (kind 0x1), on the table
 * flagsNames05827338; "tag" at +0x24 (kind 0xa); "onDelay" at +0x34 (kind 0x4); "offDelay" at +0x38
 * (kind 0x4); then the registry's entry (0xa2c54b) */
inline void registerConditionBase()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5827310) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x3, Name("value", false), noTypeName(), 0x48);
        fields.push(field);
        Object016c7020 &flagsTable = flagsNames05827338();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Negate"), 0, 0, 0);
            flagsTable.set(Name("Suspend"), 1, 0, 0);
            flagsTable.set(Name("PostEvent"), 2, 0, 0);
            flagsTable.set(Name("DebugDump"), 3, 0, 0);
            flagsTable.set(Name("AutoDelete"), 4, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x28);
        fields.push(field);
        field.set(0xa, 0x0, Name("tag", false), noTypeName(), 0x24);
        fields.push(field);
        field.set(0x4, 0x0, Name("onDelay", false), noTypeName(), 0x34);
        fields.push(field);
        field.set(0x4, 0x0, Name("offDelay", false), noTypeName(), 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_5827310 = FUN_00cbb0e0(D_5945a38, conditionBaseName(), D_5949950[0].index, 0x50, &fields,
                                 0x100, FUN_00a29d60, FUN_00a29d70, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "ConditionObj" under "ConditionBase" (0x70 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "input" at +0x50 (kind 0xa); "query" at +0x54 (kind 0x0), on the table
 * queryNames05827460; "compareStr" at +0x58 (kind 0xa); "compareNum" at +0x5c (kind 0x4);
 * "rangeMax" at +0x60 (kind 0x4); "resolvedInput" at +0x68 (kind 0xa, flags 0x3); then the
 * registry's entry (0xa2d6c4) */
inline void registerConditionObj()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5827318) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016cac28 &queryTable = queryNames05827460();
        if (queryTable.size() == 0) {
            queryTable.add(Name("*"), 0);
            queryTable.add(Name("[]"), 1);
            queryTable.add(Name("=="), 2);
            queryTable.add(Name("!="), 3);
            queryTable.add(Name(">"), 4);
            queryTable.add(Name(">="), 5);
            queryTable.add(Name("<"), 6);
            queryTable.add(Name("<="), 7);
        }
        field.set(0xa, 0x0, Name("input", false), noTypeName(), 0x50);
        fields.push(field);
        field.setNamed(0x0, 0x0, &queryTable, Name("query", false), 0x54);
        fields.push(field);
        field.set(0xa, 0x0, Name("compareStr", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x4, 0x0, Name("compareNum", false), noTypeName(), 0x5c);
        fields.push(field);
        field.set(0x4, 0x0, Name("rangeMax", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0xa, 0x3, Name("resolvedInput", false), noTypeName(), 0x68);
        fields.push(field);
        fields.lock.unlock();
        D_5827318 = FUN_00cbb0e0(D_5945a38, conditionObjName(), conditionBaseName().index, 0x70,
                                 &fields, 0x100, FUN_00a29d80, FUN_00a29f20, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "ConditionExpr" under "ConditionBase" (0x70 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "operator" at +0x68 (kind 0x0), on the table operatorNames058274d0; "conditions" at
 * +0x50 (kind 0xc, flags 0x10000); then the registry's entry (0xa2dfda) */
inline void registerConditionExpr()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5827320) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c73a8 &operatorTable = operatorNames058274d0();
        if (operatorTable.size() == 0) {
            operatorTable.add(Name("All_True"), 0);
            operatorTable.add(Name("Any_True"), 1);
            operatorTable.add(Name("All_False"), 2);
            operatorTable.add(Name("Any_False"), 3);
        }
        field.setNamed(0x0, 0x0, &operatorTable, Name("operator", false), 0x68);
        fields.push(field);
        field.set(0xc, 0x10000, Name("conditions", false), conditionBaseName(), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_5827320 = FUN_00cbb0e0(D_5945a38, conditionExprName(), conditionBaseName().index, 0x70,
                                 &fields, 0x100, FUN_00a29f30, FUN_00a2a0e0, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived names: the registration of the class "ConditionEvaluator" under "EntityExt" (0x58 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line, as
 * FUN_00d457d0): its fields, each set on one record and appended to a locked local array under the
 * array's lock: "flags" at +0x50 (kind 0x1), on the table flagsNames05827520; "expressions" at
 * +0x38 (kind 0xc, flags 0x10000); then the registry's entry (0xa2e789) */
inline void registerConditionEvaluator()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5827328) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames05827520();
        if (flagsTable.size() == 0)
            flagsTable.set(Name("Suspend"), 0, 0, 0);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x50);
        fields.push(field);
        field.set(0xc, 0x10000, Name("expressions", false), conditionBaseName(), 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_5827328 = FUN_00cbb0e0(D_5945a38, conditionEvaluatorName(), entityExtName().index, 0x58,
                                 &fields, 0x100, FUN_00a2a0f0, FUN_00a2a280, 0, 0);
    }
    D_16dc090 = saved;
}

// NONMATCHING: 2587/2592 in the wide mini (r80/run80.sh, after D115): the first registration's
// creators loaded into rsi/rax in another order (0xa2c501): the base puts both through rax after
// the name's lea, this build leas the creator into rsi first (as leaf_0081bb10.cpp).
/* derived name: the registrations of "ConditionBase" and "ConditionObj" and "ConditionExpr" and "ConditionEvaluator", in this order */
void FUN_00a2b8c0()
{
    registerConditionBase();
    registerConditionObj();
    registerConditionExpr();
    registerConditionEvaluator();
}
