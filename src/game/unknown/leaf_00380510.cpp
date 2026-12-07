/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a holder of a point (+0x120) counting its users (+0x250) */
struct Holder00380510 { /* derived name */
    u8 unknown0[0x120];
    Float4A point; /* +0x120 */ /* derived name */
    u8 unknown130[0x120];
    u32 count; /* +0x250 */ /* derived name */
};

/* derived names: the object a link joins: its first holder (+0x238) while
 * that has at most one user, else its second (+0x240); bit 0 of +0x248
 * marks it active */
struct Object00380510 { /* derived name */
    u8 unknown0[0x238];
    Holder00380510 *first; /* +0x238 */  /* derived name */
    Holder00380510 *second; /* +0x240 */ /* derived name */
    u8 flags; /* +0x248 */               /* derived name */

    Holder00380510 *holder() const /* derived name */
    {
        return first->count > 1 ? second : first;
    }
};

/* derived name: a node of a link, its position at +0x30 */
struct Node00380510 { /* derived name */
    u8 unknown0[0x30];
    Float4Data position; /* +0x30 */ /* derived name */
};

/* derived names: a segment between two nodes, joined to an object */
struct Link00380510 { /* derived name */
    u8 unknown0[0x10];
    Node00380510 *from; /* +0x10 */     /* derived name */
    Node00380510 *to; /* +0x18 */       /* derived name */
    Object00380510 *object; /* +0x20 */ /* derived name */
};

/* derived names: the owner's links (+0x50, their count at +0x58) */
struct Owner00380510 { /* derived name */
    u8 unknown0[0x50];
    Array05943280<Link00380510 *> links; /* +0x50 */ /* derived name */
};

/* derived names: a query from a point (+0x0): the distance found (+0x10)
 * and, with +0x14 set, the found link's holder's point (+0x20), links whose
 * holder has more than one user passed over */
struct Query00380510 {          /* derived name */
    Float4A point; /* +0x0 */   /* derived name */
    float distance; /* +0x10 */ /* derived name */
    int withPoint; /* +0x14 */  /* derived name */
    u8 unknown18[0x8];
    Float4A found; /* +0x20 */ /* derived name */
};

float FUN_002a4840(const Float4A &point, const Float4A &start, const Float4A &end,
                   Float4A *nearest); /* derived name */

/* derived name: the owner's active link nearest the query's point, null
 * where the nearest point's height is more than 4 from the point's.
 * Callers FUN_003806f0 and FUN_0039de50. */
// NONMATCHING: 36/126, 488 bytes for 467 (round 1322B, compile 2): the loop is the base's (an unsigned
// counter through at(int): `movsxd r15, r13d` each pass, `inc r13d; cmp r12d, r13d; jne`). Left: the
// ends' positions copied lane by lane in 32-bit integer moves where the base copies each with one
// `vmovups` load and `vmovaps` store (a 16-byte block copy from a four-byte aligned source into a
// 16-byte aligned slot), and the frame's order: the base has the two ends at -0x40 and -0x50 above
// `nearest` at -0x60 (here `nearest` is highest), so the ends are locals allocated before it.
Link00380510 *FUN_00380510(const Owner00380510 *self, Query00380510 *query) /* derived name */
{
    const unsigned count = self->links.size();
    Link00380510 *best = nullptr;
    float bestDistance = 3.40282347e+38f;
    float bestY = 3.40282347e+38f;
    for (unsigned i = 0; i < count; ++i) {
        const Link00380510 *link = self->links.at(i);
        if (!link || !link->object || !(link->object->flags & 1))
            continue;
        if (query->withPoint && link->object->holder()->count > 1)
            continue;
        Float4A nearest;
        const float distance = FUN_002a4840(query->point, Float4A(link->from->position),
                                            Float4A(link->to->position), &nearest);
        if (distance < bestDistance) {
            bestDistance = distance;
            bestY = nearest.y;
            best = self->links.at(i);
        }
    }
    const float dy = query->point.y - bestY;
    if ((dy > 0.0f ? dy : -dy) > 4.0f)
        return nullptr;
    query->distance = bestDistance;
    if (best && query->withPoint) {
        if (best->object)
            query->found = best->object->holder()->point;
        else
            query->found = query->point;
    }
    return best;
}
