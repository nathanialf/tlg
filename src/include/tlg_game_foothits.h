#ifndef TLG_GAME_FOOTHITS_H
#define TLG_GAME_FOOTHITS_H

/* What Object016c0ed8's walk finds under its two feet (FUN_01035ba0, 0x1037769 to 0x1037877). */
#include "tlg_types.h"
#include "tlg_game_hits013685a0.h"
#include "tlg_game_part0134af20.h"
#include "tlg_game_record00503860.h"

/* derived names: what was found under a foot, eight bytes (0x10377aa): bit 0 a ray's hit, bit 1 a
 * hit of the set, whose index stands beside it and is not made at rest (0x10377c6) */
struct FootMark {
    FootMark() : flags(0) {}

    int flags;
    int index;
};

/* derived names: the rays of both feet, the hits of the set they were cast with, and the marks */
struct FootHits {
    const Member013455b0 *rays;
    unsigned count; /* compared at each turn (0x103781c) */
    const Hits013685a0 *hits;
    FootMark *marks;

    FootHits(const Member013455b0 *rays, unsigned count, const Hits013685a0 *hits);

    /* the index taken unsigned: `mov edx, ecx` ahead of the store at 0x103780e, `mov edx, [...]` of
     * the hit's ray at 0x1037863 */
    FootMark &mark(unsigned foot) const
    {
        return marks[foot];
    }

    /* the mark by value. INFERRED from the read at 0x10379d3: four bytes read once behind the
     * plane's normal, stored (0x10379d7) and tested (0x10379dc), where the first read (0x103922d)
     * stands in a register still (0x1037968); and the index at 0x10385f0, read again behind
     * hit()'s read of it at 0x10385d3 */
    FootMark held(unsigned long foot) const /* derived name */
    {
        return marks[foot];
    }

    const Entry013685a0 &hit(unsigned long foot) const
    {
        return hits->entries.at(marks[foot].index);
    }

    /* how far down its ray the ground is: the ray's own, 2 without one, or the set's where that is
     * nearer (0x10384af, 0x1038acd, 0x1038c45, 0x1038d67) */
    float share(unsigned long foot) const
    {
        float share = 2.0f;
        if (marks[foot].flags & 1)
            share = rays[foot].record20.unknown10;
        if ((marks[foot].flags & 2) && share > hit(foot).unknown0.w)
            share = hit(foot).unknown0.w;
        return share;
    }

    /* the point there (0x10384fe, 0x1038b2a, 0x1038c9c, 0x1038dae) */
    Float4A point(unsigned long foot) const
    {
        const float along = share(foot);
        const Float4A &from = rays[foot].rotation0;
        const Float4A &to = rays[foot].rotation10;
        return Float4A(from.x + (to.x - from.x) * along, from.y + (to.y - from.y) * along,
                       from.z + (to.z - from.z) * along, from.w);
    }

    Float4A normal(int foot) const;
};

#endif
