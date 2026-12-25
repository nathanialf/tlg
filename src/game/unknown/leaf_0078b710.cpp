/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ad480.h"

/* derived names: slot 11 of the vtable at 0x16ad480: while slot 22 says so,
 * the body's int at +0x1330 and its values at +0x1390, +0x13a0 and +0x13c0 to
 * +0x13f0 are copied to the record at +0x1e8 (the body and the record read
 * again for each), which is then handed to FUN_00206df0 */
void Object016ad480::slot11(Pose0077bac0 *)
{
    if (slot22()) {
        unknown1e8.get()->unknown120 = unknown68->unknown1330;
        unknown1e8.get()->unknown130 = unknown68->unknown1390;
        unknown1e8.get()->unknown140 = unknown68->unknown13a0;
        unknown1e8.get()->unknown150 = unknown68->unknown13c0;
        unknown1e8.get()->unknown160 = unknown68->unknown13d0;
        unknown1e8.get()->unknown170 = unknown68->unknown13e0;
        unknown1e8.get()->unknown180 = unknown68->unknown13f0;
        FUN_00206df0(unknown1e8.get());
    }
}

/* derived names: slot 15 of the vtable at 0x16ad480: both records set
 * back, the object at +0x2e0 reset (FUN_00214e10) and the reference at
 * +0x650 emptied */
// NONMATCHING: 495 bytes as the base, every store as the base's; the
// vector (1, 0, 0, 0) of the first matrix is loaded (`vmovss xmm2, [pool]`)
// where the base builds it as integers (`mov eax, 0x3f800000; vmovd xmm2,
// eax`). The matrix copied from an identity constant (integer stores) moves
// SLP's 16-store chunks: a static constant gives +0x29c as the base's, then
// +0x2b8..+0x2c4 as one vector; an extern one folded at the link, one 8-wide
// vector at +0x29c
void Object016ad480::slot15(Pose0077bac0 *)
{
    unknown250.reset();
    unknown5a0.reset();
    FUN_00214e10(&unknown2e0);
    unknown650.clear();
}
