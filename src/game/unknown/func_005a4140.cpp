/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"
#include "tlg_game_array.h"
#include "tlg_game_ragdollparameters0135b640.h"

/* derived names: FUN_005a4140 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then one name from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_1585712[30];

Name D_57fc988(D_1585712, false);

/* derived names: every element of the array made anew, the array's block
 * and count read again for each (`mov rsi, [rdi]` in the loop, `cmp eax,
 * [rdi+8]` at its end) */
void FUN_0135b560(Array05943280<Element0135b560> &elements) /* derived name */
{
    for (unsigned i = 0; i < elements.size(); ++i)
        new (&elements[i]) Element0135b560;
}

/* derived names: every element of the array made as a copy of the value at
 * the same index of `values` */
void FUN_0135c240(Array05943280<Element0135b560> &elements,
                  const Element0135b560 *values) /* derived name */
{
    for (unsigned i = 0; i < elements.size(); ++i)
        new (&elements[i]) Element0135b560(values[i]);
}
