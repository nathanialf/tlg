/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_segment002a4840.h"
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

    /* derived name: the member picked, by reference (0x380695, 0x3806a5: its
     * address, then one load at 0x3806ac; FUN_0039de50 the same at 0x3a37dd) */
    Holder00380510 *const &holder() const
    {
        return first->count > 1 ? second : first;
    }

    /* derived name: whether both holders have more than one user (0x38059c,
     * 0x3805ac: each count tested by itself, no pick) */
    bool full() const
    {
        return first->count > 1 && second->count > 1;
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

/* derived name: the owner's active link nearest the query's point, null
 * where the nearest point's height is more than 4 from the point's. The query
 * is read for its +0x14 before the found link is tested (0x380670: the load and
 * its `test` apart, and the link returned without a null of its own, 0x3806bb).
 * Callers FUN_003806f0 and FUN_0039de50. */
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
        if (query->withPoint && link->object->full())
            continue;
        const Float4A from(link->from->position);
        const Float4A to(link->to->position);
        Float4A nearest;
        const float distance = FUN_002a4840(query->point, from, to, &nearest);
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
    const int withPoint = query->withPoint;
    if (best && withPoint) {
        if (best->object)
            query->found = best->object->holder()->point;
        else
            query->found = query->point;
    }
    return best;
}
