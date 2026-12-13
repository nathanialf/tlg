/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_008b2700.cpp, leaf_008b2850.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_008b2700(void *, const Name &name);
void FUN_008b2850(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of BreakableExt */
extern Type00503fb0 *D_581f030; /* derived name */

/* derived names: the object the registration hands the registry as its ninth argument (lea at
 * 0x8b502b): D_17ac678, an 8-byte object: its vptr 0x16afff0 alone (read at 0x17ac678). The words beside
 * it are other objects of the same kind, each its own class by its vptr (0x17ac670: 0x16ae968;
 * 0x17ac680: 0x16b0750; 0x17ac688: 0x16b0930). No other reference in the text; its class is not
 * modelled here, so it is declared and its address passed */
class Object016affe0;
extern Object016affe0 D_17ac678;

/* derived names: guarded name statics (0x57c9dc8 (guard 0x57c9dc0), 0x581f090 (guard 0x581f088), 0x57ca868 (guard 0x57ca860), 0x581f0a0 (guard 0x581f098), 0x581f0b0 (guard 0x581f0a8), 0x57ca3b8 (guard 0x57ca3b0)), each registered with Name's destructor 0x1331800 */
inline const Name &noTypeName() /* derived name */
{
    static Name D_57c9dc8;
    return D_57c9dc8;
}

inline const Name &breakTreeName() /* derived name */
{
    static Name D_581f090("BreakTree", false);
    return D_581f090;
}

inline const Name &entityName() /* derived name */
{
    static Name D_57ca868("Entity", false);
    return D_57ca868;
}

inline const Name &breakEventName() /* derived name */
{
    static Name D_581f0a0("BreakEvent", false);
    return D_581f0a0;
}

inline const Name &breakableExtName() /* derived name */
{
    static Name D_581f0b0("BreakableExt", false);
    return D_581f0b0;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false);
    return D_57ca3b8;
}

/* derived names: the registration of the class "BreakableExt" under "EntityExt" (0x1a0 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "sync_msext" at +0x60 (kind 0x0, flags 0x12); "need_initialize" at +0x48 (kind 0x0, flags 0x12);
 * "next_state" at +0x7c (kind 0xa, flags 0x12); "previous_state" at +0x78 (kind 0xa, flags 0x13);
 * "prenext_state" at +0x80 (kind 0xa, flags 0x13); "pivot" at +0x84 (kind 0xa, flags 0x13);
 * "status" at +0x180 (kind 0xa, flags 0x10012); "referenced_object" at +0x90 (kind 0xa);
 * "object_id" at +0x88 (kind 0x1); "breakTree_path" at +0x94 (kind 0xa); "breakTree" at +0x98 (kind
 * 0xc, flags 0x13); "root_object" at +0xa0 (kind 0xc, flags 0x13); "objects_loaded" at +0xa8 (kind
 * 0xc, flags 0x10013); "objects_loaded_pivot" at +0xc0 (kind 0xa, flags 0x10013); "initialized" at
 * +0x4c (kind 0x0, flags 0x13); "activated" at +0x50 (kind 0x0, flags 0x13); "sources" at +0x168
 * (kind 0xc, flags 0x10013); "now_state" at +0x70 (kind 0xc, flags 0x13); "using_partial_object" at
 * +0xd8 (kind 0xa, flags 0x10012); "used_partial_object" at +0x120 (kind 0xa, flags 0x10013);
 * "deleting_partial_object" at +0x108 (kind 0xa, flags 0x10012); "deleted_partial_object" at +0x150
 * (kind 0xa, flags 0x10013); "skipping_partial_object" at +0xf0 (kind 0xa, flags 0x10012);
 * "skipped_partial_object" at +0x138 (kind 0xa, flags 0x10013); "delay_frame" at +0x198 (kind 0x1,
 * flags 0x13); then the registry's entry (0x8b5072) */
// NONMATCHING: module only: 2208/2211 in the wide mini with leaf_00d0c810.cpp, 10674 bytes as
// the base: the family's post-RA residual (the record's names zero store after `mov r13d, 1`)
void FUN_008b2860()
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2];
    if (!D_581f030) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0x0, 0x12, Name("sync_msext", false), noTypeName(), 0x60);
        fields.push(field);
        field.set(0x0, 0x12, Name("need_initialize", false), noTypeName(), 0x48);
        fields.push(field);
        field.set(0xa, 0x12, Name("next_state", false), noTypeName(), 0x7c);
        fields.push(field);
        field.set(0xa, 0x13, Name("previous_state", false), noTypeName(), 0x78);
        fields.push(field);
        field.set(0xa, 0x13, Name("prenext_state", false), noTypeName(), 0x80);
        fields.push(field);
        field.set(0xa, 0x13, Name("pivot", false), noTypeName(), 0x84);
        fields.push(field);
        field.set(0xa, 0x10012, Name("status", false), noTypeName(), 0x180);
        fields.push(field);
        field.set(0xa, 0x0, Name("referenced_object", false), noTypeName(), 0x90);
        fields.push(field);
        field.set(0x1, 0x0, Name("object_id", false), noTypeName(), 0x88);
        fields.push(field);
        field.set(0xa, 0x0, Name("breakTree_path", false), noTypeName(), 0x94);
        fields.push(field);
        field.set(0xc, 0x13, Name("breakTree", false), breakTreeName(), 0x98);
        fields.push(field);
        field.set(0xc, 0x13, Name("root_object", false), entityName(), 0xa0);
        fields.push(field);
        field.set(0xc, 0x10013, Name("objects_loaded", false), entityName(), 0xa8);
        fields.push(field);
        field.set(0xa, 0x10013, Name("objects_loaded_pivot", false), noTypeName(), 0xc0);
        fields.push(field);
        field.set(0x0, 0x13, Name("initialized", false), noTypeName(), 0x4c);
        fields.push(field);
        field.set(0x0, 0x13, Name("activated", false), noTypeName(), 0x50);
        fields.push(field);
        field.set(0xc, 0x10013, Name("sources", false), D_5949950[0], 0x168);
        fields.push(field);
        field.set(0xc, 0x13, Name("now_state", false), breakEventName(), 0x70);
        fields.push(field);
        field.set(0xa, 0x10012, Name("using_partial_object", false), noTypeName(), 0xd8);
        fields.push(field);
        field.set(0xa, 0x10013, Name("used_partial_object", false), noTypeName(), 0x120);
        fields.push(field);
        field.set(0xa, 0x10012, Name("deleting_partial_object", false), noTypeName(), 0x108);
        fields.push(field);
        field.set(0xa, 0x10013, Name("deleted_partial_object", false), noTypeName(), 0x150);
        fields.push(field);
        field.set(0xa, 0x10012, Name("skipping_partial_object", false), noTypeName(), 0xf0);
        fields.push(field);
        field.set(0xa, 0x10013, Name("skipped_partial_object", false), noTypeName(), 0x138);
        fields.push(field);
        field.set(0x1, 0x13, Name("delay_frame", false), noTypeName(), 0x198);
        fields.push(field);
        fields.lock.unlock();
        D_581f030 = FUN_00cbb0e0(D_5945a38, breakableExtName(), entityExtName().index, 0x1a0,
                                 &fields, 0x100, FUN_008b2700, FUN_008b2850, &D_17ac678, 0);
    }
    D_16dc090 = saved;
}
