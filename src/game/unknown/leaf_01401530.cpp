/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_ease01401530.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

#include <algorithm>

/* derived names: a point of a link: three coordinates and a fourth word each
 * operation keeps from its left operand (the base copies it as an integer,
 * `mov eax, [rax+rcx+0xc]` into +0x2c). The right operand is taken by value:
 * its lanes are read before the left one's (+0x20, +0x0, +0x24, +0x4, ...,
 * 0x140154b), so every sum puts the left one, read last, first (0x14017d5,
 * 0x14018b7) */
struct alignas(16) Point01401530 { /* derived name */
    float x;
    float y;
    float z;
    float w;

    Point01401530(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}

    Point01401530(const Point01401530 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}

    Point01401530 operator-(Point01401530 b) const
    {
        return Point01401530(x - b.x, y - b.y, z - b.z, w);
    }

    Point01401530 operator+(Point01401530 b) const
    {
        return Point01401530(x + b.x, y + b.y, z + b.z, w);
    }

    Point01401530 operator*(float s) const
    {
        return Point01401530(x * s, y * s, z * s, w);
    }
};

/* derived names: the 0x50-byte link the track pulls: its two ends at +0x0
 * and +0x20 */
struct Link01401530 {    /* derived name */
    Point01401530 first; /* +0x0 */
    u8 unknown10[0x10];
    Point01401530 second; /* +0x20 */
    u8 unknown30[0x20];
};

/* derived names: the fields slot 4 of Object016d56b0 reads: the links at
 * +0xa8, the current one's index at +0xc4, a scale at +0xc8 and the
 * shortest, longest and softness factors at +0x114, +0x118 and +0x11c */
struct Object01401530 { /* derived name */
    u8 unknown0[0xa8];
    Link01401530 *links; /* +0xa8 */
    u8 unknownb0[0x14];
    int current; /* +0xc4 */
    float scale; /* +0xc8 */
    u8 unknowncc[0x48];
    float shortest; /* +0x114 */
    float longest;  /* +0x118 */
    float softness; /* +0x11c */
};

/* derived names: slot 4 of Object016d56b0 (vtable 0x16d56b0, constructed at
 * +0x8e0 by FUN_01078df0): the current link pulled toward a length, the
 * excess eased by the softness, then held between the shortest and the
 * longest. One of seven byte-identical slots (0x1411f00, 0x1419cc0,
 * 0x1432410, 0x1442590, 0x1454920, 0x1460300). The classes are not traced. */
// NONMATCHING: 1213 bytes against 1224, 139 of 231 aligned in the reading build (round 2162D). Every
// operation, load order and sum order is the base's; only registers and spills differ. Settled by the
// bytes: each operator takes its right operand by value (its lanes are read first, so the left one's,
// read last, lead every sum); the ease's four terms are locals of the softening itself, the lower
// piece's constants loaded m1 before m0 (0x140168c). What is left is the allocation: the base spills the
// second point's three lanes across the ease (0x1401686, 0x14016a4, 0x14016aa) and keeps the softness and
// the zero in xmm12; the build moves the second's x to another register and spills the softness. The zero
// at the entry's top (0x140153e) is the scheduler after allocation: it stands there whenever its register
// is free from the entry on.
void FUN_01401530(Object01401530 *self, float length) /* derived name */
{
    const Link01401530 &pulledLink = self->links[self->current];
    Point01401530 direction = pulledLink.first - pulledLink.second;
    const float distance =
        sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
    if (distance > 1e-10f)
        direction = direction * (1.0f / distance);
    const float shortest = self->scale * self->shortest;
    const float longest = std::max(self->scale * self->longest, length);
    const float excess = soften01401530(distance - length, self->scale * self->softness);
    float pulled = excess + length;
    Link01401530 &link = self->links[self->current];
    const Point01401530 middle = (link.first + link.second) * 0.5f;
    self->links[self->current].first = middle + direction * (pulled * 0.5f);
    self->links[self->current].second = middle - direction * (pulled * 0.5f);
    if (pulled > longest) {
        Link01401530 &held = self->links[self->current];
        const Point01401530 centre = (held.first + held.second) * 0.5f;
        self->links[self->current].first = centre + direction * (longest * 0.5f);
        self->links[self->current].second = centre - direction * (longest * 0.5f);
    } else {
        const float least = std::min(shortest, length);
        if (pulled < least) {
            Link01401530 &held = self->links[self->current];
            const Point01401530 centre = (held.first + held.second) * 0.5f;
            self->links[self->current].first = centre + direction * (least * 0.5f);
            self->links[self->current].second = centre - direction * (least * 0.5f);
        }
    }
}
