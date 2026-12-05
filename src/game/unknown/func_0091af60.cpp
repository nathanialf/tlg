/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_types.h"
#include "tlg_game_vector.h"

/* derived names: FUN_0091af60 is this file's static initializer. It builds the
 * vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then the file's defaults record at
 * 0x5820200: sixteen four-float values of 1 and a mask of 0xffff after them.
 * FUN_009174c0 points at it where its argument's pointer at +0x30 is null;
 * FUN_00912740 reads it too. */

/* derived name: the record used where no other is given */
struct Defaults05820200 { /* derived name */

    Defaults05820200()
    {
        for (int i = 0; i < 16; ++i)
            values[i] = Float4(1.0f, 1.0f, 1.0f, 1.0f);
        mask = 0xffff;
        unknown108 = 0;
    }

    Float4 values[16]; /* +0x0 */
    u64 mask;          /* +0x100 */
    u64 unknown108;    /* +0x108 */
};

// NONMATCHING: the same instructions and size (392 bytes) in the module, scheduled apart: the base
// stores the mask pair (`vmovq`) and loads the ymm constant after the vector block's 17th store,
// the build loads the ymm constant first and stores the pair after (the pair after the values in
// program order keeps SLP's chunks of 16 whole; before them the chunks split)
Defaults05820200 D_5820200;
