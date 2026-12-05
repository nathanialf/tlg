/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

/* derived names: FUN_010d2680 (the only caller) calls this three times, once
 * per entry of the reach table at +0x2c0 (index 0, 1, 2), with the two
 * direction vectors FUN_010d3880 has just written. The position is projected
 * on the frame's plane and expressed in the frame's two axes; each segment of
 * the list is expressed in the 2D basis of the projected forward direction
 * (along it in y, across it in x), clipped to y > 0.01 and to the reach
 * circle, and the end seen at the widest angle (x / y) over all segments is
 * the answer: the position moved by forward * y + side * x. */
struct Object010d2680 /* derived name */
{
    char unknown0[0x2c0];
    float reach[3]; /* +0x2c0, derived name: by index */
};

struct FrameVector010d3b10 /* derived name */
{
    float x, y, z, w;
};

struct Frame010d3b10 /* derived name */
{
    FrameVector010d3b10 plane;  /* +0x0: normal and offset */
    FrameVector010d3b10 axisY;  /* +0x10 */
    FrameVector010d3b10 axisX;  /* +0x20 */
    FrameVector010d3b10 origin; /* +0x30 */
};

struct Point2 /* derived name */
{
    Point2() {}

    Point2(float x, float y) : x(x), y(y) {}

    float x, y;
};

struct Segment010d3b10 /* derived name */
{
    Point2 start; /* +0x0 */
    Point2 end;   /* +0x8 */
};

// NONMATCHING: 284 instructions against the base's 304; residual: the base keeps the clipped ends as
// <2 x i32> (pmovzxdq) up to the clip's merge and as i32 pairs in general registers after the circle (four
// GPRs, cmova on them, the result in r14d/r8d), where SLP vectorizes the later merges here.
// Round 679C: returns int (the base's entry `xor eax, eax` and `mov eax, 1` at the end, its callers'
// `test eax, eax`): 285 instructions, 1293 bytes (bool: 284, 1261), the 0 and the 1 the base's.
int FUN_010d3b10(const Object010d2680 *self, unsigned index, unsigned count,
                 const Segment010d3b10 *segments, const Frame010d3b10 *frame,
                 const FrameVector010d3b10 *position, float forwardX, float forwardY,
                 float forwardZ, float sideX, float sideY, float sideZ,
                 FrameVector010d3b10 *out) /* derived name */
{
    const FrameVector010d3b10 &n = frame->plane;
    float distance = n.x * position->x + n.y * position->y + n.z * position->z + n.w;
    float scale = 1.0f / (n.x * n.x + n.y * n.y + n.z * n.z);
    float px = position->x - scale * (n.x * distance) - frame->origin.x;
    float py = position->y - scale * (n.y * distance) - frame->origin.y;
    float pz = position->z - scale * (n.z * distance) - frame->origin.z;
    float u = frame->axisX.x * px + frame->axisX.y * py + frame->axisX.z * pz;
    float v = frame->axisY.x * px + frame->axisY.y * py + frame->axisY.z * pz;
    float dirX = frame->axisX.x * forwardX + frame->axisX.y * forwardY + frame->axisX.z * forwardZ;
    float dirY = frame->axisY.x * forwardX + frame->axisY.y * forwardY + frame->axisY.z * forwardZ;

    float radius = self->reach[index];
    float radiusSq = radius * radius;

    bool found = false;
    float best;
    Point2 result;
    for (unsigned i = 0; i < count; ++i) {
        const Segment010d3b10 &s = segments[i];
        float ax = s.start.x - u, ay = s.start.y - v;
        float bx = s.end.x - u, by = s.end.y - v;
        Point2 a(ax * -dirY + ay * dirX, ax * dirX + ay * dirY);
        Point2 b(bx * -dirY + by * dirX, bx * dirX + by * dirY);
        if (a.y >= radius && b.y >= radius)
            continue;
        float ha = a.y - 0.01f;
        float hb = b.y - 0.01f;
        if (ha <= 0.0f && hb <= 0.0f)
            continue;
        if (ha <= 0.0f) {
            float t = hb / (hb - ha);
            a = Point2((a.x - b.x) * t + b.x, (a.y - b.y) * t + b.y);
        } else if (hb <= 0.0f) {
            float t = ha / (ha - hb);
            b = Point2((b.x - a.x) * t + a.x, (b.y - a.y) * t + a.y);
        }

        float aSq = a.x * a.x + a.y * a.y;
        float bSq = b.x * b.x + b.y * b.y;
        Point2 nearP = a, farP = b;
        float nearSq = aSq, farSq = bSq;
        if (aSq > bSq) {
            nearP = b;
            farP = a;
            nearSq = bSq;
            farSq = aSq;
        }
        if (farSq >= radiusSq) {
            float dx = farP.x - nearP.x, dy = farP.y - nearP.y;
            float inv = 1.0f / (dx * dx + dy * dy);
            float t = -(dx * nearP.x + dy * nearP.y) * inv;
            if (nearSq >= radiusSq && !(t > 0.0f && t < 1.0f))
                continue;
            Point2 c(dx * t + nearP.x, dy * t + nearP.y);
            float cSq = c.x * c.x + c.y * c.y;
            if (cSq >= radiusSq)
                continue;
            float h = sqrtf((radiusSq - cSq) * inv);
            b = Point2(c.x + dx * h, c.y + dy * h);
            if (nearSq >= radiusSq)
                a = Point2(c.x - dx * h, c.y - dy * h);
            else
                a = nearP;
        }

        float ra = a.x / a.y;
        float rb = b.x / b.y;
        if (ra > rb) {
            rb = ra;
            b = a;
        }
        if (!found || best < rb) {
            found = true;
            best = rb;
            result = b;
        }
    }
    if (!found)
        return 0;
    out->x = position->x + forwardX * result.y + sideX * result.x;
    out->y = position->y + forwardY * result.y + sideY * result.x;
    out->z = position->z + forwardZ * result.y + sideZ * result.x;
    out->w = position->w;
    return 1;
}
