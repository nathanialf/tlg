/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_009f4890.cpp, leaf_009f4a00.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_009f4890(void *, const Name &name);
void FUN_009f4a00(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of AttachBodyExt */
extern Type00503fb0 *D_58237e8; /* derived name */

/* derived names: guarded name statics (0x57cd9e0 (guard 0x57cd9d8), 0x5823920 (guard 0x5823918),
 * 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's destructor 0x1331800 */
inline const Name &rigidBodyExtName() /* derived name */
{
    static Name D_57cd9e0("RigidBodyExt", false);
    return D_57cd9e0;
}

inline const Name &attachBodyExtName() /* derived name */
{
    static Name D_5823920("AttachBodyExt", false);
    return D_5823920;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the named bits of "flag": a guarded static slot table
 * (0x58237f8, guard 0x58237f0, vtable 0x16c7020; its destructor 0x1331ee0
 * registered with __cxa_atexit) */
inline Object016c7020 &flagsNames058237f8() /* derived name */
{
    static Object016c7020 D_58237f8;
    return D_58237f8;
}

/* derived names: the registration of the class "AttachBodyExt" under "EntityExt" (0x48 bytes),
 * once, on the heap of the table's third owner (the thread's heap switched and put back in line,
 * as FUN_00d457d0): its fields, each set on one record and appended to a locked local array under
 * the array's lock: "flag" at +0x34 (kind 1, the table, filled first when it is empty: 0x9f4c6a,
 * "Disable" bit 0 and "DelayAnimPostPhysicsPush" bit 1); "attachTo" at +0x38 (kind 0xc, flags 4,
 * of "RigidBodyExt"); then the registry's entry (0x9f5147) */
// NONMATCHING: module only: 472/486 in the wide mini with leaf_00d0c810.cpp, 2258 bytes as the
// base: the family's post-RA residual (the record's names zero store after `mov r13d, 1`)
void FUN_009f4a10(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_58237e8) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagNames = flagsNames058237f8();
        if (flagNames.size() == 0) {
            flagNames.set(Name("Disable"), 0, 0, 0);
            flagNames.set(Name("DelayAnimPostPhysicsPush"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagNames, Name("flag", false), 0x34);
        fields.push(field);
        field.set(0xc, 0x4, Name("attachTo", false), rigidBodyExtName(), 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_58237e8 = FUN_00cbb0e0(D_5945a38, attachBodyExtName(), entityExtName().index, 0x48,
                                 &fields, flags, create ? create : FUN_009f4890,
                                 destroy ? destroy : FUN_009f4a00, 0, 0);
    }
    D_16dc090 = saved;
}
