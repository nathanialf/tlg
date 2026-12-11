/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links002e1b30.h"

Object016c72b8 *linkNamed(unsigned index) /* derived name */
{
    Object016a79b0 *object = D_57c9390->world38->object8b8;
    if (!object)
        return 0;
    LinkEntry002e1b30 *entry = object->links.find(index);
    if (!entry)
        return 0;
    return entry->value;
}

/* derived name: the length of up to six links of the chain, the first named
 * by the walk's link for its value, each named by the one before it, the
 * names collected when asked; the walk ends at a name the table does not
 * hold or at a link of kind -1, 0 or 1 */
// NONMATCHING: 14/199 at 768 bytes against 770 (round 546E; first difference at instruction 12,
// the spill below; aligned side by side the rest is equal in order up to register
// allocation): (a) the names' pointer is spilled at the entry where the base spills it in the
// push's growth block (a region split of its live range); (b) the first range's name raised in
// its own block with rcx, so the two raises' tails (equal after allocation) are merged by the
// branch folder where the base's take rdx in the found path and stay apart. The IR has both
// raises apart and the index load after them (InstCombine's load-through-phi), as the base.
float FUN_002e1b30(const Walk002e1b30 *walk, Array05943280<Name> *names) /* derived name */
{
    float total = 0.0f;
    if (!walk->link)
        return total;
    Name name = walk->link->nameOf(walk->value);
    for (unsigned step = 0; step < 6; ++step) {
        Object016a79b0 *object = D_57c9390->world38->object8b8;
        if (!object)
            break;
        LinkEntry002e1b30 *entry = object->links.find(name.index);
        if (!entry)
            break;
        Object016c72b8 *link = entry->value;
        if (!link)
            break;
        float length = link->length;
        if (walk->negate)
            length = -length;
        if (walk->collect)
            names->push(name);
        total += length;
        if (link->kind >= -1 && link->kind <= 1)
            break;
        name = link->names[1];
    }
    return total;
}
