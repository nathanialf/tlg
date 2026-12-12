/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"

#include "tlg_game_defines00bd31e0.h"

/* the base's own strings: the options' names and the value D_15b303f */
extern const char D_15b065d[9];
extern const char D_15b0666[10];
extern const char D_15b0670[14];
extern const char D_15b067e[13];
extern const char D_15b068b[15];

/* derived names: the definitions of the simulation's options set in the
 * flags, each defined as D_15b303f */
void FUN_00bd31e0(Defines00bd31e0 *defines, u32 flags) /* derived name */
{
    if (flags & 1)
        defines->add(D_15b065d, D_15b303f);
    if (flags & 2)
        defines->add(D_15b0666, D_15b303f);
    if (flags & 4)
        defines->add(D_15b0670, D_15b303f);
    if (flags & 8)
        defines->add(D_15b067e, D_15b303f);
    if (flags & 0x10)
        defines->add(D_15b068b, D_15b303f);
}
