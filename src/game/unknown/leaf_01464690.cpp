/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_localframe.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: two points and two lists of four, each pair measured in a frame's space
 * (FUN_0119aa00 calls it twice); not traced further */
struct Pairs01464690 { /* derived name */
    void FUN_01464690(const Frame016c1128 &frame);

    float fromHeight;                /* +0x0 */
    float toHeight;                  /* +0x4 */
    Array05943280<float> lengths;    /* +0x8 */
    Array05943280<float> heights;    /* +0x20 */
    float pitch;                     /* +0x38: in degrees */
    Float4A from;                    /* +0x40 */
    Float4A to;                      /* +0x50 */
    Array05943280<Float4A> fromList; /* +0x60 */
    Array05943280<Float4A> toList;   /* +0x78 */
};

/* derived name: a point in the frame's space: less the frame's position, turned back by its rotation
 * (four sites here: 0x14646c0, 0x146471a, 0x14647fd, 0x146483d) */
static inline Float4 pointUnder(const Frame016c1128 &frame, const Float4A &point)
{
    Float4A moved(point.x - frame.unknown0.x, point.y - frame.unknown0.y,
                  point.z - frame.unknown0.z, point.w);
    FUN_0135b050(&frame.unknown10, &moved);
    return Float4(moved.x, moved.y, moved.z, moved.w);
}

/* the length between each pair of the lists and the first one's height; then the two points' own
 * heights and the pitch of the way from the second to the first, 0 when they are in one place */
// NONMATCHING: 748 bytes for 748, 127 of 170 instructions in place (round 2932F, a mini). Left:
// the w lane of each point is stored behind the subtractions, where the base stores it ahead of
// them (0x14646e4, 0x1464747, 0x1464813, 0x146486d), and the first point is put away in another
// order (0x1464729). The point copied whole and its three lanes moved afterwards stores w ahead,
// but gives 121 of 170
void Pairs01464690::FUN_01464690(const Frame016c1128 &frame)
{
    for (int i = 0; i < 4; ++i) {
        const Float4 first = pointUnder(frame, fromList.at(i));
        const Float4 second = pointUnder(frame, toList.at(i));
        const float x = first.x - second.x;
        const float y = first.y - second.y;
        const float z = first.z - second.z;
        lengths.at(i) = sqrtf(x * x + y * y + z * z);
        heights.at(i) = first.y;
    }
    const Float4 first = pointUnder(frame, from);
    const Float4 second = pointUnder(frame, to);
    fromHeight = first.y;
    toHeight = second.y;
    const float x = first.x - second.x;
    const float y = first.y - second.y;
    const float z = first.z - second.z;
    float angle = 0.0f;
    if (sqrtf(x * x + y * y + z * z) >= 1e-10f)
        angle = atan2f(y, sqrtf(x * x + z * z)) * 57.29578f;
    pitch = angle;
}
