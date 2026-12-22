/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"

int FUN_00c0e250(FrameOwnerBase583950 *self, void *arg); /* derived name */

/* derived names: a callback that calls FUN_00c0e250 with its two arguments and
 * returns 0. FUN_00be6da0 stores its address (lea at 0xbe769e) into a table of
 * callbacks in the object it builds (four pointers at a time, by 32-byte
 * vector stores), as FUN_00525530 stores FUN_0058da00 and FUN_0058da10. */
int FUN_00c0e240(FrameOwnerBase583950 *self, void *arg) /* derived name */
{
    FUN_00c0e250(self, arg);
    return 0;
}
