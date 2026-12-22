/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016cb078.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00bfe140.cpp, leaf_00bfe290.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00bfe140(void *, const Name &name);
void FUN_00bfe290(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of CurveObjectExt */
extern Type00503fb0 *D_58b70f8; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x58b70a0 (guard 0x58b7098), 0x58b7280 (guard 0x58b7278), 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &curveDataName() /* derived name */
{
    static Name D_58b70a0("CurveData", false);
    return D_58b70a0;
}

inline const Name &curveObjectExtName() /* derived name */
{
    static Name D_58b7280("CurveObjectExt", false);
    return D_58b7280;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the named values of "flags", "command": guarded static tables (0x58b7158, guard 0x58b7150, vtable 0x16c7020; 0x58b7108, guard 0x58b7100, vtable 0x16cb078; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c7020 &flagsNames058b7158() /* derived name */
{
    static Object016c7020 D_58b7158;
    return D_58b7158;
}

inline Object016cb078 &commandNames058b7108() /* derived name */
{
    static Object016cb078 D_58b7108;
    return D_58b7108;
}

/* derived names: the registration of the class "CurveObjectExt" under "EntityExt" (0x70 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "tag" at +0x6c (kind 0xa); "data" at +0x48 (kind 0xc, third word 1); "target" at +0x50 (kind
 * 0xc); "property" at +0x58 (kind 0xa); "weight" at +0x5c (kind 0x4); "flags" at +0x60 (kind 0x1,
 * on the table flagsNames); "command" at +0x64 (kind 0x0, flags 0x2, on the table commandNames);
 * "time" at +0x68 (kind 0x4, flags 0x2); then the registry's entry (0xbff81d) */
void FUN_00bfe2a0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_58b70f8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016cb078 &commandTable = commandNames058b7108();
        if (commandTable.size() == 0) {
            commandTable.add(Name("None"), 0);
            commandTable.add(Name("Start"), 1);
            commandTable.add(Name("Pause"), 2);
            commandTable.add(Name("Resume"), 3);
            commandTable.add(Name("EndLoop"), 4);
            commandTable.add(Name("Stop"), 5);
        }
        Object016c7020 &flagsTable = flagsNames058b7158();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("AutoStart"), 0, 0, 0);
            flagsTable.set(Name("Loop"), 1, 0, 0);
            flagsTable.set(Name("AutoUpdate"), 2, 0, 0);
            flagsTable.set(Name("Running"), 3, 3, 0);
            flagsTable.set(Name("Looping"), 4, 3, 0);
            flagsTable.set(Name("Finished"), 5, 3, 0);
        }
        field.set(0xa, 0x0, Name("tag", false), noTypeName(), 0x6c);
        fields.push(field);
        field.set(0xc, 0x0, Name("data", false), curveDataName(), 0x48, 1);
        fields.push(field);
        field.set(0xc, 0x0, Name("target", false), D_5949950[0], 0x50);
        fields.push(field);
        field.set(0xa, 0x0, Name("property", false), noTypeName(), 0x58);
        fields.push(field);
        field.set(0x4, 0x0, Name("weight", false), noTypeName(), 0x5c);
        fields.push(field);
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x60);
        fields.push(field);
        field.setNamed(0x0, 0x2, &commandTable, Name("command", false), 0x64);
        fields.push(field);
        field.set(0x4, 0x2, Name("time", false), noTypeName(), 0x68);
        fields.push(field);
        fields.lock.unlock();
        D_58b70f8 = FUN_00cbb0e0(D_5945a38, curveObjectExtName(), entityExtName().index, 0x70,
                                 &fields, flags, create ? create : FUN_00bfe140,
                                 destroy ? destroy : FUN_00bfe290, 0, 0);
    }
    D_16dc090 = saved;
}
