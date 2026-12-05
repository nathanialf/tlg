/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_format01327490.h"
#include "tlg_libc.h"

/* derived names: copies the 16 bytes its second argument points to over its
 * first (vmovups); its pointer at 0x16c5540 is in a table of function pointers
 * (0x16c5500 to 0x16c5580 all functions, 0x1327b60 to 0x1328ef0), counted from
 * the vtable at 0x16c3c80 stored by FUN_01325f10 FUN_01326700 it would be slot
 * 790. The record's type is not traced. */
void FUN_01328770(float *destination, const u32 *source, const Format01327490 *) /* derived name */
{
    memcpy(destination, source, 16);
}
