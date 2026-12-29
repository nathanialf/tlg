/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016ad7a0.h"
#include "tlg_game_quaternion.h"
#include "tlg_game_rotation.h"
#include "tlg_game_rotationaxis.h"
#include "tlg_game_rotationfacing.h"
#include "tlg_game_unitdirection.h"
#include "tlg_simd.h"

/* FUN_00797500: slot 6 of the vtable at 0x16ad7a0 (the word at 0x16ad7e0): after the base's reset and
 * the body's, where the body's tracker holds a record of its path: the first link set to it, and the
 * start's rotation relative to the one that faces the path's direction there, taken relative to the
 * turn at +0xb0, is the one at +0xc0. The turn is a quarter to the side the start faces, none, or a
 * half, by the body's int at +0x1c18 */
void Object016ad7a0::slot6(const Start00774760 *start)
{
    Object00774560::slot6(start);
    unknown24.unknown0 = 1;
    unknown24.unknown4 = 1;
    unknown24.unknown8 = 1;
    unknown24.unknownc = 1;
    unknown24.requested = 1;
    unknown24.unknown24 = 1;
    unknown24.unknown28 = 1;
    unknown24.unknown2c = 1;
    unknown70->unknownc8 = 0;
    const int first = unknown68->unknownb08; /* derived name */
    unknown68->bodyc00.get()->setTargetFilter(first);
    const int second = unknown68->unknownb0c; /* derived name */
    unknown68->bodyc00.get()->setNonContactGroup(second);
    const Part00799560 &part = unknown68->part4f80;
    if (!part.tracker.values.isSet)
        return;
    const int index = part.tracker.values.index;
    const PathPoint00b0bbf0 &point = part.way.edges[index];
    Float4A place;
    _mm_store_ps(&place.x, static_cast<const Float4Data &>(part.tracker.unknown0).vector());
    FUN_00797b10(&point, place);
    Float4A direction;
    const float distance = link100.distance;
    FUN_007a5d90(&direction.x, &part.way.edges[0], index, 1, 0, part.unknown5c, distance);
    const Float4A facing = rotationFacing(Float4(direction.x, 0.0f, direction.z, 0.0f));
    const Quaternion &rotation = start->rotationd0;
    switch (unknown68->State) {
    case 17: {
        const Float4A side =
            rightOf(rotationFacing(Float4(point.direction.x, 0.0f, point.direction.z, 0.0f)));
        const Float4A front = frontOf(rotation);
        unknownb0 = rotationY(dot(side, front) >= 0.0f ? 90.0f : -90.0f).xyzw;
        break;
    }
    case 18:
        unknownb0 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        break;
    case 19:
        unknownb0 = rotationY(180.0f).xyzw;
        break;
    }
    const Float4A &before = unknownb0;
    unknownc0 = product(product(Float4A(-facing.x, -facing.y, -facing.z, facing.w), rotation.xyzw),
                        Float4A(-before.x, -before.y, -before.z, before.w));
    unknown160 = 0;
    unknown170 = 0;
}
