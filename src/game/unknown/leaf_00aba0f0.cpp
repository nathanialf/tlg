/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_attachingprojectileext.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: FUN_00aba0f0 (called by FUN_003f4c10 and FUN_00aba840 with
 * a component whose flag at +0xac is set) tells whether the component may be
 * used: true when the name at +0x58 of the object at its +0x30 is one of the
 * six names of the static list D_57d3430 (func_003f6c20.cpp), else when its
 * node has a record (FUN_002a45c0, under the owner's key at +0x620) that is
 * not passed over (flag 1 of +0x5c clear, +0x30 set) and whose name at +0x58
 * is not in the owner's list at +0x628, and the node has no component of the
 * type D_5823930 points to that is attached (+0x7c). */
struct Owner00aba0f0 { /* derived name */
    u8 unknown0[0x620];
    Name key620;                  /* +0x620: the record's key */
    Array01343a80<Name> names628; /* +0x628: the records' names passed over */
};

struct Item00aba0f0 { /* derived name */
    u8 unknown0[0x28];
    Object016b85e0 *node;    /* +0x28 */
    GameObjectExt *source30; /* +0x30: its name at +0x58 read */
};

GameObjectExt *FUN_002a45c0(Object016b85e0 *node, const Name *key, int unknown2); /* derived name */

extern const Type00503fb0 *D_5823930; /* derived name: the attachment's type */
extern Name D_57d3430[6];             /* derived name: func_003f6c20.cpp */

// NONMATCHING: mini (with func_00503fb0.cpp for isKindOf) 326 bytes, same size, every block in the
// base's order up to the answer. Left: the answer. The base keeps `listed` as a value (`mov dl, 1` on
// a hit, `xor edx, edx` past the list) and forms `(record != 0) & usable`, then `& free` when the
// attachment is there, `| listed` (setne, and, and, or); this build branches to the return on
// `listed` and on `record && usable`, and the search's registers swap (rax/rcx/rdx).
bool FUN_00aba0f0(Owner00aba0f0 *owner, Item00aba0f0 *item) /* derived name */
{
    Object016b85e0 *node = item->node;
    GameObjectExt *record = FUN_002a45c0(node, &owner->key620, 1);
    bool usable = record && !(record->flags5c & 1) && record->unknown30 != 0 &&
                  !owner->names628.contains(record->name58);
    AttachingProjectileExt *attachment =
        static_cast<AttachingProjectileExt *>(node->component(D_5823930));
    bool attached = attachment && attachment->attached7c;
    bool listed = false;
    for (int i = 0; i < 6; ++i)
        if (D_57d3430[i] == item->source30->name58) {
            listed = true;
            break;
        }
    return listed || (record && usable && (!attachment || !attached));
}
