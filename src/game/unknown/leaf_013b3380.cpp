/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_renderable008f3650.h"

/* derived name: the type slot 8 looks for among the node's components */
extern Type00503fb0 *D_5948180;

/* derived names: the shape of type 6 (+0xb0) the reference at +0x68 may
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

class PhysicsShapeRawMesh : public PhysicsShape
{
  public:
    Table00cf5530 *PhysicsMeshBuffer; /* +0xc8: "PhysicsMeshBuffer" */
    int meshIndex;                    /* +0xd0: "meshIndex" */
    unsigned physicsShapeIndex;       /* +0xd4: "physicsShapeIndex" */
};

/* derived name (leaf_00cf5b00.cpp): the int by reference: the caller keeps
 * it four bytes wide beside the guard (0xcf55d2) */
void FUN_00cf5b00(Object016b85e0 *node, const int &enabled);

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's
 * destructor FUN_013671a0 runs as a tail call. FUN_013b3430, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
RigidBodyExt::~RigidBodyExt() {}

/* derived name: slot 8: the first component of the node at +0x28 (the
 * pointer slot 6 of Object01343880 sets) whose type
 * is the one the pointer at 0x5948180 holds or derives from it (the node's
 * reader count not taken): its flag bit 17 cleared and its int at +0x40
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
        component->setRenderableFlag(0x20000, 0);
        if (component->unknown40 == 0)
            component->unknown40 = 1;
    }
}

/* derived name: slot 7: the base's slot 7 first; with bit 5 of +0xa0, a
 * source of kind 6 at +0x68 gives +0x5c the value of its entry, or, with no
 * entries, is let go (+0x58 cleared, flag bit 0 set) and the slot ends;
 * then the node's position and rotation copied, and its components given
 * the flag +0xac when it is set */
void RigidBodyExt::FUN_001af750()
{
    PhysicsExt::FUN_001af750();
    PhysicsShapeRawMesh *source = static_cast<PhysicsShapeRawMesh *>(PhysicsShape.get());
    if (source && source->shapeType == 6 && (volumeFlags & 0x20)) {
        Entry00cf5530 *entries = source->PhysicsMeshBuffer->entries;
        if (!entries) {
            clearPhysicsShape();
            setActive(0);
            return;
        }
        setSelfFilter(entries[source->physicsShapeIndex].value);
    }
    Object016b85e0 *node = this->node;
    originalPosition = node->position;
    originalRotation = node->rotation.xyzw;
    const int enabled = unknownac != 0; /* derived name */
    if (enabled)
        FUN_00cf5b00(node, enabled);
}
