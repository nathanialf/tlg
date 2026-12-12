/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_entry0057aea0.h"

/* derived names: four words (-1, -1, 0, 0) and 23 records (tlg_game_entry0057aea0.h); the
 * records at +0x198, +0x320 and +0x4a8 (the 8th, 15th and 22nd) start at 1.0f. Two of these
 * sit in Object016ab5d0 (its constructor calls this one at 0x548e27 and 0x548f38). What the
 * records are is not traced: the grouping below is the one the three values give. */
struct Record013597c0 /* derived name */
{
    Record013597c0();

    int unknown0;                /* +0x0 */
    int unknown4;                /* +0x4 */
    int unknown8;                /* +0x8 */
    int unknownc;                /* +0xc */
    Entry0057aea0 unknown10[7];  /* +0x10 */
    Entry0057aea0 unknown198;    /* +0x198 */
    Entry0057aea0 unknown1d0[6]; /* +0x1d0 */
    Entry0057aea0 unknown320;    /* +0x320 */
    Entry0057aea0 unknown358[6]; /* +0x358 */
    Entry0057aea0 unknown4a8;    /* +0x4a8 */
    Entry0057aea0 unknown4e0;    /* +0x4e0 */
};

/* FUN_013597c0 */
Record013597c0::Record013597c0()
    : unknown0(-1), unknown4(-1), unknown8(0), unknownc(0), unknown198(1.0f), unknown320(1.0f),
      unknown4a8(1.0f)
{
}
