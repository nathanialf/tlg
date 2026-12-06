/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_shared.h"

/* derived names: eight references to shared objects copied as one block (two
 * 32-byte loads, then two stores: 0x14990db) */
struct Colors014990c0 { /* derived name */
    Shared00901550 *color[8];
};

/* derived names: the object the targets are handed to: a count at +0x4484,
 * the eight references at +0x4488 and one more at +0x44d0, each followed by
 * a byte set when it is written. Nothing else of it is traced. */
struct Device014990c0 { /* derived name */

    void setTargets(int count, const Colors014990c0 &colors,
                    Shared00901550 *depth) /* derived name */
    {
        colorCount = count;
        this->colors = colors;
        colorsSet = true;
        this->depth = depth;
        depthSet = true;
    }

    u8 unknown0[0x4484];
    int colorCount;        /* +0x4484 */
    Colors014990c0 colors; /* +0x4488 */
    bool colorsSet;        /* +0x44c8 */
    Shared00901550 *depth; /* +0x44d0 */
    bool depthSet;         /* +0x44d8 */
};

/* derived names: a local of FUN_0130b300, FUN_01310920 and FUN_01496c10 (at
 * rbp-0x280 in each): a device, eight references and one more */
struct Targets014990c0 { /* derived name */
    void restore();      /* derived name */

    Device014990c0 *device; /* +0x0 */
    Colors014990c0 colors;  /* +0x8 */
    Shared00901550 *depth;  /* +0x48 */
};

/* FUN_014990c0: the nine references handed back to the device as its eight
 * targets and the ninth, then each dropped in order; the pointers are left
 * as they are */
void Targets014990c0::restore()
{
    device->setTargets(8, colors, depth);
    for (int i = 0; i < 8; ++i) {
        if (colors.color[i])
            colors.color[i]->release();
    }
    if (depth)
        depth->release();
}
