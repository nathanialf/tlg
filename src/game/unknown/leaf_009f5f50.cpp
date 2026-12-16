/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c72e0.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_009f5dd0.cpp, leaf_009f5f40.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_009f5dd0(void *, const Name &name);
void FUN_009f5f40(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of AutoDisablePhysicsExt */
extern Type00503fb0 *D_5823928; /* derived name */

/* derived names: guarded name statics (0x58239a8 (guard 0x58239a0), 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's destructor 0x1331800 */
inline const Name &autoDisablePhysicsExtName() /* derived name */
{
    static Name D_58239a8("AutoDisablePhysicsExt", false);
    return D_58239a8;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the named values of "mode", "condition": guarded static tables (0x5823940, guard 0x5823938, vtable 0x16c73f0; 0x5823978, guard 0x5823970, vtable 0x16c72e0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c73f0 &modeNames05823940() /* derived name */
{
    static Object016c73f0 D_5823940;
    return D_5823940;
}

inline Object016c72e0 &conditionNames05823978() /* derived name */
{
    static Object016c72e0 D_5823978;
    return D_5823978;
}

/* derived names: the registration of the class "AutoDisablePhysicsExt" under "EntityExt" (0x48 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "mode" at +0x34 (kind 0x0, on the table modeNames); "condition" at +0x38 (kind 0x0, on the table
 * conditionNames); then the registry's entry (0x9f67df) */
// NONMATCHING: module only: 544/553 in the wide mini with leaf_00d0c810.cpp, leaf_0134b170.cpp
// and leaf_0134a310.cpp, 2610 bytes as the base: the family's post-RA residual (the record's
// names zero store after `mov r13d, 1`)
void FUN_009f5f50(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_5823928) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c73f0 &modeTable = modeNames05823940();
        if (modeTable.size() == 0) {
            modeTable.add(Name("NoAction"), 0);
            modeTable.add(Name("DisconnectIfNotInSight"), 1);
            modeTable.add(Name("RemovePhysics"), 2);
        }
        field.setNamed(0x0, 0x0, &modeTable, Name("mode", false), 0x34);
        fields.push(field);
        Object016c72e0 &conditionTable = conditionNames05823978();
        if (conditionTable.size() == 0) {
            conditionTable.add(Name("LowVelocity"), 0);
            conditionTable.add(Name("Sleep"), 1);
        }
        field.setNamed(0x0, 0x0, &conditionTable, Name("condition", false), 0x38);
        fields.push(field);
        fields.lock.unlock();
        D_5823928 = FUN_00cbb0e0(D_5945a38, autoDisablePhysicsExtName(), entityExtName().index,
                                 0x48, &fields, flags, create ? create : FUN_009f5dd0,
                                 destroy ? destroy : FUN_009f5f40, 0, 0);
    }
    D_16dc090 = saved;
}
