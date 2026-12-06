/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_step00802be0.h"

/* derived names: what an entry's +0x10 and +0x18 point to: FUN_00803070
 * sets its float at +0x48; nothing else is traced */
struct Target00803070 /* derived name */
{
    u8 unknown0[0x48];
    float unknown48; /* +0x48 */
};

/* derived names: one of the three entries of FUN_007ff7e0's skip ring
 * (40 bytes: the step the ring hands back at +0x0, the targets FUN_00803070
 * sets at +0x10 (going on) and +0x18 (going to the end), the name of the way
 * on at +0x24); nothing else is traced */
struct Entry00802d40 /* derived name */
{
    Step00802be0 *step; /* +0x0 */
    u8 unknown8[0x8];
    Target00803070 *next10; /* +0x10 */
    Target00803070 *end18;  /* +0x18 */
    u8 unknown20[0x4];
    Name name24; /* +0x24 */
};

/* the object whose bit 0 at +0x30 lets a skip be named (not traced) */
struct Owner00802d40 /* derived name */
{
    u8 unknown0[0x30];
    u8 flags30; /* +0x30 */
};

/* derived names: three entries used in turn (+0x88 the current one, moved
 * on modulo 3), the pointer for the end at +0x78, the owner at +0x80 and the
 * flags at +0x8c (bit 0: the ring starts at its first entry rather than at
 * the end; bit 1 cleared by a skip; bit 2: the end is reached) */
struct Ring00802d40 /* derived name */
{
    Entry00802d40 entries[3]; /* +0x0 */
    Step00802be0 *end;        /* +0x78 */
    Owner00802d40 *owner;     /* +0x80 */
    unsigned current;         /* +0x88 */
    unsigned flags;           /* +0x8c */
};

/* derived name: the current entry named "skip_end" or "skip_next" when the
 * owner allows it, then the next entry made current; returns its pointer
 * (the end's once bit 2 is set). Called twice by FUN_007ff7e0. */
void *FUN_00802d40(Ring00802d40 *ring) /* derived name */
{
    if (ring->owner && (ring->owner->flags30 & 1)) {
        Entry00802d40 &entry = ring->entries[ring->current];
        if (ring->flags & 4)
            entry.name24 = Name("skip_end");
        else
            entry.name24 = Name("skip_next");
    }
    void *next;
    if (ring->flags & 4) {
        next = ring->end;
    } else {
        ring->current = (ring->current + 1) % 3;
        next = ring->entries[ring->current].step;
    }
    ring->flags &= ~2u;
    return next;
}

/* derived name: the ring started again for a way named name: the current
 * entry back to the first and bit 1 cleared; for a nonempty name the step it
 * starts at (the first entry's, or the end's when bit 0 is clear) takes the
 * name as its way on and the current entry is named "play"; returns that
 * step, null for an empty name or no step. */
// NONMATCHING: 84/91, the last assignment's registers: the base takes the table's address
// (`lea rax`) before the entry's (`lea rbx`), the index times five in rcx; the build after, in rax.
Step00802be0 *FUN_00802f10(Ring00802d40 *ring, const Name &name) /* derived name */
{
    ring->current = 0;
    ring->flags &= ~2u;
    if (name.index == 0)
        return 0;
    Step00802be0 *step = (ring->flags & 1) ? ring->entries[0].step : ring->end;
    if (step == 0)
        return 0;
    step->name28 = name;
    ring->entries[ring->current].name24 = Name("play");
    return step;
}

/* derived name: the step after the current entry (the end's for toEnd)
 * given the name as its way on; the current entry then named "next" (its
 * target at +0x10 taking the value) or, going to the end, emptied with bit 2
 * set (its target at +0x18 taking it); bit 1 set. Returns the step, null
 * when there is none. */
Step00802be0 *FUN_00803070(Ring00802d40 *ring, const Name &name, int toEnd,
                           float value) /* derived name */
{
    Step00802be0 *step = toEnd ? ring->end : ring->entries[(ring->current + 1) % 3].step;
    if (step) {
        step->name28 = name;
        if (toEnd) {
            ring->entries[ring->current].name24 = Name();
            ring->flags |= 4;
            ring->entries[ring->current].end18->unknown48 = value;
        } else {
            ring->entries[ring->current].name24 = Name("next");
            ring->flags &= ~4u;
            ring->entries[ring->current].next10->unknown48 = value;
        }
        ring->flags |= 2;
    }
    return step;
}
