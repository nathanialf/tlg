/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_frames013fb310.h"

/* derived names: 0x90 bytes, two of them at +0x1540 and +0x15d0 of the object
 * FUN_011965f0 builds: two arrays of four values and two of four vectors
 * made zero, each made four long by its constructor (FUN_0145fbf0); the
 * values' type and the other fields are not traced */
struct Object0145fbf0 { /* derived name */
    Object0145fbf0();

    void *unknown0;                              /* +0x0 */
    Array01343a80<float> first;                  /* +0x8 */
    Array01343a80<float> second;                 /* +0x20 */
    int unknown38;                               /* +0x38 */
    ZeroVector013ef6b0 unknown40;                /* +0x40 */
    ZeroVector013ef6b0 unknown50;                /* +0x50 */
    Array01343a80<ZeroVector013ef6b0> vectors60; /* +0x60 */
    Array01343a80<ZeroVector013ef6b0> vectors78; /* +0x78 */
};

/* FUN_0145fbf0: the arrays made four long, then the values of both set to
 * zero */
Object0145fbf0::Object0145fbf0() : unknown0(0), unknown38(0)
{
    first.resize(4);
    second.resize(4);
    vectors60.resize(4);
    vectors78.resize(4);
    for (int i = 0; i < 4; i++) {
        second[i] = 0.0f;
        first[i] = 0.0f;
    }
}
