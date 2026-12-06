/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived name: the string table's hash of a text (tlg_hks_string.h's
 * hashString) as a function of its own, the length a 32-bit count */
u32 FUN_013aa820(const char *text, u32 length) /* derived name */
{
    return hashString(text, length);
}
