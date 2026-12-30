/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016ace40.h"
#include "tlg_game_path00b0bbf0.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_pose0102fae0.h"
#include "tlg_game_quaternion.h"
#include "tlg_game_rotation.h"
#include "tlg_game_rotationaxis.h"
#include "tlg_game_rotationfacing.h"
#include "tlg_simd.h"

/* FUN_007762c0: slot 6 of the vtable at 0x16ace40 (the word at 0x16ace80). After the base's reset
 * and the body's, where the body's tracker holds a point of its path: the first link set to it. The
 * rotation that faces the way a holder stands off to there, the path's own direction up, is taken
 * off the start's rotation, and what is left, relative to the turn at +0xb0, is kept at +0xc0. The
 * start's point moved by what lies between the tracked place and the turned joint is kept at +0xd0.
 * The turn is none or a half, by whether the start faces the same way */
void Object016ace40::slot6(const Start00774760 *start)
{
    Object00774560::slot6(start);
    unknown24.unknown4 = 1;
    unknown24.unknown8 = 1;
    unknown24.unknownc = 1;
    unknown24.requested = 1;
    unknown24.unknown24 = 1;
    unknown70->unknownc8 = 0;
    unknown68->bodyc00.get()->setTargetFilter(0);
    const int second = unknown68->unknownb0c; /* derived name */
    unknown68->bodyc00.get()->setNonContactGroup(second);
    CustomProxyExt *body = unknown68;
    if (!body->trackerA.unknown0)
        return;
    const int index = body->trackerA.unknown2c;
    const PathPoint00b0bbf0 &point = body->part5080.way.edges[index];
    const s16 joint = start->skeleton.jointIndex(namefc);
    Float4A sampling;
    _mm_store_ps(
        &sampling.x,
        static_cast<const Float4Data &>((start->transforms + joint)->transform.position).vector());
    Float4A place;
    _mm_store_ps(&place.x, static_cast<const Float4Data &>(body->trackerA.unknown10).vector());
    FUN_00776990(&point, &place);
    const Float4 front = FUN_007a5f70(unknown68->part5080.way.edges, index, 1, 0,
                                      unknown68->part5080.unknown54, link100.distance);
    Float4A up;
    FUN_007a5d90(&up.x, unknown68->part5080.way.edges, index, 1, 0, unknown68->part5080.unknown54,
                 link100.distance);
    const Float4A facing = rotationFacing(front, up);
    const Quaternion &rotation = start->rotationd0;
    Float4A turned;
    FUN_01343bb0(&turned, sampling, rotation.xyzw);
    unknownb0 = rotationY(dot(frontOf(facing), frontOf(rotation)) >= 0.0f ? 0.0f : 180.0f).xyzw;
    unknownc0 = product(product(conjugate(facing), rotation.xyzw), conjugate(unknownb0));
    const Float4A &from = start->pointe0;
    unknownd0 = Float4A(turned.x - place.x + from.x, turned.y - place.y + from.y,
                        turned.z - place.z + from.z, from.w);
    unknown160 = 0;
    unknown164 = 1;
}
