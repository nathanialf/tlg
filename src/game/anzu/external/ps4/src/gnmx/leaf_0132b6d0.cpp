/* src/game/anzu/external/ps4/src/gnmx/: a file of the graphics
 * library (derived file name: the executable names only gfxcontext.cpp of them). */
#include "tlg_game_group0132a670.h"
#include "tlg_types.h"

/* derived names: the groups of an array brought forward one after the other
 * (Group0132a670::carry): sixteen-byte slots, then thirty-two-byte ones */
void FUN_0132b6d0(Group0132a670<Descriptor0132a670> *groups, u32 count) /* derived name */
{
    for (u32 i = 0; i < count; ++i)
        groups[i].carry();
}

void FUN_0132b780(Group0132a670<Resource0132a670> *groups, u32 count) /* derived name */
{
    for (u32 i = 0; i < count; ++i)
        groups[i].carry();
}
