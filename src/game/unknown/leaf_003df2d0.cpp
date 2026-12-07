/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_debugtext.h"
#include "tlg_game_pathpoint.h"
#include "tlg_game_string01331840.h"

/* derived names: a stretch of the entry array of Object016c7770
 * (leaf_003dec30.cpp's Entry016c7770) as slot 5 sees it: the path's points
 * at +0x30, their count at +0x38 and the width it was found under at +0x3c
 * (FUN_003df1b0 sets it) */
struct Stretch003df2d0 { /* derived name */
    u8 unknown0[0x30];
    PathPoint *points; /* +0x30 */
    unsigned count;    /* +0x38 */
    float width;       /* +0x3c */
};

/* derived names: the object of the vtable at 0x16a8f10 as slot 5 sees it:
 * the stretches at +0x10 and their count at +0x1c */
struct Object003df2d0 { /* derived name */
    u8 unknown0[0x10];
    Stretch003df2d0 *stretches; /* +0x10 */
    u8 unknown18[0x4];
    unsigned count; /* +0x1c */
};

/* derived names: slot 5 of the vtable at 0x16a8f10 (its pointer at
 * 0x16a8f40): the sine of the angle the fourth argument points to taken
 * (2.3 times it; the result is not used), then for each stretch its message
 * formatted (not shown) and the two widths' sum of each of its points drawn
 * there. Class and method unknown. */
void FUN_003df2d0(Object003df2d0 *self, void *, void *, const float *angle) /* derived name */
{
    sin(*angle * 2.3f);
    const unsigned count = self->count;
    for (unsigned i = 0; i < count; ++i) {
        const Stretch003df2d0 &stretch = self->stretches[i];
        String01331840 text;
        FUN_01331840(&text, "Very narrow navmesh space is detected ! %.1fm width need",
                     stretch.width);
        const unsigned points = stretch.count;
        for (unsigned j = 0; j < points; ++j) {
            const PathPoint &point = stretch.points[j];
            FUN_00205720(point.position, TextStyle00205810(0x90ff4500, 1.0f), 0, "%.2f",
                         point.leftWidth + point.rightWidth);
        }
    }
}
