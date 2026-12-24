/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */

/* derived names: a callback that keeps its third argument, a string, in the
 * file's own pointer at 0x57ca6b0 (a direct RIP-relative store: internal
 * linkage, docs/DECISIONS.md D17) and sets the counter at 0x57ca6b8 to 1,
 * the same body as leaf_01345f00.cpp's, one of the callbacks of the group
 * at 0x21c600 to 0x21c660 that mirrors the one at 0x1345f00 to 0x1345f60
 * (leaf_0021c620.cpp and its neighbours); FUN_0021c670 is the reader there
 * as FUN_01345f70 is at the other. The counter is defined with its reader
 * (a variable of this file that nothing here reads would have its store
 * dropped). The first two arguments are not read and their types not
 * traced. */
extern int D_57ca6b8;
static const char *D_57ca6b0;

void FUN_0021c600(void *, void *, void *value) /* derived name */
{
    D_57ca6b0 = static_cast<const char *>(value);
    D_57ca6b8 = 1;
}
