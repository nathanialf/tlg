/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"

/* derived names: a callback that calls FUN_0058dae0 with its two arguments and
 * returns 0. FUN_00525530 stores its address (lea at 0x525852) into a table of
 * callbacks in the object it builds (four pointers at a time, by 32-byte
 * vector stores); the neighbouring callbacks take the same two pointers
 * (FUN_0058da20 reads +0x38 and +0x2c of the second and returns 0).
 * FUN_0058dae0 (leaf_0058dae0.cpp) runs the node's child with the owner's time
 * step scaled. */
struct ScaleNode58dae0; /* derived name: leaf_0058dae0.cpp */

void FUN_0058dae0(FrameOwner583950 *self, ScaleNode58dae0 *node); /* derived name */

int FUN_0058da00(FrameOwner583950 *self, ScaleNode58dae0 *node) /* derived name */
{
    FUN_0058dae0(self, node);
    return 0;
}
