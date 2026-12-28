/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_stretch003df1b0.h"

/* derived names: what slot 3 is handed: the path, the length of a step
 * along it and the width under which a stretch of it is narrow */
struct Context003df1b0 {      /* derived name */
    PathPoints003df1b0 *path; /* +0x0 */
    float step;               /* +0x8 */
    float width;              /* +0xc */
};

/* derived names: slot 3 of the vtable at 0x16a8f10 (its pointer at
 * 0x16a8f28): once (the state 2 after it), each narrow stretch of the
 * path (the two widths' sum under the context's width), from its first
 * narrow point to its last, is added through FUN_003ded50 when the wide
 * points after it have come to two lengths of the step, and the last one
 * when the path ends in it; each stretch keeps the width. Returns 2. */
int FUN_003df1b0(Object003df1b0 *self, void *, const Context003df1b0 *context)
{
    if (self->state != 2) {
        PathPoints003df1b0 *path = context->path;
        const unsigned count = path->count;
        if (count != 0) {
            int narrow = 0;
            float wide = 0.0f;
            int first = 0;
            unsigned i = 0;
            int last = 0;
            for (; i < count; ++i) {
                const PathPoint &point = path->at(i);
                const float width = point.leftWidth + point.rightWidth;
                if (!narrow) {
                    if (width < context->width) {
                        narrow = 1;
                        first = i;
                    }
                } else if (width >= context->width) {
                    wide += context->step;
                    if (wide >= 2.0f) {
                        Stretch003df1b0 *stretch = FUN_003ded50(self, path, first, last);
                        narrow = 0;
                        wide = 0.0f;
                        if (stretch)
                            stretch->width = context->width;
                    }
                } else {
                    last = i;
                }
            }
            if (narrow) {
                Stretch003df1b0 *stretch = FUN_003ded50(self, path, first, path->count - 1);
                if (stretch)
                    stretch->width = context->width;
            }
        }
        self->state = 2;
    }
    return 2;
}
