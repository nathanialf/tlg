/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73a8.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00b77360.cpp, leaf_00b774d0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00b77360(void *, const Name &name);
void FUN_00b774d0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of CopyTransformExt */
extern Type00503fb0 *D_5835768; /* derived name */

/* derived names: guarded name statics (0x57ca868 (guard 0x57ca860), 0x5835a18 (guard 0x5835a10), 0x58358a0 (guard 0x5835898)), each registered with Name's destructor 0x1331800 */
inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &copyTransformExtName() /* derived name */
{
    static Name D_5835a18("CopyTransformExt", false);
    return D_5835a18;
}

inline const Name &postPhysicsPushExtName() /* derived name */
{
    static Name D_58358a0("PostPhysicsPushExt", false);
    return D_58358a0;
}

/* derived names: the named values of "mode", "flag": guarded static tables (0x58358b0, guard 0x58358a8, vtable 0x16c73a8; 0x58358f0, guard 0x58358e8, vtable 0x16c7020; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c73a8 &modeNames058358b0() /* derived name */
{
    static Object016c73a8 D_58358b0;
    return D_58358b0;
}

inline Object016c7020 &flagNames058358f0() /* derived name */
{
    static Object016c7020 D_58358f0;
    return D_58358f0;
}

/* derived names: the registration of the class "CopyTransformExt" under "PostPhysicsPushExt" (0x80 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "mode" at +0x6c (kind 0x0, on the table modeNames); "flag" at +0x68 (kind 0x1, on the table
 * flagNames); "copyFrom" at +0x70 (kind 0xc, flags 0x4); then the registry's entry (0xb77ffc) */
// NONMATCHING: module only: 251/685 in the wide mini with leaf_00d0c810.cpp and leaf_0134ae30.cpp, 3202 bytes for the base's 3250: the
// three-set reload of the three-field registrations (the record's old name indices read again
// after the lock inc at the first two sets: leaf_00ced910.cpp) and the family's post-RA residual
void FUN_00b774e0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5835768) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c73a8 &modeTable = modeNames058358b0();
        if (modeTable.size() == 0) {
            modeTable.add(Name("Disable"), 0);
            modeTable.add(Name("Local"), 1);
            modeTable.add(Name("World"), 2);
            modeTable.add(Name("WorldPosition"), 3);
        }
        field.setNamed(0x0, 0x0, &modeTable, Name("mode", false), 0x6c);
        fields.push(field);
        Object016c7020 &flagTable = flagNames058358f0();
        if (flagTable.size() == 0) {
            flagTable.set(Name("DelayAnimPostPhysicsPush"), 0, 0, 0);
            flagTable.set(Name("ActivateOnPushDisabled"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagTable, Name("flag", false), 0x68);
        fields.push(field);
        field.set(0xc, 0x4, Name("copyFrom", false), entityName(), 0x70);
        fields.push(field);
        fields.lock.unlock();
        D_5835768 = FUN_00cbb0e0(D_5945a38, copyTransformExtName(), postPhysicsPushExtName().index,
                                 0x80, &fields, flags, create ? create : FUN_00b77360,
                                 destroy ? destroy : FUN_00b774d0, 0, 0);
    }
    D_16dc090 = saved;
}
