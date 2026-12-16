/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c74e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00ce96b0.cpp, leaf_00ce9800.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00ce96b0(void *, const Name &name);
void FUN_00ce9800(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PhysicsAttribute */
extern Type00503fb0 *D_5946570; /* derived name */

/* derived names: tables defined elsewhere (func_00ce2e60.cpp) */
extern Object016c7020 D_59460d0;

/* derived names: guarded name statics (0x59465d0 (guard 0x59465c8), 0x57c9dc8 (guard 0x57c9dc0), 0x59465e0 (guard 0x59465d8)), each registered with Name's destructor 0x1331800 */
inline const Name &physicsMaterialName() /* derived name */
{
    static Name D_59465d0("PhysicsMaterial", false);
    return D_59465d0;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &physicsAttributeName() /* derived name */
{
    static Name D_59465e0("PhysicsAttribute", false);
    return D_59465e0;
}

/* derived names: the named values of "selfOp": guarded static tables (0x5946588, guard 0x5946580, vtable 0x16c74e0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c74e0 &selfOpNames05946588() /* derived name */
{
    static Object016c74e0 D_5946588;
    return D_5946588;
}

/* derived names: the registration of the class "PhysicsAttribute" under "Object" (0x48 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "material" at +0x28 (kind 0xc, flags 0x4); "selfFilter" at +0x30 (kind 0x1, on the table
 * D_59460d0); "selfOp" at +0x34 (kind 0x0, on the table selfOpNames); "targetFilter" at +0x38 (kind
 * 0x1, on the table D_59460d0); "targetOp" at +0x3c (kind 0x0, on the table selfOpNames); "value"
 * at +0x40 (kind 0x0); then the registry's entry (0xcea57e) */
// NONMATCHING: module only: 802/805 in the wide mini with leaf_00d0c810.cpp and
// leaf_0134c9e0.cpp, 3858 bytes as the base: the family's post-RA residual (the record's names
// zero store after `mov r13d, 1`)
void FUN_00ce9810(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5946570) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c74e0 &selfOpTable = selfOpNames05946588();
        if (selfOpTable.size() == 0) {
            selfOpTable.add(Name("Or"), 0);
            selfOpTable.add(Name("And"), 1);
            selfOpTable.add(Name("Xor"), 2);
            selfOpTable.add(Name("Clear"), 3);
            selfOpTable.add(Name("Replace"), 4);
        }
        field.set(0xc, 0x4, Name("material", false), physicsMaterialName(), 0x28);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("selfFilter", false), 0x30);
        fields.push(field);
        field.setNamed(0x0, 0x0, &selfOpTable, Name("selfOp", false), 0x34);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("targetFilter", false), 0x38);
        fields.push(field);
        field.setNamed(0x0, 0x0, &selfOpTable, Name("targetOp", false), 0x3c);
        fields.push(field);
        field.set(0x0, 0x0, Name("value", false), noTypeName(), 0x40);
        fields.push(field);
        fields.lock.unlock();
        D_5946570 = FUN_00cbb0e0(D_5945a38, physicsAttributeName(), D_5949950[0].index, 0x48,
                                 &fields, flags, create ? create : FUN_00ce96b0,
                                 destroy ? destroy : FUN_00ce9800, 0, 2);
    }
    D_16dc090 = saved;
}
