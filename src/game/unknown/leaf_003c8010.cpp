/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object005155c0.h"

/* derived names: an object of the functions that call FUN_003c8010
 * (FUN_0039de50 and others, not traced): the counted object at +0x118 a
 * copy's empty reference takes. The rest is not traced. */
struct Owner003c8010 { /* derived name */
    u8 unknown0[0x118];
    Object016b9108 *default118; /* +0x118 */
};

/* derived names: the source's state copied into the destination: what
 * FUN_005155c0 copies, then the fields after it, the last seven only when
 * `partial` is zero; a destination left with no object at +0x400 takes the
 * owner's */
void FUN_003c8010(Owner003c8010 *self, Object005155c0 *source, Object005155c0 *destination,
                  int partial) /* derived name */
{
    FUN_005155c0(destination, source, &source->count268, 0);
    destination->unknown2d0 = source->unknown2d0;
    destination->unknown2e0 = source->unknown2e0;
    destination->unknown2f0 = source->unknown2f0;
    destination->unknown300 = source->unknown300;
    destination->unknown330 = source->unknown330;
    destination->unknown334 = source->unknown334;
    destination->unknown33c = source->unknown33c;
    destination->unknown338 = source->unknown338;
    if (!partial) {
        destination->unknown3a8 = source->unknown3a8;
        destination->unknown3a4 = source->unknown3a4;
        destination->unknown3a0 = source->unknown3a0;
        destination->unknown3ac = source->unknown3ac;
        destination->unknown3b0 = source->unknown3b0;
        destination->unknown3b4 = source->unknown3b4;
        destination->unknown3c0 = source->unknown3c0;
    }
    if (!destination->held400.get())
        destination->held400.set(self->default118);
}
