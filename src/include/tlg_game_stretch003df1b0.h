/* src/include/tlg_game_stretch003df1b0.h: the narrow stretches of a path the
 * object of the vtable at 0x16a8f10 collects (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_STRETCH003DF1B0_H
#define TLG_GAME_STRETCH003DF1B0_H

#include "tlg_game_pathpoint.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the points of a path and their count */
struct PathPoints003df1b0 { /* derived name */

    /* the point at a signed index (`movsxd` under the unsigned counter at
     * 0x3df1f3) */
    const PathPoint &at(int index) const /* derived name */
    {
        return points[index];
    }

    PathPoint *points; /* +0x0 */
    unsigned count;    /* +0x8 */
};

/* derived names: a narrow stretch of a path, 0x40 bytes: its outline (the
 * right edges from the first point to the last, then the left ones back), the
 * box about it, its points and the width it was found under */
struct Stretch003df1b0 {                 /* derived name */
    static const unsigned OUTLINE = 512; /* derived name */
    static const unsigned POINTS = 256;  /* derived name */

    /* the outline's next point, left out once it is full (0x3deffa and
     * 0x3df0c4: the count and one compared with 0x1ff) */
    void addToOutline(const Float4Data &point) /* derived name */
    {
        if (outlineCount + 1 < OUTLINE) {
            /* read whole ahead of the count's store (0x3df00e, 0x3df0d6) */
            const Float4A corner(point.x, point.y, point.z, point.w);
            outline[outlineCount++] = corner;
        }
    }

    Float4A *outline;      /* +0x0 */
    unsigned outlineCount; /* +0x8 */
    Float4A low;           /* +0x10: the box's lowest corner */
    Float4A high;          /* +0x20: and its highest */
    PathPoint *points;     /* +0x30 */
    unsigned count;        /* +0x38 */
    float width;           /* +0x3c */
};

static_assert(sizeof(Stretch003df1b0) == 0x40, "Stretch003df1b0");

/* derived names: the object of the vtable at 0x16a8f10 (leaf_003dec30.cpp's
 * Object016a8f10) as slot 3 and FUN_003ded50 see it: a ring of sixteen
 * stretches and its state at +0x20, 2 once done */
struct Object003df1b0 {                   /* derived name */
    static const unsigned STRETCHES = 16; /* derived name */

    u8 unknown0[0x10];
    Stretch003df1b0 *stretches; /* +0x10 */
    unsigned next;              /* +0x18: the place the next one goes to */
    unsigned count;             /* +0x1c: how many were added */
    int state;                  /* +0x20 */
};

/* derived name: adds the stretch of the path from the first point to the
 * last; null where one it holds already covers as much (leaf_003ded50.cpp) */
Stretch003df1b0 *FUN_003ded50(Object003df1b0 *self, PathPoints003df1b0 *path, int first, int last);

#endif
