/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_direction.h"
#include "tlg_game_fixcamera.h"
#include "tlg_game_float4_operators.h"
#include "tlg_game_followcamera.h"
#include "tlg_game_frameturn.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

/* derived names: FUN_0061cd20 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_580f6a0(D_15cb5dd, false);
Name D_580f6a4(D_15cb5e6, false);

/* FUN_0061ca10: FollowCamera's slot 10 (tlg_game_followcamera.h): the rod set
 * from the source's point: its root the target's point, or the followed
 * node's without a target, raised by offsetY; its angles those of the
 * direction from the root to the point (this file's VECTOR_Z where the two
 * are one, 0x580f570), its length the distance between them */
// NONMATCHING: 785 bytes for 774, 12 of 159 instructions equal in place (linked mini, round 2982D, r830); from 0x61cad6 on
// every instruction is the base's. Left is the head: the base reads the node's point as one 16-byte value (0x61ca3f), here
// two 64-bit halves, clears the offset as integers (0x61ca62, 0x61ca6e) and stores root's y before r12 is made (0x61caa3).
void FollowCamera::slot10(const Source0061aeb0 *source)
{
    Float4A root = followed();
    root.unaligned() += Float4(0.0f, offsetY, 0.0f, 0.0f);
    aimFrame(frame70, root, source->unknown120);
}
