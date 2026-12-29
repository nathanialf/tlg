/* src/game/sndx/sndx_sine.cpp: the sound runtime's quarter sine (game region; docs/TARGETS.md).
 * derived name: the file's name is derived. */
#include "tlg_sndx_speakers00f0cdd0.h"
#include "tlg_types.h"

const float D_1522a70[257] = {
#include "gen/D_1522a70.inc"
};

/* derived name: the sine of `angle` (0x4000 a quarter turn), between the
 * table's steps. It has no address of its own: the link inlines it at every
 * call (FUN_00f0cca0's two, FUN_00f0cdd0's two, FUN_00f05cd0's two; D_1522a70's
 * readers, 0xf0cd2b, 0xf0ce84, 0xf05d87), as sndx_memory.cpp's compare. Out of
 * line at the compile, its products keep their written order in the callers
 * (0xf0cea1 adds the first speaker's two as written and multiplies the sum by
 * the level second). Both weights are made before the table is read: FUN_00f05cd0
 * converts `part` out of rbx (0xf05d80) and then forms the table's address in
 * it (0xf05d84) */
float quarterSine(u32 angle)
{
    if (angle >= kQuarter - 1)
        angle = kQuarter - 1;
    const u8 part = angle;
    const u32 step = angle >> 6;
    const float below = (0x100 - part) * (1.0f / 256.0f);
    const float above = part * (1.0f / 256.0f);
    return below * D_1522a70[step] + above * D_1522a70[step + 1];
}
