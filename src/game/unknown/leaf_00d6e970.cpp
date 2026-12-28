/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00d6eeb0.h"
#include "tlg_game_object016bda38.h"

/* derived names: the function at 0x16baab8 (+0x70 from the vtable stored at
 * 0x16baa48): empties the image it is given (FUN_00d6e9b0), then unless the image's third flag is
 * set, passes the record at +0x38 of the object the pointer at 0x5938c40 holds, 0, the image's name
 * and 1 to FUN_00d44120 (as FUN_00d6e930, leaf_00d6e930.cpp). The object itself is not read; its
 * class is not traced. */
int FUN_00d44120(Member05938c40_38 *record, Object016b9108 **found, const Name &entry,
                 int mode);              /* derived name */
void FUN_00d6e9b0(Object00d6eeb0 *self); /* derived name */

struct Object00d6e970; /* derived name */

// NONMATCHING: the base calls FUN_00d44120 and returns (no sibling call) where the build tail-calls it; nothing in the bytes shows what kept the call from being marked tail (an escaping local removed after TailCallElim would): open
void FUN_00d6e970(Object00d6e970 *, Object00d6eeb0 *image) /* derived name */
{
    FUN_00d6e9b0(image);
    if (image->flag2) {
        return;
    }
    FUN_00d44120(D_5938c40->unknown38, 0, image->name, 1);
}
