/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_direction.h"
#include "tlg_game_fixcamera.h"
#include "tlg_game_followcamera.h"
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

Float4A FUN_00613130(Cameras057c9390 *cameras, const Float4A &offset); /* derived name */

/* FUN_0061ca10: FollowCamera's slot 10 (tlg_game_followcamera.h): the rod set
 * from the source's point: its root the target's point, or the followed
 * node's without a target, raised by offsetY; its angles those of the
 * direction from the root to the point (this file's VECTOR_Z where the two
 * are one, 0x580f570), its length the distance between them */
// NONMATCHING: 779 bytes for 774, 15 of 159 instructions equal in place (linked mini, round 2946D, r702). The base reads the
// node's point as one 16-byte value (0x61ca3f) and stores root's x and z again beside y (0x61ca92, 0x61caa3).
void FollowCamera::slot10(const Source0061aeb0 *source)
{
    const Object016b85e0 *node = target.get();
    Float4A root = node ? Float4A(node->unknown1c0.x, node->unknown1c0.y, node->unknown1c0.z,
                                  node->unknown1c0.w)
                        : FUN_00613130(cameras(), Float4A(0.0f, 0.0f, 0.0f, 0.0f));
    root.y += offsetY;
    frame70.unknown10 = root;
    const Float4A rod = source->unknown120 - frame70.unknown10;
    Frame0063399a frame;
    frame.unknown10 = frame70.unknown10;
    frame.unknown20 = lengthOf(rod);
    const Float4A direction = normalizedOr(rod, Float4A(VECTOR_Z));
    const float sine = -direction.y;
    const float pitch = asinf(sine < -1.0f ? -1.0f : (sine < 1.0f ? sine : 1.0f));
    const float yaw = atan2f(direction.x, direction.z);
    frame.unknown0 = Float4A(pitch, yaw, 0.0f, 1.0f);
    frame70 = frame;
}
