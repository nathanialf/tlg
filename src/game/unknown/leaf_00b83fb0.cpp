/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b6fa0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c73f0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00b83d50.cpp, leaf_00b83fa0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00b83d50(void *, const Name &name);
void FUN_00b83fa0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of PoseSnapshot */
extern Type00503fb0 *D_5835f08; /* derived name */

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x5835f68 (guard 0x5835f60)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &poseSnapshotName() /* derived name */
{
    static Name D_5835f68("PoseSnapshot", false);
    return D_5835f68;
}

/* derived names: the named values of "mode": guarded static tables (0x5835f30, guard 0x5835f28, vtable 0x16c73f0; each registered
 * with its destructor through __cxa_atexit) */
inline Object016c73f0 &modeNames05835f30() /* derived name */
{
    static Object016c73f0 D_5835f30;
    return D_5835f30;
}

/* derived names: the registration of the class "PoseSnapshot" under "Object" (0x198 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "snapshotName" at +0x28 (kind 0xa); "mode" at +0x24 (kind 0x0, on the table modeNames05835f30);
 * "nodeList" at +0x30 (kind 0xa, flags 0x10015); "posList" at +0x48 (kind 0x7, flags 0x10015);
 * "rotList" at +0x60 (kind 0x7, flags 0x10035); then the registry's entry (0xb84b61) */
void FUN_00b83fb0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5835f08) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0x0, Name("snapshotName", false), noTypeName(), 0x28);
        fields.push(field);
        Object016c73f0 &modeTable = modeNames05835f30();
        if (modeTable.size() == 0) {
            modeTable.add(Name("DynamicAndSleeping"), 0);
            modeTable.add(Name("Kinematic"), 1);
            modeTable.add(Name("Static"), 2);
        }
        field.setNamed(0x0, 0x0, &modeTable, Name("mode", false), 0x24);
        fields.push(field);
        field.set(0xa, 0x10015, Name("nodeList", false), noTypeName(), 0x30);
        fields.push(field);
        field.set(0x7, 0x10015, Name("posList", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0x7, 0x10035, Name("rotList", false), noTypeName(), 0x60);
        fields.push(field);
        fields.lock.unlock();
        D_5835f08 = FUN_00cbb0e0(D_5945a38, poseSnapshotName(), D_5949950[0].index, 0x198, &fields,
                                 flags, create ? create : FUN_00b83d50,
                                 destroy ? destroy : FUN_00b83fa0, &D_17ac740, 2);
    }
    D_16dc090 = saved;
}
