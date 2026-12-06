/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"
#include "tlg_types.h"
#include "tlg_libc.h"

/* derived names: a node as slot 9 below reads it: flags at +0x24 (bit 9
 * set while the node is out of range: `or byte [rax+0x25], 2`), its world
 * position at +0x120 (Object016b85e0's unknown120) and the level of detail
 * at +0x220 (written only for a node of the type D_5948b00 holds) */
struct Node00811d10 : Object016b9108 { /* derived name */
    int flags24;                       /* +0x24 */
    u8 unknown28[0xf8];
    Float4A position120; /* +0x120 */
    u8 unknown130[0xf0];
    int level220; /* +0x220 */
};

/* derived names: the global object's part at +0x108 and its node at +0x2c8,
 * the point the distances are measured from (the viewer) */
struct Part00811d10 { /* derived name */
    u8 unknown0[0x2c8];
    Node00811d10 *viewer; /* +0x2c8 */
};

struct Object05938c40 { /* derived name: the object, seen from here */
    u8 unknown0[0x108];
    Part00811d10 *part108; /* +0x108 */
};

extern Object05938c40 *D_5938c40;
extern const Type00503fb0 *D_5948b00; /* derived name: the node's type */

/* derived names: the class whose vtable is at 0x16ae4d0 (its constructor
 * FUN_00811b30 makes 0x70 bytes): the node it watches at +0x28, a mode at
 * +0x48, four distances at +0x50 (1 to 4 levels' limits, or the near and far
 * limits of the range) and the scale of each axis at +0x60 */
struct Object016ae4d0 : Object016b9108 { /* derived name */
    u8 unknown24[0x4];
    Node00811d10 *node; /* +0x28 */
    int unknown30;      /* +0x30 */
    int unknown34;      /* +0x34 */
    float unknown38;    /* +0x38: 1.0 from the constructor */
    u8 unknown3c[0x4];
    void *unknown40; /* +0x40 */
    int mode;        /* +0x48: 1 sets the node's level, 0 its out-of-range bit */
    u8 unknown4c[0x4];
    float limits[4]; /* +0x50 */
    float scale[4];  /* +0x60 */

    /* the node's distance from the viewer, each axis scaled */
    float distance(const Node00811d10 *viewer) const /* derived name */
    {
        const float x = (viewer->position120.x - node->position120.x) * scale[0];
        const float y = (viewer->position120.y - node->position120.y) * scale[1];
        const float z = (viewer->position120.z - node->position120.z) * scale[2];
        return sqrtf(x * x + y * y + z * z);
    }
};

/* derived names: slot 9 of the vtable at 0x16ae4d0: with a node, in mode 1
 * (a node of the type D_5948b00 holds) its level is the count of limits its
 * distance from the viewer reaches less one (0x10000 below the first); in
 * mode 0 its bit 9 at +0x24 is set outside the first two limits and cleared
 * within (mode 1 is tested first: the switch's cases in equal weight, the
 * one whose block follows tested last) */
void FUN_00811d10(Object016ae4d0 *self) /* derived name */
{
    Node00811d10 *node = self->node;
    if (!node)
        return;
    const Node00811d10 *viewer = D_5938c40->part108->viewer;
    if (self->mode == 0) {
        const float distance = self->distance(viewer);
        if (distance < self->limits[0] || distance > self->limits[1])
            node->flags24 |= 0x200;
        else
            node->flags24 &= ~0x200;
    } else if (self->mode == 1) {
        if (!node->isKindOf(D_5948b00))
            return;
        const float distance = self->distance(viewer);
        int level = 0x10000;
        for (int i = 0; i < 4 && distance >= self->limits[i]; ++i)
            level = i;
        node->level220 = level;
    }
}
