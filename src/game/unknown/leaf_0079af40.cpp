/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016ad930.h"
#include "tlg_game_pointrotation.h"
#include "tlg_game_pose0102fae0.h"
#include "tlg_game_quaternion.h"
#include "tlg_game_rotation.h"
#include "tlg_game_rotationaxis.h"
#include "tlg_game_rotationfacing.h"
#include "tlg_game_unitdirection.h"
#include "tlg_simd.h"

/* FUN_0079af40: slot 6 of the vtable at 0x16ad930 (the word at 0x16ad970): after the base's reset and
 * the body's, where the body's tracker holds a point of its path: the first link set to it, and the
 * start's rotation relative to the one that faces the way a holder stands off to there, taken relative
 * to the turn at +0xb0, is the one at +0xc0; the start's point moved by what lies between the tracked
 * place and the turned joint is the one at +0xd0. The turn is none or a half, or a quarter to either
 * side, by where the start faces and the body's int at +0x1c18 */
// NONMATCHING: 2,166 bytes of the base's 2,148, 154 of its 415 instructions in place, the first
// difference at 0x79af4d (the frame, 0x148 for 0x158); not equal: a word of the base's frame that
// holds the facing's w (0x79b2aa, 0x79b644; inferred: the last lane of a 16-byte object ours lacks),
// the registers around it, and the order of two products (0x79b5ac, 0x79b5d2)
void Object016ad930::slot6(const Start00774760 *start)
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
    const TrackerB0079c700 &tracker =
        start->unknown58 && start->unknown58->unknown120 == 1 ? body->trackerB2 : body->trackerB1;
    if (!tracker.unknown30)
        return;
    const int index = tracker.unknown44;
    const PathPoint00b0bbf0 &point = body->part5120.way.edges[index];
    const s16 joint = start->skeleton.jointIndex(namefc);
    Float4A sampling;
    _mm_store_ps(
        &sampling.x,
        static_cast<const Float4Data &>((start->transforms + joint)->transform.position).vector());
    const Float4 place(tracker.unknown0.unaligned());
    FUN_0079b7b0(&point, place);
    const Part0079af40 &part = unknown68->part5120;
    const Float4A facing =
        rotationFacing(FUN_007a5f70(part.way.edges, index, 1, 0, part.unknown5c, link100.distance));
    const Quaternion &rotation = start->rotationd0;
    Float4A turned;
    FUN_01343bb0(&turned, sampling, rotation.xyzw);
    const Vector0077bac0 tracked(place.x, place.y, place.z);
    switch (unknown68->State) {
    case 24:
        unknownb0 =
            rotationY(dot(rightOf(facing), frontOf(rotation)) >= 0.0f ? 90.0f : -90.0f).xyzw;
        break;
    case 22:
    case 23:
        unknownb0 = rotationY(dot(frontOf(facing), frontOf(rotation)) >= 0.0f ? 0.0f : 180.0f).xyzw;
        break;
    }
    const Float4A &before = unknownb0;
    unknownc0 = product(product(conjugate(facing), rotation.xyzw), conjugate(before));
    const Float4A &from = start->pointe0;
    unknownd0 = Float4A(turned.x - tracked.x + from.x, turned.y - tracked.y + from.y,
                        turned.z - tracked.z + from.z, from.w);
    unknown160 = 0;
    unknown164 = 1;
}
