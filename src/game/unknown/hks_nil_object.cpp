/* src/game/unknown/: game-region data (0x1a3e00 and up; docs/TARGETS.md) whose translation unit is not known. */
#include "tlg_hks.h"

/* derived name (the unit): the script VM's nil object, what a lookup that
 * finds nothing reads (getKey, tlg_hks.h). Sixteen zero bytes at 0x1557370.
 * No function of the VM reads it directly: every read goes through an
 * address phi (lea of it or of its word at +8), and its tag's load is folded
 * to 0 only at the link (FUN_00dc74e0's no-table path, 0xdc75be): it is
 * defined here, in a unit that does not read it. */
const HksObject D_1557370 = {};
