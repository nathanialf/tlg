/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */

/* derived names: a callback that keeps its third argument, a string, in the
 * file's own pointer at 0x57ca400 (a direct RIP-relative store: internal
 * linkage, docs/DECISIONS.md D17) and sets the counter at 0x57ca3f8 to 1.
 * FUN_01345f70 formats the two with "%s%d_abuf" (0x13464e1) and counts the
 * int up; the counter is defined with it (a variable of this file that
 * nothing here reads would have its store dropped). FUN_00218e80 stores its address (lea at
 * 0x21ba1d) with the number 1 in a 24-byte entry of the array it fills, as it
 * does FUN_01345f40's. The first two arguments are not read and their types
 * not traced. */
extern int D_57ca3f8;
static const char *D_57ca400;

void FUN_01345f00(void *, void *, const char *prefix) /* derived name */
{
    D_57ca400 = prefix;
    D_57ca3f8 = 1;
}
