/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_frames013fb310.h"

/* derived names: FUN_011e4930 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad7240(D_15ca420, false);
Name D_5ad7244(D_15cb5dd, false);
Name D_5ad7248(D_15cb5e6, false);

/* derived name: slot 3 of the vtable at 0x16d6730 (tlg_game_object016d6730.h):
 * the model kept at +0x8, then every frame set of the poser made `frames`
 * frames long, the array's resize in line with this file's VECTOR_W
 * (FUN_014873b0's body, func_0128dc30.cpp, without its two values) */
// The base's loop is split on the frame count being 0 by the unit pipeline's
// LoopUnswitch (tools/patches/llvm-3.7.1-unswitch-01-whole-invariant-branch.patch).
void FUN_014741f0(FramePoser013fccf0 *self, FadeModel013d4610 *model,
                  unsigned frames) /* derived name */
{
    self->model = model;
    for (unsigned i = 0; i < self->count; ++i)
        self->sets.at(i).frames.resize(frames);
}
