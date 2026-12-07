/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_simd.h"

/* derived names: one of the segments a search walks (0x90 bytes): its two
 * ends; the rest is not traced */
struct Segment00f7d4f0 { /* derived name */
    Vec4 from;           /* +0x0: copied whole */
    Float4A to;          /* +0x10 */
    u8 unknown20[0x70];
};

struct Path00f7d4f0 { /* derived name */
    u8 unknown0[0xa0];
    Segment00f7d4f0 *segments; /* +0xa0 */
};

void FUN_013439c0(Float4A *product, const Float4A *first, const Float4A *second); /* derived name */
/* derived name: a point moved onto the segment between two points (the
 * second arrives as its three floats); its distance from where it was
 * (leaf_00f85810.cpp), not read here */
float FUN_00f85810(Float4A &point, const Float4A &start, float ex, float ey, float ez);

struct Frame00f7d4f0 { /* derived name */

    /* derived name: a point moved onto a segment. The product of a
     * rotation and the frame's is made first; what the executable calls
     * takes no product. The frame is read before the product's lifetime
     * begins (the caller's `this` for an inlined member), which is what
     * lets its load fold into the sum (`mov edx, 0x140; add rdx, [rbx+0x40]`,
     * 0xf7d58c and 0xf7d5aa). */
    void moveOnto(Float4A &point, const Vec4 &from, const Float4A &to, const Float4A &by) const
    {
        Float4A turned;
        FUN_013439c0(&turned, &by, &rotation);
        FUN_00f85810(point, reinterpret_cast<const Float4A &>(from), to.x, to.y, to.z);
    }

    u8 unknown0[0x140];
    Float4A rotation; /* +0x140 */
};

/* derived names: the object as this function reads it: a frame at +0x40, a
 * rotation at +0x90 and the path at +0x2c8 */
struct Object00f7d4f0 { /* derived name */
    u8 unknown0[0x40];
    Frame00f7d4f0 *frame; /* +0x40 */
    u8 unknown48[0x48];
    Float4A rotation; /* +0x90 */
    u8 unknowna0[0x228];
    Path00f7d4f0 *path; /* +0x2c8 */
};

/* derived names: what the function gives: the point, the segment it lies
 * on and the segment's index (-1 and no segment when none is found) */
struct Hit00f7d4f0 {                /* derived name */
    Float4A point;                  /* +0x0 */
    const Segment00f7d4f0 *segment; /* +0x10 */
    int index;                      /* +0x18 */
};

/* derived name: the index of the segment nearest a point, or -1 */
int FUN_00f7c020(Object00f7d4f0 *self, const Float4A *point, int unknown);

/* derived name: the point of the object's path nearest a point: the point
 * itself when no segment is found, else the point moved onto the segment
 * found, with the segment and its index. The product of the two rotations
 * is made and not used here. */
// NONMATCHING: two registers exchanged (57/67, 272 bytes both): the base keeps the path and then the
// segments in rcx and the scaled index in rdx (0xf7d547 to 0xf7d57e), this the reverse; every
// instruction and its order are the base's
void FUN_00f7d4f0(Hit00f7d4f0 *hit, Object00f7d4f0 *self, const Float4A *point) /* derived name */
{
    hit->index = -1;
    hit->segment = 0;
    hit->point = *point;
    const int index = FUN_00f7c020(self, point, 0);
    if (index != -1) {
        const Segment00f7d4f0 &segment = self->path->segments[index];
        const Vec4 from = segment.from;
        const Float4A to(segment.to);
        hit->segment = &segment;
        hit->index = index;
        const Float4 &given = *reinterpret_cast<const Float4 *>(point);
        Float4A moved(given.x, given.y, given.z, given.w);
        self->frame->moveOnto(moved, from, to, self->rotation);
        hit->point = moved;
    }
}
