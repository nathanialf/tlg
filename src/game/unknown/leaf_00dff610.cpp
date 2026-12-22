/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016cac28.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00dff490.cpp, leaf_00dff600.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00dff490(void *, const Name &name);
void FUN_00dff600(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of AnimationCondition */
extern Type00503fb0 *D_598c670; /* derived name */

/* derived names: guarded name statics (0x58b65d8 (guard 0x58b65d0), 0x57c9dc8 (guard 0x57c9dc0), 0x598c808 (guard 0x598c800), 0x57fc330 (guard 0x57fc328)), each registered with Name's destructor 0x1331800 */
inline const Name &animationInputName() /* derived name */
{
    static Name D_58b65d8("AnimationInput", false);
    return D_58b65d8;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &animationConditionName() /* derived name */
{
    static Name D_598c808("AnimationCondition", false);
    return D_598c808;
}

inline const Name &animationCondNodeName() /* derived name */
{
    static Name D_57fc330("AnimationCondNode", false);
    return D_57fc330;
}

/* derived names: the named values of "query", "flags": guarded static tables (0x598c680, guard 0x598c678, vtable 0x16cac28; 0x598c6e0, guard 0x598c6d8, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016cac28 &queryNames0598c680() /* derived name */
{
    static Object016cac28 D_598c680;
    return D_598c680;
}

inline Object016c7020 &flagsNames0598c6e0() /* derived name */
{
    static Object016c7020 D_598c6e0;
    return D_598c6e0;
}

/* derived names: the registration of the class "AnimationCondition" under "AnimationCondNode" (0x78 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "input" at +0x28 (kind 0xc, flags 0x20004); "query" at +0x30 (kind 0x0, on the table queryNames);
 * "flags" at +0x34 (kind 0x1, on the table flagsNames); "string" at +0x38 (kind 0xa); "s32min" at
 * +0x40 (kind 0x0); "s32max" at +0x44 (kind 0x0); "u32min" at +0x48 (kind 0x1); "u32max" at +0x4c
 * (kind 0x1); "s64min" at +0x50 (kind 0x2); "s64max" at +0x58 (kind 0x2); "u64min" at +0x60 (kind
 * 0x3); "u64max" at +0x68 (kind 0x3); "fmin" at +0x70 (kind 0x4); "fmax" at +0x74 (kind 0x4); then
 * the registry's entry (0xe01384) */
void FUN_00dff610(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598c670) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016cac28 &queryTable = queryNames0598c680();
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
        Object016c7020 &flagsTable = flagsNames0598c6e0();
        if (flagsTable.size() == 0)
            flagsTable.set(Name("Negate"), 0, 0, 0);
        field.set(0xc, 0x20004, Name("input", false), animationInputName(), 0x28);
        fields.push(field);
        field.setNamed(0x0, 0x0, &queryTable, Name("query", false), 0x30);
        fields.push(field);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x34);
        fields.push(field);
        field.set(0xa, 0x0, Name("string", false), noTypeName(), 0x38);
        fields.push(field);
        field.set(0x0, 0x0, Name("s32min", false), noTypeName(), 0x40);
        fields.push(field);
        field.set(0x0, 0x0, Name("s32max", false), noTypeName(), 0x44);
        fields.push(field);
        field.set(0x1, 0x0, Name("u32min", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x1, 0x0, Name("u32max", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x2, 0x0, Name("s64min", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0x2, 0x0, Name("s64max", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x3, 0x0, Name("u64min", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x3, 0x0, Name("u64max", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x4, 0x0, Name("fmin", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x4, 0x0, Name("fmax", false), noTypeName(), 0x74);
        fields.push(field);
        fields.lock.unlock();
        D_598c670 = FUN_00cbb0e0(D_5945a38, animationConditionName(), animationCondNodeName().index,
                                 0x78, &fields, flags, create ? create : FUN_00dff490,
                                 destroy ? destroy : FUN_00dff600, 0, 0);
    }
    D_16dc090 = saved;
}
