/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links002e1b30.h"

/* derived name: the length of the chain of links from the link a name's
 * index names: the first link's length and the +0xc of up to six links
 * after it, each named by the one before; the walk ends at a name with no
 * link or at a link of kind 1. Its caller is FUN_003aa2c0 (five calls).
 * The loop is unrolled at the unit stage over calls of linkNamed (another
 * unit's), which the link inlines into each copy (cookbook 13440). */
float FUN_003bd570(unsigned index) /* derived name */
{
    Object016c72b8 *link = linkNamed(index);
    if (!link)
        return 0.0f;
    float total = link->length;
    for (int step = 0; step < 6; ++step) {
        link = linkNamed(link->names[1].index);
        if (!link || link->kind == 1)
            break;
        total += link->unknownc;
    }
    return total;
}
