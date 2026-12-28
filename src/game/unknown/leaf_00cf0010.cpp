/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00cefe40.cpp, leaf_00cf0000.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00cefe40(void *, const Name &name);
void FUN_00cf0000(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, RecordList002033c0 *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of RBSnoopExt */
extern Type00503fb0 *D_5946918; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57cd9e0 (guard 0x57cd9d8), 0x5946a50 (guard 0x5946a48), 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &rigidBodyExtName() /* derived name */
{
    static Name D_57cd9e0("RigidBodyExt", false);
    return D_57cd9e0;
}

inline const Name &rbSnoopExtName() /* derived name */
{
    static Name D_5946a50("RBSnoopExt", false);
    return D_5946a50;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the named bits of "flags": a guarded static table
 * (0x5946928, guard 0x5946920, vtable 0x16c7020; registered with its destructor through __cxa_atexit) */
inline Object016c7020 &flagsNames05946928() /* derived name */
{
    static Object016c7020 D_5946928;
    return D_5946928;
}

/* derived names: the registration of the class "RBSnoopExt" under "EntityExt" (0x68 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "enable" at +0x48 (kind 0); "flags" at +0x4c (kind 1, the table, filled ahead of the first field, 0xcf026a); "rigidBodies" at +0x50 (kind 0xc, flags 0x10000, of "RigidBodyExt"); then the registry's entry (0xcf0ac1) */
void FUN_00cf0010(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5946918) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagNames = flagsNames05946928();
        if (flagNames.size() == 0) {
            flagNames.set(Name("SimulationSuspendCurrentFrame"), 0, 0, 0);
            flagNames.set(Name("SimulationResumeCurrentFrame"), 1, 0, 0);
            flagNames.set(Name("SimulationSuspend"), 2, 0, 0);
            flagNames.set(Name("SimulationResume"), 3, 0, 0);
            flagNames.set(Name("Active"), 4, 0, 0);
            flagNames.set(Name("Deactive"), 5, 0, 0);
        }
        field.set(0x0, 0x0, Name("enable", false), noTypeName(), 0x48);
        fields.push(field);
        field.setNamed(0x1, 0x0, &flagNames, Name("flags", false), 0x4c);
        fields.push(field);
        field.set(0xc, 0x10000, Name("rigidBodies", false), rigidBodyExtName(), 0x50);
        fields.push(field);
        fields.lock.unlock();
        D_5946918 =
            FUN_00cbb0e0(D_5945a38, rbSnoopExtName(), entityExtName().index, 0x68, &fields, flags,
                         create ? create : FUN_00cefe40, destroy ? destroy : FUN_00cf0000, 0, 0);
    }
    D_16dc090 = saved;
}
