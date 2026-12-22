/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>
#include "tlg_game_object016b4ce0.h"

namespace
{
/* derived names: the orders of the guide's three sorts by number, lowest
 * first (unsigned: `jb` at 0xb19e30, 0xb19a00 and 0xb195d0). The workers are
 * std::sort's instances, recursive, 0xb16f00 (+0xe4), 0xb17bd0 (+0xe0) and
 * 0xb188a0 (+0xe8), each with its heap adjustment out of line (0xb19dd0,
 * 0xb199a0, 0xb19570: three calls each). The orders are local to the file:
 * with a named order the partition stays out of line at the unit stage and
 * the count is worked out twice */
// NONMATCHING: 0xb16f00, 0xb17bd0, 0xb188a0: 3224 bytes for 3276, 560 of 597 instructions but for
// registers and spills (round 2156C, four compiles). Left: make_heap's value: the base reads it again
// after its count is raised (`mov r13, [rbp-0x38]` at 0xb18eb9) and tests it again for the release
// (0xb18ed1), this build carries the pointer across the raise and the call and threads the test; the
// insertion's first compare reads the value before the first element. Over AtomicRef0045c470 the same bytes.
struct ByOrderE4 { /* derived name */

    bool operator()(const Ref00503fb0<Object016b9108> &a,
                    const Ref00503fb0<Object016b9108> &b) const
    {
        const Entry016b4ce0 *first = Entry016b4ce0::of(a.get());
        const Entry016b4ce0 *second = Entry016b4ce0::of(b.get());
        return first->orderE4 < second->orderE4;
    }
};

struct ByOrderE0 { /* derived name */

    bool operator()(const Ref00503fb0<Object016b9108> &a,
                    const Ref00503fb0<Object016b9108> &b) const
    {
        const Entry016b4ce0 *first = Entry016b4ce0::of(a.get());
        const Entry016b4ce0 *second = Entry016b4ce0::of(b.get());
        return first->orderE0 < second->orderE0;
    }
};

struct ByOrderE8 { /* derived name */

    bool operator()(const Ref00503fb0<Object016b9108> &a,
                    const Ref00503fb0<Object016b9108> &b) const
    {
        const Entry016b4ce0 *first = Entry016b4ce0::of(a.get());
        const Entry016b4ce0 *second = Entry016b4ce0::of(b.get());
        return first->orderE8 < second->orderE8;
    }
};
} // namespace

/* derived names: the guide's list sorted, then its entries placed
 * (FUN_00875ee0 calls it twice, when the byte at +0xa1 of its object is
 * set): the entry at +0x18, when there is one, moved to the layout's
 * origin, and the list's entries from the layout's start, the first below
 * that entry, each the layout's spacing and its own height below the last;
 * an entry of state 7 stays, and so, with an entry at +0x18, does one not
 * of the list at +0x68 (+0xc4 clear). The byte at +0x9 cleared last. */
// NONMATCHING: 447 bytes for 433, the base's structure (two loops, one per
// arm of the entry at +0x18, over the list's range): the base sums the step
// first, (spacing + height) + y, where y outranks both loads (Reassociate:
// y read from memory after them, `vmovss xmm1, [rbp-0x44]` before the
// loads); the build ranks y's phi lowest, (y + spacing) + height. The start
// is stored once in the first arm (no early store of +0x30) and copied as
// two ints in the second (`mov eax, [rax+0x30]; vmovd xmm0, eax`). Round 1494C
void Object016b4ce0::arrange()
{
    std::sort(array80.begin(), array80.end(), ByOrderE4());
    if (held18.get()) {
        Place016b4ce0 origin = layout()->origin24;
        FUN_00b1a810(Entry016b4ce0::of(held18.get()), origin);
        Place016b4ce0 place = {layout()->left2C, layout()->top30};
        float y = Entry016b4ce0::of(held18.get())->height1F4 - layout()->rise3C + place.y;
        place.y = y;
        for (Ref00503fb0<Object016b9108> &reference : array80) {
            Entry016b4ce0 *entry = Entry016b4ce0::of(reference.get());
            if (entry->listC4 != 0 && entry->state10 != 7) {
                FUN_00b1a810(entry, place);
                y += layout()->spacing5C + entry->height1F4;
                place.y = y;
            }
        }
    } else {
        Place016b4ce0 place = {layout()->left2C, layout()->top30};
        float y = place.y;
        for (Ref00503fb0<Object016b9108> &reference : array80) {
            Entry016b4ce0 *entry = Entry016b4ce0::of(reference.get());
            if (entry->state10 != 7) {
                FUN_00b1a810(entry, place);
                y += layout()->spacing5C + entry->height1F4;
                place.y = y;
            }
        }
    }
    unknown9 = 0;
}

/* derived names: the guide's lists sorted (see the header). Guide_Mediate
 * (leaf_008759e0.cpp) calls the two sorts by their addresses until the
 * instances here have the base's bytes (0xb188a0, 0xb17bd0) */
void Object016b4ce0::sortLists()
{
    for (Array05943280<Ref00503fb0<Object016b9108>> *list = arrays38.begin(),
                                                    *last = arrays38.end();
         list != last; ++list)
        std::sort(list->begin(), list->end(), ByOrderE8());
    std::sort(entries.begin(), entries.end(), ByOrderE0());
}
