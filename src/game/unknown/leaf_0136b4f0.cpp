/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object0136b4f0.h"

/* derived names: an attribute packed into one word; a shape's kind gives a
 * word with one field set (0x40 and 0xc0 action, 0x200 grip, 0x800 stair,
 * 0x1000 beam) */
union PackedAttribute0136b4f0 { /* derived name */

    struct Fields {
        u32 material : 6;
        u32 action : 3;
        u32 grip : 1;
        u32 : 1;
        u32 stair : 1;
        u32 beam : 1;
        u32 : 3;
        u32 bgParts : 5;
    } fields;

    int word;
};

/* derived names: the fields of the component of the type D_5826b50 holds,
 * "RBAttributeExt" (func_00a06650.cpp registers them at these offsets:
 * material, action, beam, bgParts, grip, stair) */
struct RBAttributeExt0136b4f0 { /* derived name */
    u8 unknown0[0x34];
    int material; /* +0x34 */
    int action;   /* +0x38 */
    int beam;     /* +0x3c */
    int bgParts;  /* +0x40 */
    int grip;     /* +0x44 */
    int stair;    /* +0x48 */

    /* the six packed into one word, set in their own order; in line at five
     * places (0x136b642, 0x232699, 0x743cfa, 0x855a05, 0x92c81c) */
    int packed() const /* derived name */
    {
        PackedAttribute0136b4f0 packed;
        packed.word = 0;
        packed.fields.material = material;
        packed.fields.action = action;
        packed.fields.beam = beam;
        packed.fields.bgParts = bgParts;
        packed.fields.grip = grip;
        packed.fields.stair = stair;
        return packed.word;
    }
};

extern Type00503fb0 *D_5826b50; /* derived name */

/* derived name: the flags of the first active side: its own, or packed
 * from its target's attribute component, or by the shape's kind */
// NONMATCHING: left: side 0 asks 0 first, the base 1.0 (0x136b507 to 0x136b519), and registers
// up to 0x136b565; packed() reads grip after the first or, the base before it (0x136b64b)
int FUN_0136b4f0(const Object0136b4f0 *self) /* derived name */
{
    if (!self->sides[0].active() && !self->sides[1].active())
        return 0;
    int index;
    if (self->sides[0].active())
        index = 0;
    else if (self->sides[1].active())
        index = 1;
    else
        return 0;
    const Side0136b4f0 &side = self->sides[index];
    if (side.unknown74 >= 0)
        return side.flags;
    Target0136b4f0 *target = side.target;
    Shape0136b4f0 *shape = target->shape;
    if (shape->stateb0 != 6) {
        const RBAttributeExt0136b4f0 *attribute =
            reinterpret_cast<const RBAttributeExt0136b4f0 *>(target->node->component(D_5826b50));
        if (attribute)
            return attribute->packed();
    }
    /* 0 before the kind is asked (0x136b693, ahead of 500's test) */
    int flags = 0;
    switch (shape->kind) {
    case 5:
        flags = 0x40;
        break;
    case 6:
        flags = 0x800;
        break;
    case 7:
        flags = 0x200;
        break;
    case 8:
        flags = 0x1000;
        break;
    case 500:
        flags = 0xc0;
        break;
    }
    return flags;
}
