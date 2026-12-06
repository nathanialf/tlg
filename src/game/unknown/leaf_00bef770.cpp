/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_simd.h"

/* derived name: four floats in one 16-byte register, read lane by lane */
union Float4bef770 { /* derived name */
    Vec4 v;
    float f[4];
};

/* derived names: a node of a hierarchy: a changed flag (bit 0 of +0x20),
 * flags (bit 2 of +0x24: the node is not posed from outside), its position,
 * scale and rotation */
struct Node00bef770 { /* derived name */
    u8 unknown0[0x20];
    u32 changed; /* +0x20 */
    u32 flags;   /* +0x24 */
    u8 unknown28[0xc8];
    Float4bef770 position; /* +0xf0 */
    Float4bef770 scale;    /* +0x100 */
    Float4bef770 rotation; /* +0x110 */
};

/* derived names: one node's pose: position, rotation and scale, and which
 * of them are set (bits 0, 1 and 2) */
struct PoseEntry00bef770 { /* derived name */
    Float4bef770 position; /* +0x0 */
    Float4bef770 rotation; /* +0x10 */
    Float4bef770 scale;    /* +0x20 */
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
// NONMATCHING: 2 compiles, 313/324 bytes (this form is compile 1's): each part's address is formed once in the
// compare block (`lea r9, [rcx+0xf0]`, the later lanes read through it, the copy reusing it); the base reads
// every lane at its full offset and forms the two addresses in the copy block. With the lanes read from the
// vector (compile 2) the copy's addresses move to its block but the compares become vector shuffles. Lead:
// lanes read from the node's own fields (no union cast between the node and the lane) with a 16-byte copy
void FUN_00bef770(const Pose00bef770 *pose, Array05943280<Node00bef770 *> *nodes)
{
    for (unsigned i = 0; i < pose->count; ++i) {
        Node00bef770 *node = nodes->at(i);
        if (node->flags & 4)
            continue;
        const PoseEntry00bef770 &entry = pose->entries[i];
        const u32 set = entry.set;
        if (set & 1) {
            if (node->position.f[0] != entry.position.f[0] ||
                node->position.f[1] != entry.position.f[1] ||
                node->position.f[2] != entry.position.f[2]) {
                node->position = entry.position;
                node->changed |= 1;
            }
        }
        if (set & 2) {
            if (node->rotation.f[0] != entry.rotation.f[0] ||
                node->rotation.f[1] != entry.rotation.f[1] ||
                node->rotation.f[2] != entry.rotation.f[2] ||
                node->rotation.f[3] != entry.rotation.f[3]) {
                node->rotation = entry.rotation;
                node->changed |= 1;
            }
        }
        if (set & 4) {
            if (node->scale.f[0] != entry.scale.f[0] || node->scale.f[1] != entry.scale.f[1] ||
                node->scale.f[2] != entry.scale.f[2]) {
                node->scale = entry.scale;
                node->changed |= 1;
            }
        }
    }
}
