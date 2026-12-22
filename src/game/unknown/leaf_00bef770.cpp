/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_math.h"

/* derived names: a node of a hierarchy: a changed flag (bit 0 of +0x20),
 * flags (bit 2 of +0x24: the node is not posed from outside), its position,
 * scale and rotation */
struct Node00bef770 { /* derived name */

    /* derived names: a part set and the node marked changed when it differs */
    void setPosition(const Float4A &value)
    {
        if (position.x != value.x || position.y != value.y || position.z != value.z) {
            position = value;
            changed |= 1;
        }
    }

    void setRotation(const Float4A &value)
    {
        if (rotation.x != value.x || rotation.y != value.y || rotation.z != value.z ||
            rotation.w != value.w) {
            rotation = value;
            changed |= 1;
        }
    }

    void setScale(const Float4A &value)
    {
        if (scale.x != value.x || scale.y != value.y || scale.z != value.z) {
            scale = value;
            changed |= 1;
        }
    }

    u8 unknown0[0x20];
    u32 changed; /* +0x20 */
    u32 flags;   /* +0x24 */
    u8 unknown28[0xc8];
    Float4A position; /* +0xf0 */
    Float4A scale;    /* +0x100 */
    Float4A rotation; /* +0x110 */
};

/* derived names: one node's pose: position, rotation and scale, and which
 * of them are set (bits 0, 1 and 2) */
struct PoseEntry00bef770 { /* derived name */
    Float4A position;      /* +0x0 */
    Float4A rotation;      /* +0x10 */
    Float4A scale;         /* +0x20 */
    u32 set;               /* +0x30 */
};

/* derived names: a pose of a count of nodes, one entry each */
struct Pose00bef770 { /* derived name */
    u32 count;
    PoseEntry00bef770 entries[1]; /* +0x10; as many as the count */
};

/* derived name: the pose applied to the nodes, one entry to each node in
 * order: each part the entry sets that differs from the node's is copied
 * and the node marked changed; nodes with bit 2 of their flags are left */
void FUN_00bef770(const Pose00bef770 *pose, Array05943280<Node00bef770 *> *nodes)
{
    for (unsigned i = 0; i < pose->count; ++i) {
        Node00bef770 *node = nodes->at(i);
        if (node->flags & 4)
            continue;
        const PoseEntry00bef770 &entry = pose->entries[i];
        const u32 set = entry.set;
        if (set & 1)
            node->setPosition(entry.position);
        if (set & 2)
            node->setRotation(entry.rotation);
        if (set & 4)
            node->setScale(entry.scale);
    }
}
