/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */

/* derived names: FUN_010d2680 calls this for each triangle against the frame
 * FUN_010d3b10 reads (the plane at +0x0, the two axes at +0x10 and +0x20, the
 * origin at +0x30), with the reach at +0x40. A triangle wholly behind the
 * front plane (+0x20) is -1, one the slicing plane (+0x0) does not cross is
 * -2; the two crossings of its edges are the slice (fewer is -11, a slice
 * shorter than the limit -10); a slice outside the reach (both ends, and the
 * nearest point between them, or no nearest point inside it) is -12 or -13.
 * Otherwise the slice is written in the frame's 2D coordinates and the result
 * is 1. */
struct FrameVector010d4e80 /* derived name */
{
    float x, y, z, w;
};

struct Frame010d4e80 /* derived name */
{
    FrameVector010d4e80 plane;  /* +0x0: normal and offset */
    FrameVector010d4e80 axisY;  /* +0x10 */
    FrameVector010d4e80 axisX;  /* +0x20: also the front plane */
    FrameVector010d4e80 origin; /* +0x30 */
    float reach;                /* +0x40 */
};

static inline float planeDistance(const FrameVector010d4e80 &plane,
                                  const FrameVector010d4e80 &p) /* derived name */
{
    return p.x * plane.x + p.y * plane.y + p.z * plane.z + plane.w;
}

static inline float maxf(float a, float b) /* derived name */
{
    return a > b ? a : b;
}

static inline float minf(float a, float b) /* derived name */
{
    return a < b ? a : b;
}

// NONMATCHING: the base's size (276 instructions) and blocks; residual: the closest point's distance is
// ((e * t + p0) - origin) in the base and (p0 - origin) + e * t here (Reassociate breaks the subtraction up
// when the point's sum has one use: the base's point is opaque to the unit stage, as an out-of-line vector
// helper inlined by the link would make it), the lerp's loads scheduled before its stores, spill placement.
int FUN_010d4e80(float *out, const FrameVector010d4e80 *triangle,
                 const Frame010d4e80 *frame) /* derived name */
{
    const FrameVector010d4e80 &front = frame->axisX;
    if (maxf(maxf(planeDistance(front, triangle[0]), planeDistance(front, triangle[1])),
             planeDistance(front, triangle[2])) < 0.0f)
        return -1;

    float d[3];
    d[0] = planeDistance(frame->plane, triangle[0]);
    d[1] = planeDistance(frame->plane, triangle[1]);
    d[2] = planeDistance(frame->plane, triangle[2]);
    float highest = d[0], lowest = d[0];
    for (int i = 1; i < 3; ++i) {
        if (d[i] > highest)
            highest = d[i];
        if (d[i] < lowest)
            lowest = d[i];
    }
    if (lowest * highest >= 0.0f)
        return -2;

    float reachSq = frame->reach * frame->reach;
    FrameVector010d4e80 p[2];
    unsigned count = 0;
    float firstSq = 0.0f;
    for (unsigned i = 0, j = 2; i < 3; j = i++) {
        if (d[i] * d[j] > 0.0f)
            continue;
        float diff = d[i] - d[j];
        if ((diff > 0.0f ? diff : -diff) > 0.0f) {
            float t = d[i] / diff;
            t = t < 0.0f ? 0.0f : minf(t, 1.0f);
            FrameVector010d4e80 q;
            q.x = (triangle[j].x - triangle[i].x) * t + triangle[i].x;
            q.y = (triangle[j].y - triangle[i].y) * t + triangle[i].y;
            q.z = (triangle[j].z - triangle[i].z) * t + triangle[i].z;
            q.w = triangle[i].w;
            p[count] = q;
            if (count == 1)
                goto slice;
            float x = q.x - frame->origin.x;
            float y = q.y - frame->origin.y;
            float z = q.z - frame->origin.z;
            firstSq = x * x + y * y + z * z;
        }
        ++count;
    }
    return -11;

slice:
    {
        float ex = p[0].x - p[1].x, ey = p[0].y - p[1].y, ez = p[0].z - p[1].z;
        if (ex * ex + ey * ey + ez * ez < 1e-6f)
            return -10;
    }
    {
        const FrameVector010d4e80 &o = frame->origin;
        float x = p[1].x - o.x, y = p[1].y - o.y, z = p[1].z - o.z;
        if (minf(firstSq, x * x + y * y + z * z) > reachSq) {
            float ex = p[1].x - p[0].x, ey = p[1].y - p[0].y, ez = p[1].z - p[0].z;
            float t = ((o.x - p[0].x) * ex + (o.y - p[0].y) * ey + (o.z - p[0].z) * ez) /
                      (ex * ex + ey * ey + ez * ez);
            if (t < 0.0f || t > 1.0f)
                return -13;
            float cx = ex * t + p[0].x - o.x;
            float cy = ey * t + p[0].y - o.y;
            float cz = ez * t + p[0].z - o.z;
            if (cx * cx + cy * cy + cz * cz > reachSq)
                return -12;
        }
    }
    out[0] = (p[0].x - frame->origin.x) * frame->axisX.x +
             (p[0].y - frame->origin.y) * frame->axisX.y +
             (p[0].z - frame->origin.z) * frame->axisX.z;
    out[1] = (p[0].x - frame->origin.x) * frame->axisY.x +
             (p[0].y - frame->origin.y) * frame->axisY.y +
             (p[0].z - frame->origin.z) * frame->axisY.z;
    out[2] = (p[1].x - frame->origin.x) * frame->axisX.x +
             (p[1].y - frame->origin.y) * frame->axisX.y +
             (p[1].z - frame->origin.z) * frame->axisX.z;
    out[3] = (p[1].x - frame->origin.x) * frame->axisY.x +
             (p[1].y - frame->origin.y) * frame->axisY.y +
             (p[1].z - frame->origin.z) * frame->axisY.z;
    return 1;
}
