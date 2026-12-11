/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links002e1b30.h"

/* derived name: the route walked from its link and name over at most four
 * links of the world's table by name: at a link whose kind is the route's
 * side the link, the last length and the name are kept and the walk
 * answers 1; else the link's end at the side names the next one, whose
 * length is negated where the route's flag plus the last length is not
 * zero, the names collected when asked (the array emptied to 8 first). 0
 * where the table, the entry or the link is missing, or after four links */
// NONMATCHING: 53/217, 772 bytes against 824: blocks, loads and registers the base's up to
// the exits; the base ends with `xor r14d, r14d; test al, al; cmove r14d, r12d` (0 where the
// four links ran out, a flag `mov al, 1` set on the latch, else r12: 1 at the reached link, 0
// where the table, entry or link is missing, each exit its own `xor eax, eax; jmp`), the build
// one phi of r12. A result flag with breaks and a reached flag with the stores after the loop
// compile the same (round 1612B, 3 compiles).
int FUN_002e24a0(Route002e24a0 *route)
{
    if (route->collect)
        route->names.clear(8);
    Name name = route->name;
    Object016c72b8 *link = route->link;
    float length = 0.0f;
    for (unsigned step = 0; step < 4; ++step) {
        if (link->kind == route->side) {
            route->length = length;
            route->reached = link;
            route->reachedName = name;
            return 1;
        }
        name = link->names[route->side];
        Object016a79b0 *object = D_57c9390->world38->object8b8;
        if (!object)
            return 0;
        LinkEntry002e1b30 *entry = object->links.find(name.index);
        if (!entry)
            return 0;
        link = entry->value;
        if (!link)
            return 0;
        float next = link->length;
        if (route->negate + length != 0.0f)
            next = -next;
        length = next;
        if (route->collect)
            route->names.push(name);
    }
    return 0;
}
