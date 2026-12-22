/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0143e060.h"
#include "tlg_game_localframe.h"

/* derived name: a point moved by an offset, its w kept: the offset is read
 * first (0x145ab74 and 0x145ab92: the first frame's position is the loaded
 * operand and the second's the one added from memory) */
static inline Float4A moved(const Float4A &point, const Float4A &offset) /* derived name */
{
    return Float4A(offset.x + point.x, offset.y + point.y, offset.z + point.z, point.w);
}

/* derived name: a point's x, y and z scaled, its w kept */
static inline Float4A scaled(const Float4A &point, float scale) /* derived name */
{
    return Float4A(point.x * scale, point.y * scale, point.z * scale, point.w);
}

/* derived name: a point given in a frame's space, out of it: the offset one
 * vector of the pool (0x145aba7, 0x145abd5), turned in a slot of the
 * helper's own (both at [rbp-0x40]), then moved to the frame's position */
static inline Float4A pointOf(const Frame016c1128 &frame, const Vector4 &offset) /* derived name */
{
    Float4A point;
    _mm_store_ps(&point.x, offset.v);
    FUN_0134b990(&frame.unknown10.xyzw, &point);
    return moved(frame.unknown0, point);
}

/* derived names: the current link made from the keys' frames: its first
 * frame key 6's, its second key 2's; key 0's frame relative to the second
 * kept at +0xf0; and the link's point the mean of four: the two frames'
 * positions and a point 1.39 along the x axis of each, back along the first's
 * and forth along the second's */
void Object016d6430::FUN_0145a9f0() /* derived name */
{
    links.at(current).first = frames40.at(6);
    links.at(current).second = frames40.at(2);
    framef0 =
        underParent(offsetFrom(frames40.at(0), links.at(current).second), links.at(current).second);

    const int index = current;
    Vec4 &middle = links.at(index).vector.v; /* derived name */
    const Float4A mean =
        scaled(moved(moved(moved(links.at(index).first.unknown0, links.at(index).second.unknown0),
                           pointOf(links.at(index).first, Vector4(-1.3913406f, 0.0f, 0.0f, 1.0f))),
                     pointOf(links.at(index).second, Vector4(1.3913406f, 0.0f, 0.0f, 1.0f))),
               0.25f);
    lane(middle, 0) = mean.x;
    lane(middle, 1) = mean.y;
    lane(middle, 2) = mean.z;
    lane(middle, 3) = mean.w;
}
