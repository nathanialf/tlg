/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_direction.h"
#include "tlg_math.h"

/* derived names: the element of an array appended to by FUN_004bcc80 (0x4bccb3, 0x4bcd96, 0x4bcdcd) and FUN_004c1910 (0x4c4a12, 0x4c4a21, 0x4c55b6):
 * one 16-byte aligned point copied lane by lane; the fields are not traced */
struct Point004cd860 { /* derived name */
    Float4A value;     /* +0x0 */
};

/* FUN_004cd860: the append (the count raised, the block grown when it is
 * full, then the element's copy) */
template void Array05943280<Point004cd860>::push(const Point004cd860 &);

/* derived names: a path of points FUN_004c1910 builds: the index of the
 * point it stands on (+0x0) and the distance into it (+0x4) FUN_004bcde0
 * walks, the points from +0x8 */
struct Path004bcc80 /* derived name */
{
    int index;                           /* +0x0 */
    float distance;                      /* +0x4 */
    Array05943280<Point004cd860> points; /* +0x8 */

    void addCurve(const Point004cd860 &start, const Point004cd860 &control1,
                  const Point004cd860 &control2, const Point004cd860 &end); /* derived name */
    void advance(Point004cd860 &point, bool &end, float step);              /* derived name */
};

/* derived name: FUN_004bcc80: a cubic Bezier curve appended as 18 points:
 * the start, 16 points between at t = i / 17 (their w the start's), the
 * end. A point between is the start scaled, w kept, then the other three
 * scaled and all four added lane by lane, the controls first and the start
 * last (0x4bcd58 to 0x4bcd7c). The three product vectors are inferred: the
 * products all stand ahead of the sums (0x4bcd0b to 0x4bcd52) */
void Path004bcc80::addCurve(const Point004cd860 &start, const Point004cd860 &control1,
                            const Point004cd860 &control2, const Point004cd860 &end)
{
    points.push(start);
    for (unsigned i = 1; i < 17; ++i) {
        float t = i / 17.0f;
        float s = 1.0f - t;
        float b0 = s * s * s;
        float b1 = 3.0f * s * s * t;
        float b2 = 3.0f * s * (t * t);
        float b3 = t * t * t;
        Point004cd860 point = {start.value * b0};
        Float4A first = control1.value * b1;
        Float4A second = control2.value * b2;
        Float4A last = end.value * b3;
        point.value = Float4A(first.x + second.x + last.x + point.value.x,
                              first.y + second.y + last.y + point.value.y,
                              first.z + second.z + last.z + point.value.z, point.value.w);
        points.push(point);
    }
    points.push(end);
}

/* derived name: FUN_004bcde0: the point a step further along the path:
 * from the point at index and the distance into its segment (a share of
 * the segment, 0 to 1), whole segments passed while the step reaches past
 * their end (the index raised, the distance cleared), then the point that
 * far into the segment, its w the segment end's; end set when the last
 * point is reached (that point answered), and a path of no points answers
 * the origin with w 1 */
void Path004bcc80::advance(Point004cd860 &point, bool &end, float step)
{
    if (points.size() == 0) {
        end = true;
        point.value = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        return;
    }
    end = false;
    int last = (int)points.size() - 1;
    while (index < last) {
        const Point004cd860 *segment = points.begin() + index;
        Float4A from = segment[0].value;
        Float4A to = segment[1].value;
        float x = to.x - from.x;
        float y = to.y - from.y;
        float z = to.z - from.z;
        float length = sqrtf(x * x + y * y + z * z);
        float left = (1.0f - distance) * length;
        if (length != 0.0f && step < left) {
            distance += step / length;
            break;
        }
        distance = 0.0f;
        ++index;
        step -= left;
    }
    end = index >= last;
    if (end) {
        point = points.begin()[(int)(points.size() - 1)];
        return;
    }
    const Point004cd860 *segment = points.begin() + index;
    Float4A from = segment[0].value;
    Float4A to = segment[1].value;
    float x = (to.x - from.x) * distance;
    float y = (to.y - from.y) * distance;
    float z = (to.z - from.z) * distance;
    point.value = Float4A(from.x + x, from.y + y, from.z + z, to.w);
}
