/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_ease01401530.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

#include <algorithm>

/* derived names: a point of a link is a Float4A: three coordinates and a
 * fourth word each operation keeps from its left operand (the base copies
 * it as an integer, `mov eax, [rax+rcx+0xc]` into +0x2c) */
typedef Float4A Point01401530; /* derived name */

inline Point01401530 operator-(const Point01401530 &a, const Point01401530 &b)
{
    return Point01401530(a.x - b.x, a.y - b.y, a.z - b.z, a.w);
}

inline Point01401530 operator+(const Point01401530 &a, const Point01401530 &b)
{
    return Point01401530(a.x + b.x, a.y + b.y, a.z + b.z, a.w);
}

inline Point01401530 operator*(const Point01401530 &a, float s)
{
    return Point01401530(a.x * s, a.y * s, a.z * s, a.w);
}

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
// NONMATCHING: 86/231 single-file, 1214 bytes against 1224 (round 1764D,
// from 2/231). Settled by the bytes: the points are a vector class with its
// own copy constructor (Float4A), so the operators return through the hidden
// pointer and the coordinates stay scalar; each operator builds its result
// with the four-float constructor, the fourth word its left operand's (a
// whole copy first reads the point as two 64-bit words, which the base does
// not); the sign copy is the base's (`vmovmskps; shl 31`); the ease's four
// Hermite terms and their sum order are the base's. What remains, in the
// function's order: (1) the base materialises the zero third in the entry
// (`vxorps xmm12` after the two loads of the index and the links) where the
// build makes it before the root's `vcmpeqss`; every register and spill
// after it follows; (2) the base loads the second point's coordinate before
// the first's (+0x20, +0x0, +0x24, +0x4, +0x28, +0x8), the build the first's
// first. Lead: one source property for both: the subtraction's right operand
// read first (a compound assignment reads its right side first) and a zero
// with a use in the entry block before the loads. Round 1920C, IR diagnostics only (scratch c1920/r1920/ir):
// the IR with each lane's second point read before its first (`fsub first, second` kept) gives every
// instruction of the base, the zero at the entry's top included; only the second pair's loads and the
// registers differ, because the DAG's ClusterNeighboringLoads glues the first point's x and y loads
// (offsets 0 and 4, ScheduleDAGSDNodes.cpp:202). The base has no such glue: its first x and y loads differ
// in chain or address operands. Open: the source form that reads the second's lane first and keeps them
// apart.
void FUN_01401530(Object01401530 *self, float length) /* derived name */
{
    Point01401530 direction = self->links[self->current].first - self->links[self->current].second;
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
