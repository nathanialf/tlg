/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00b87da0.cpp, leaf_00b87f00.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00b87da0(void *, const Name &name);
void FUN_00b87f00(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of SnapshotMember */
extern Type00503fb0 *D_5835f20;

/* derived names: the class's name, its parent's (as func_00a06650.cpp's),
 * and the empty name a field of no registered type names as its type:
 * guarded statics (0x5835fa8, guard 0x5835fa0; 0x57ca3b8, guard 0x57ca3b0;
 * 0x57c9dc8, guard 0x57c9dc0), each registered with Name's destructor
 * 0x1331800 */
static const Name &snapshotMemberName() /* derived name */
{
    static Name D_5835fa8("SnapshotMember", false);
    return D_5835fa8;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

/* derived names: the registration of the class "SnapshotMember" under
 * "EntityExt" (0x38 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its
 * one field, the name "nodeName" at +0x34, appended to a locked local array
 * under the array's lock, then the registry's entry (0xb88359) */
void FUN_00b87f10(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_5835f20) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xa, 0, Name("nodeName", false), noTypeName(), 0x34);
        fields.push(field);
        fields.lock.unlock();
        D_5835f20 = FUN_00cbb0e0(D_5945a38, snapshotMemberName(), entityExtName().index, 0x38,
                                 &fields, flags, create ? create : FUN_00b87da0,
                                 destroy ? destroy : FUN_00b87f00, 0, 0);
    }
    D_16dc090 = saved;
}
