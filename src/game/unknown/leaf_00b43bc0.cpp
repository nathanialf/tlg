/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a node of a shape tree FUN_0094db10 hands to FUN_00b43bc0
 * (the pointer at +0x68 of its object): the bounds at +0x90 and +0xa0, the
 * kind at +0xb0 (a jump table of eight entries at 0x1559030), the sizes of a
 * sphere, a capsule, a cylinder or a box from +0xc8, or the children of a
 * group (the array at +0xc8, the count at +0xd0). */
struct Shape00b43bc0;

/* derived name: the children of a group */
struct ShapeList00b43bc0 { /* derived name */
    Shape00b43bc0 **items; /* +0xc8 */
    u32 count;             /* +0xd0 */

    Shape00b43bc0 *operator[](int index) const
    {
        return items[index];
    }
};

struct Shape00b43bc0 { /* derived name */

    enum Kind { /* derived name */
                SPHERE,
                BOX,
                CAPSULE,
                CYLINDER,
                UNKNOWN4,
                UNKNOWN5,
                UNKNOWN6,
                GROUP,
    };

    u8 unknown0[0x90];
    Float4 lower; /* +0x90 */
    Float4 upper; /* +0xa0 */
    u32 kind;     /* +0xb0 */
    u8 unknownb4[0x14];

    union {
        struct {
            float radius;     /* +0xc8 */
            float height;     /* +0xcc */
            float extents[3]; /* +0xd0 */
        } size;

        ShapeList00b43bc0 children;
    };

    /* the middle of the bounds, the fourth lane the upper bound's */
    Float4A center() const
    {
        const float x = lower.x + upper.x;
        const float y = lower.y + upper.y;
        const float z = lower.z + upper.z;
        return Float4A(x * 0.5f, y * 0.5f, z * 0.5f, upper.w);
    }
};

struct Drawer00b43bc0; /* derived name */

/* derived name: 0 where y is the longest, 1 where z is, else 2 */
static u32 longestAxis(float x, float y, float z)
{
    if (x >= y || z >= y) {
        if (x >= z)
            return 2;
        return y >= z ? 2 : 1;
    }
    return 0;
}

void FUN_00b43ee0(Drawer00b43bc0 *drawer, const Float4A &center, u32 axis, float sizeX, float sizeY,
                  float sizeZ);

/* derived name: draws a shape tree, a group by its children */
void FUN_00b43bc0(Drawer00b43bc0 *drawer, const Shape00b43bc0 *shape)
{
    switch (shape->kind) {
    case Shape00b43bc0::SPHERE: {
        float radius = shape->size.radius;
        FUN_00b43ee0(drawer, shape->center(), 0, radius, radius, radius);
        break;
    }
    case Shape00b43bc0::BOX: {
        float x = shape->size.extents[0];
        float y = shape->size.extents[1];
        float z = shape->size.extents[2];
        u32 axis = longestAxis(x, y, z);
        FUN_00b43ee0(drawer, shape->center(), axis, x, y, z);
        break;
    }
    case Shape00b43bc0::CAPSULE: {
        float radius = shape->size.radius;
        float height = shape->size.height;
        float length = height + radius; /* derived name */
        FUN_00b43ee0(drawer, shape->center(), 0, height, length, height);
        break;
    }
    case Shape00b43bc0::CYLINDER: {
        float radius = shape->size.radius;
        float height = shape->size.height;
        FUN_00b43ee0(drawer, shape->center(), 0, height, radius, height);
        break;
    }
    case Shape00b43bc0::GROUP:
        for (u32 i = 0; i < shape->children.count; i++)
            FUN_00b43bc0(drawer, shape->children[i]);
        break;
    }
}
