/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b6bc8.h"

/* derived names: a virtual method (its address at 0x16b2318 in
 * .data.rel.ro, the vtable at 0x16b22e0 of leaf_00a64370.cpp's class):
 * once the subtitles' object at +0x98 has made a subtitle (its +0x8, the
 * byte at +0xa0), runs FUN_00b72f70 on it unless the int at +0x1bc of the
 * object the pointer at 0x5938c40 holds is set, then FUN_00b738b0 on it, a
 * tail call. */
struct Object05938c40 { /* derived name */
    u8 unknown0[0x1bc];
    int unknown1bc; /* +0x1bc */
};

extern Object05938c40 *D_5938c40;

struct Object00a646f0 { /* derived name */
    u8 unknown0[0x98];
    Object016b6bc8 subtitles; /* +0x98 */
};

void FUN_00a646f0(Object00a646f0 *self) /* derived name */
{
    if (self->subtitles.loaded()) {
        if (!D_5938c40->unknown1bc)
            self->subtitles.FUN_00b72f70();
        self->subtitles.FUN_00b738b0();
    }
}
