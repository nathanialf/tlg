/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016bac08.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00d7cc70.cpp, leaf_00d7cdc0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00d7cc70(void *, const Name &name);
void FUN_00d7cdc0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of WindEmitter */
extern Type00503fb0 *D_598a068; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x598a318 (guard 0x598a310), 0x598a328 (guard 0x598a320), 0x598a470 (guard 0x598a468), 0x57ca868 (guard 0x57ca860)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &windBreezeName() /* derived name */
{
    static Name D_598a318("WindBreeze", false);
    return D_598a318;
}

inline const Name &windTypeName() /* derived name */
{
    static Name D_598a328("WindType", false);
    return D_598a328;
}

inline const Name &windEmitterName() /* derived name */
{
    static Name D_598a470("WindEmitter", false);
    return D_598a470;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

/* derived names: the named values of "flags": guarded static tables (0x598a348, guard 0x598a340, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &flagsNames0598a348() /* derived name */
{
    static Object016c7020 D_598a348;
    return D_598a348;
}

/* derived names: the registration of the class "WindEmitter" under "Entity" (0x290 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "flags" at +0x238 (kind 0x1, on the table flagsNames); "falloff" at +0x23c (kind 0x4);
 * "windBreeze" at +0x248 (kind 0xc); "windType" at +0x250 (kind 0xc, flags 0x10000); "prio" at
 * +0x244 (kind 0x1); "debugShow" at +0x288 (kind 0x0); then the registry's entry (0xd7db4c) */
void FUN_00d7cdd0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598a068) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames0598a348();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Disabled"), 0, 0, 0);
            flagsTable.set(Name("WindStop"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x238);
        fields.push(field);
        field.set(0x4, 0x0, Name("falloff", false), noTypeName(), 0x23c);
        fields.push(field);
        field.set(0xc, 0x0, Name("windBreeze", false), windBreezeName(), 0x248);
        fields.push(field);
        field.set(0xc, 0x10000, Name("windType", false), windTypeName(), 0x250);
        fields.push(field);
        field.set(0x1, 0x0, Name("prio", false), noTypeName(), 0x244);
        fields.push(field);
        field.set(0x0, 0x0, Name("debugShow", false), noTypeName(), 0x288);
        fields.push(field);
        fields.lock.unlock();
        D_598a068 = FUN_00cbb0e0(D_5945a38, windEmitterName(), entityName().index, 0x290, &fields,
                                 flags, create ? create : FUN_00d7cc70,
                                 destroy ? destroy : FUN_00d7cdc0, &D_57ac8a0, 0);
    }
    D_16dc090 = saved;
}
