/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ae4d0.h"

/* derived names: the global object's part at +0x108 and its node at +0x2c8,
 * the point the distances are measured from (the viewer) */
struct Part00811d10 { /* derived name */
    u8 unknown0[0x2c8];
    Object016b85e0 *viewer; /* +0x2c8 */
};

struct Object05938c40 { /* derived name: the object, seen from here */
    u8 unknown0[0x108];
    Part00811d10 *part108; /* +0x108 */
};

extern Object05938c40 *D_5938c40;
extern const Type00503fb0 *D_5948b00; /* derived name: the node's type */

/* derived names: slot 9 of the vtable at 0x16ae4d0: with a node, in mode 1
 * (a node of the type D_5948b00 holds) its level at +0x220 is the count of
 * distances its distance from the viewer reaches less one (0x10000 below the
 * first); in mode 0 its bit 9 at +0x24 (`or byte [rax+0x25], 2`) is set
 * outside the first two distances and cleared within (mode 1 is tested
 * first: the switch's cases in equal weight, the one whose block follows
 * tested last) */
void Object016ae4d0::slot9(float)
{
    Object016b85e0 *node = this->node;
    if (!node)
        return;
    const Object016b85e0 *viewer = D_5938c40->part108->viewer;
    if (mode == 0) {
        const float distance = this->distance(viewer);
        if (distance < lane(distances.v, 0) || distance > lane(distances.v, 1))
            node->unknown24 |= 0x200;
        else
            node->unknown24 &= ~0x200;
    } else if (mode == 1) {
        if (!node->isKindOf(D_5948b00))
            return;
        const float distance = this->distance(viewer);
        int level = 0x10000;
        for (int i = 0; i < 4 && distance >= lane(distances.v, i); ++i)
            level = i;
        node->unknown220 = level;
    }
}
