/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_renderable008f3650.h"

/* derived name: the type slot 8 looks for among the node's components */
extern Type00503fb0 *D_5948180;

/* derived names: the object of kind 6 (+0xb0) the reference at +0x68 may
 * hold: a table at +0xc8 whose entries (0x40 bytes each, at +0x70) it
 * indexes by its +0xd4 */
struct Entry00cf5530 { /* derived name */
    u8 unknown0[0x34];
    int value; /* +0x34 */
    u8 unknown38[0x8];
};

struct Table00cf5530 { /* derived name */
    u8 unknown0[0x70];
    Entry00cf5530 *entries; /* +0x70 */
};

class Source00cf5530 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x8c];
    int kind; /* +0xb0 */
    u8 unknownb4[0x14];
    Table00cf5530 *table; /* +0xc8 */
    u8 unknownd0[0x4];
    unsigned index; /* +0xd4 */
};

struct Setting00cf5b00 { /* derived name */
    int enabled;         /* +0x0 */
};

void FUN_00cf5b00(Object016b85e0 *node,
                  const Setting00cf5b00 *setting); /* derived name; leaf_00cf5b00.cpp */

/* PhysicsExt's slot 7 (0xcebe40), written so far as a function of its
 * object (leaf_00cebe40.cpp); its header names the slot after the base's
 * empty one, so a qualified call would reach 0x1af750 */
void FUN_00cebe40(Object016b9108 *node); /* derived name */

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's
 * destructor FUN_013671a0 runs as a tail call. FUN_013b3430, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
RigidBodyExt::~RigidBodyExt() {}

/* derived name: slot 8: the first component of the node at +0x28 (the
 * pointer slot 6 of Object01343880 sets) whose type
 * is the one the pointer at 0x5948180 holds or derives from it (the node's
 * reader count not taken): its flag 2 at +0x3a cleared and its int at +0x40
 * set to 1 where it is 0. */
void RigidBodyExt::slot8()
{
    Object016b85e0 *node = this->node;
    const Type00503fb0 *type = D_5948180;
    Object01343880 *found = 0;
    for (unsigned i = 0; i < node->components.size(); ++i) {
        if (::isKindOf(node->componentAt(i)->type, type)) {
            found = node->componentAt(i);
            break;
        }
    }
    if (found) {
        Renderable008f3650 *component = static_cast<Renderable008f3650 *>(found);
        component->flags3a &= ~2;
        if (component->unknown40 == 0)
            component->unknown40 = 1;
    }
}

/* derived name: slot 7: the base's slot 7 first; with bit 5 of +0xa0, a
 * source of kind 6 at +0x68 gives +0x5c the value of its entry, or, with no
 * entries, is let go (+0x58 cleared, flag bit 0 set) and the slot ends;
 * then the node's position and rotation copied, and its components given
 * the flag +0xac when it is set */
// NONMATCHING: 51/100 single-unit, 390 bytes for 374: the setting at -0x30 where the base has it at -0x2c
// beside the guard; the reference's emptying peels its first exchange (the null test after it threaded
// away on the known source, where the base enters the loop at the exchange and tests); the thread flag
// read through __tls_get_addr single-unit (initial-exec in the base)
void RigidBodyExt::FUN_001af750()
{
    FUN_00cebe40(this);
    Source00cf5530 *source = static_cast<Source00cf5530 *>(PhysicsShape.get());
    if (source && source->kind == 6 && (volumeFlags & 0x20)) {
        Entry00cf5530 *entries = source->table->entries;
        if (!entries) {
            PhysicsShape.clear();
            setActive(0);
            return;
        }
        setSelfFilter(entries[source->index].value);
    }
    Object016b85e0 *node = this->node;
    originalPosition = node->position;
    originalRotation = node->rotation;
    Setting00cf5b00 setting;
    setting.enabled = unknownac != 0;
    if (setting.enabled)
        FUN_00cf5b00(node, &setting);
}
