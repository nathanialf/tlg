/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_frames013fb310.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_game_rotation.h"
#include "tlg_game_object0143e060.h"
#include "tlg_game_joint_chain.h"
#include "tlg_game_matrix010c25d0.h"

/* derived names: FUN_011af640 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad6150(D_15cb5dd, false);
Name D_5ad6154(D_15cb5e6, false);

/* FUN_014613c0 */
template void Array05943280<FrameEntry011af640>::resize(unsigned);

/* derived name: this file's frame set (tlg_game_frames013fb310.h) */
struct FrameSet011af640 : FrameSet013fa8d0 { /* derived name */
    FrameSet011af640();
};

/* FUN_01458990 */
FrameSet011af640::FrameSet011af640()
{
    frames.resize(4);
}

/* FUN_0145f630: FUN_013ef390's body (func_0101dcc0.cpp) with this file's VECTOR_W */
Object016d6408::Object016d6408(unsigned count) : model(0), count(count)
{
    values10.resize(count);
    sets28.resize(count);
    frames40.resize(count);
    values80.resize(count);
    for (u8 key = 0; key < count; ++key) {
        values10[key] = 0;
        values80[key] = 0;
        frames40[key].unknown0 = _mm_setzero_ps();
        frames40[key].resetSecond();
    }
}

/* derived name: slot 3 of Object016d6468, its key function: the base holds
 * one body for it and 18 other slots (FUN_014328e0, leaf_014328e0.cpp), so
 * this definition is not a row; it makes the unit emit the class's vtable,
 * which the link stage merges with the identical one of Track016d6468 */
void Object016d6468::FUN_014328e0(FadeModel013d4610 *model, int value)
{
    this->model = model;
    unknown9c = value;
}

/* derived name: slot 3 of Object016d64d8, its key function, as
 * Object016d6468's above: the vtable emitted here, merged by the link stage
 * with the identical one of Track016d64d8 */
void Object016d64d8::FUN_014328e0(FadeModel013d4610 *model, int value)
{
    this->model = model;
    unknown9c = value;
}

/* slot 6: the current record's second frame turned from the direction to
 * its third frame toward the direction to the target's position (FUN_01401f60,
 * then the rotation multiplied by it), then its third frame the target and
 * its fourth the next; the second frame's position copied once */
// NONMATCHING: equal single-unit (114 instructions, 494 bytes); in a mini with leaf_01401f60.cpp and
// leaf_013cf1d0.cpp the link inlines FUN_01401f60 (662 bytes): the never-inlined callee class of
// round 513D (FUN_01403320's), open. Seven byte-identical copies: 0x1403470, 0x1413df0, 0x141bbb0,
// 0x1434330, 0x1444550, 0x1456bb0, 0x146f820
void Object016d6468::FUN_014622f0(const Frame016c1128 &target, const Frame016c1128 &next)
{
    const FrameEntry011af640 &record = recordsc8.at(unknowne8);
    const Float4 origin = reinterpret_cast<const Float4Data &>(record.frames[1].unknown0);
    Float4 from = direction(origin, record.frames[2].unknown0);
    Float4 to = direction(origin, target.unknown0);
    Float4 turn;
    FUN_01401f60(turn, &from, to);
    FUN_013cf1d0(reinterpret_cast<Float4A *>(&recordsc8.at(unknowne8).frames[1].unknown10), turn);
    setFrame(recordsc8.at(unknowne8).frames[2], target);
    setFrame(recordsc8.at(unknowne8).frames[3], next);
}

/* FUN_01458df0: the part's constructor in line, the fields, every frame set
 * made three frames long, three records */
Track016d6468::Track016d6468() : unknown128()
{
    const Float4A unit(VECTOR_W);
    unknown140 = unit;
    unknown150 = unit;
    unknown160 = VECTOR_W.v;
    unknownc0 = 0;
    unknownc4 = 2;
    for (unsigned i = 0; i < count; ++i)
        sets28.at(i).frames.resize(3);
    unknowne8 = 2;
    unknowne0 = 3;
    recordsc8.resize(3);
}

/* FUN_011b06a0: the array made two entries, the frames built from this
 * file's VECTOR_W; the block is reallocated to exactly two when the capacity
 * differs. Its two calls (FUN_01458a70's) pass 2, which the link carries into it. */
template void Array05943280<FrameTriple011b06a0>::resize(unsigned);

/* FUN_01458a70: the part's constructor in line, the fields, every frame set
 * made three frames long, the two entries again (Track016d6468's form). The
 * entries' resize, called here and in the part's constructor, is FUN_011b06a0
 * above: the link carries the count 2 of both calls into it (`cmp dword
 * [rbx+0xc], 2`, 0xe0 bytes) and keeps it out of line. */
Track016d64d8::Track016d64d8() : unknown130(0), unknown140(_mm_setzero_ps())
{
    unknownc0 = 0;
    unknownc4 = 2;
    for (unsigned i = 0; i < count; ++i)
        sets28.at(i).frames.resize(3);
    unknowne8 = 1;
    unknowne0 = 2;
    entriesc8.resize(2);
}

/* derived names: the rotation that looks from a position toward a frame's
 * position with its up toward a vector, w not negative: when the up is within
 * five degrees of the look, it is turned toward the axis given (all the way at
 * two degrees and under) and made a unit; the unit's VECTOR_W when the look
 * has no length. FUN_0113f050, FUN_011c9800, FUN_0108d120, FUN_011663e0,
 * FUN_01191070 and FUN_010f1e40 are this body in other units (the same size,
 * each with its unit's VECTOR_W and VECTOR_ZERO). */
// NONMATCHING: 905 bytes for 962, 7 of 189 instructions single-unit (round 1772F, 3 compiles + 1 IR reading;
// 99 of 189 at 952 bytes with the two lengths multiplied the other way round, which is not the base's pair).
// The base's from compile to compile: the squares of both vectors summed (y*y + x*x) + z*z (the up's from
// its three floats, not from the stored vector's lanes, whose z InstCombine forwards and so ranks first);
// the dot (x + z) + y (read from the stored vector, made before the lengths); the two roots one pair with
// the up in lane 0 (`vinsertps xmm1, xmm6, xmm4, 0x10` at 0x11b07e9: the look's root is the product's first
// operand); the clamp, acosf, the degrees, 5 and 2 and the third, the turn, both copies of VECTOR_W and the
// rotation's w made positive. LEFT, one cause: the base subtracts the position as six scalars (`vsubss`,
// 0x11b07c8 to 0x11b07e5) and makes the pairs from the six results; this build's SLP takes the subtractions
// into the pair (`vsubps` of (vector.k, frame.k) and a splat of the position's float): in the base the two
// lanes of a pair are not one kind of instruction when the pair is made (not found which: the look and the
// up are both `load - parameter` here). The frame's size and every register after follow from it.
// Round 1778F: the result is the four-float class (Vector4Loop): the quaternion is copied whole into it
// (`vmovaps` 0x11b0aea, 0x11b0af2) and the else arm stores VECTOR_W's lanes as four dwords (0x11b0afa..0x11b0b1e):
// both the base's now; 7/189, 905 bytes for 962 (the entry's subtractions and squares are paired differently).
void FUN_011b0780(Vector4Loop *out, const JointFrame *frame, const Float4A *vector, float x,
                  float y, float z, float axisX, float axisY, float axisZ) /* derived name */
{
    const float toX = frame->position.x - x;
    const float toY = frame->position.y - y;
    const float toZ = frame->position.z - z;
    const float upX = vector->x - x;
    const float upY = vector->y - y;
    const float upZ = vector->z - z;
    Float4A up(upX, upY, upZ, vector->w);
    const float dot = up.x * toX + up.y * toY + up.z * toZ;
    const float lengths = sqrtf(lengthSquared(toX, toY, toZ)) * sqrtf(lengthSquared(upX, upY, upZ));
    float angle = 0.0f;
    if (lengths >= 1e-10f) {
        const float cosine = dot / lengths;
        angle = acosf(cosine < -1.0f ? -1.0f : cosine > 1.0f ? 1.0f : cosine) * 57.29578f;
    }
    if (angle < 5.0f) {
        const float toUp = ((angle > 2.0f ? angle : 2.0f) - 2.0f) / 3.0f;
        const float toAxis = 1.0f - toUp;
        const float turnedX = toAxis * axisX + toUp * up.x;
        const float turnedY = toAxis * axisY + toUp * up.y;
        const float turnedZ = toAxis * axisZ + toUp * up.z;
        const float scale = 1.0f / sqrtf(lengthSquared(turnedX, turnedY, turnedZ));
        up.set(scale * turnedX, scale * turnedY, scale * turnedZ, up.w);
    }
    _mm_store_ps(out->v, VECTOR_W.v);
    Matrix010c25d0 matrix;
    if (FUN_00f52470(&matrix, &up, 1, 0.0f, 0.0f, 0.0f, toX, toY, toZ)) {
        matrix.getRotation(*out);
    } else {
        const Float4A w(VECTOR_W);
        out->set(w.x, w.y, w.z, w.w);
    }
}

/* derived name: the axis of a direction's smallest lane (func_0102fcb0.cpp) */
void FUN_013f3530(Float4 &out, const Float4 &direction); /* derived name */

/* derived names: a vector turned from one direction toward another by the
 * fraction `t` of the angle between them, its length the lengths' blend:
 * zero when either is shorter than 1e-30's root; where the two are parallel
 * the plain blend set and its length restored, and where that vanishes too
 * (opposite directions) the blend of the two turned a quarter about
 * FUN_013f3530's axis; otherwise the first direction turned through
 * FUN_0134b990 about the cross product by `t` of the angle (acosf of the
 * clamped cosine, in degrees), the turn's half angle's sine as the cosine a
 * quarter turn back over this file's VECTOR_HALF, its cosine in w. The
 * same text as FUN_0102ff00 (func_0102fcb0.cpp), over this file's constants. */
// NONMATCHING: round 1800F: FUN_0102ff00's text (func_0102fcb0.cpp), where its note gives what
// remains; here FUN_013f3530 is only declared, so (2) and (3) of that note apply.
void FUN_011b1830(Float4A *out, const Float4 *from, const Float4 *to, float t) /* derived name */
{
    const float fromSq = from->x * from->x + from->z * from->z + from->y * from->y;
    const float toSq = to->z * to->z + to->y * to->y + to->x * to->x;
    if (fromSq < 1e-30f || toSq < 1e-30f) {
        out->set(0.0f, 0.0f, 0.0f, 0.0f);
        return;
    }
    const float fromInv = 1.0f / sqrtf(fromSq);
    const float toInv = 1.0f / sqrtf(toSq);
    const Float4 a(from->x * fromInv, from->y * fromInv, from->z * fromInv, from->w);
    const float bx = to->x * toInv;
    const float by = to->y * toInv;
    const float bz = to->z * toInv;
    const float s = 1.0f - t;
    const float length = fromSq * fromInv * s + toSq * toInv * t;
    const float cx = a.y * bz - a.z * by;
    const float cy = a.z * bx - a.x * bz;
    const float cz = a.x * by - a.y * bx;
    const float crossSq = cx * cx + cy * cy + cz * cz;
    Float4 p;
    if (crossSq < 1e-30f) {
        out->set(t * to->x + s * from->x, t * to->y + s * from->y, t * to->z + s * from->z,
                 t * to->w + s * from->w);
        float sq = out->x * out->x + out->y * out->y + out->z * out->z;
        if (sq < 1e-30f) {
            FUN_013f3530(p, a);
            const float ux = p.y * a.z - p.z * a.y;
            const float uy = p.z * a.x - p.x * a.z;
            const float uz = p.x * a.y - p.y * a.x;
            const float vx = by * p.z - bz * p.y;
            const float vy = bz * p.x - bx * p.z;
            const float vz = bx * p.y - by * p.x;
            out->set(ux * s + vx * t, uy * s + vy * t, uz * s + vz * t, 0.0f);
            sq = out->x * out->x + out->y * out->y + out->z * out->z;
        }
        const float scale = (sq < 1e-30f ? 0.0f : 1.0f / sqrtf(sq)) * length;
        out->x = out->x * scale;
        out->y = out->y * scale;
        out->z = out->z * scale;
        return;
    }
    const float crossInv = 1.0f / sqrtf(crossSq);
    const float x = cx * crossInv;
    const float y = cy * crossInv;
    const float z = cz * crossInv;
    const float cosine = a.x * bx + a.y * by + a.z * bz;
    const float degrees =
        acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f * t;
    Vector4 turn = VECTOR_W;
    const Vector4 &half = VECTOR_HALF;
    const float hx = (degrees * lane(half.v, 0) - 90.0f) * 0.017453292f;
    const float hy = (degrees * lane(half.v, 1) - 90.0f) * 0.017453292f;
    const float hz = (degrees * lane(half.v, 2) - 90.0f) * 0.017453292f;
    const float hw = degrees * 0.017453292f * lane(half.v, 3);
    const float sx = cosf(hx);
    const float sy = cosf(hy);
    const float sz = cosf(hz);
    const float cw = cosf(hw);
    lane(turn.v, 0) = x * sx;
    lane(turn.v, 1) = y * sy;
    lane(turn.v, 2) = z * sz;
    lane(turn.v, 3) = cw;
    out->set(a.x, a.y, a.z, a.w);
    FUN_0134b990(&reinterpret_cast<const Float4A &>(turn), out);
    out->set(length * out->x, length * out->y, length * out->z, out->w);
}
