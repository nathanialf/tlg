/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_002a63d0.cpp, leaf_002a65e0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_002a63d0(void *, const Name &name);
void FUN_002a65e0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, RecordList002033c0 *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of Ai2FloorHeightGridExt */
extern Type00503fb0 *D_57cb0d0;

/* the named values of the two raycast filters: "Character", "World",
 * "Raycast" and the others func_001bd010.cpp sets */
extern Object016c7020 D_59460d0;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x57cb128 (guard 0x57cb120), 0x57ca3b8 (guard 0x57ca3b0)), each registered with
 * Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &ai2FloorHeightGridExtName() /* derived name */
{
    static Name D_57cb128("Ai2FloorHeightGridExt", false);
    return D_57cb128;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the registration of the class "Ai2FloorHeightGridExt" under
 * "EntityExt" (0xb0 bytes), once, on the heap of the table's third owner (the
 * thread's heap switched and put back in line, as FUN_00e8efc0): its ten
 * fields, each set on one record and appended to a locked local array under
 * the array's lock; the two raycast filters take their values from the table
 * at 0x59460d0. */
void FUN_002a65f0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57cb0d0) {
        RecordList002033c0 fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x4, 0x0, Name("gridSize", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x1, 0x0, Name("gridCountZ", false), noTypeName(), 0x64);
        fields.push(field);
        field.set(0x1, 0x0, Name("gridCountX", false), noTypeName(), 0x68);
        fields.push(field);
        field.set(0x0, 0x0, Name("isRequest", false), noTypeName(), 0x6c);
        fields.push(field);
        field.set(0x0, 0x0, Name("isReady", false), noTypeName(), 0x70);
        fields.push(field);
        field.set(0x1, 0x0, Name("rayCastLimit", false), noTypeName(), 0x90);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("raycastFilterPhase1", false), 0x94);
        fields.push(field);
        field.setNamed(0x1, 0x0, &D_59460d0, Name("raycastFilterPhase2", false), 0x98);
        fields.push(field);
        field.set(0x4, 0x0, Name("raycastOffsetPhase1", false), noTypeName(), 0x9c);
        fields.push(field);
        field.set(0x4, 0x0, Name("raycastOffsetPhase2", false), noTypeName(), 0xa0);
        fields.push(field);
        fields.lock.unlock();
        D_57cb0d0 = FUN_00cbb0e0(D_5945a38, ai2FloorHeightGridExtName(), entityExtName().index,
                                 0xb0, &fields, flags, create ? create : FUN_002a63d0,
                                 destroy ? destroy : FUN_002a65e0, 0, 0);
    }
    D_16dc090 = saved;
}
