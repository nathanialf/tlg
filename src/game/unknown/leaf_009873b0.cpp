/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_grid0097bb30.h"
#include "tlg_game_name.h"
#include "tlg_game_rotatedaxis.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

/* derived names: the span FUN_009f38d0 fills and FUN_01381b90 reads, 0x50
 * bytes on the caller's frame: two points (both the unit's VECTOR_W, copied
 * lane by lane), eight angles and three limits, set by its constructor */
struct Span009873b0 { /* derived name */
    Float4 from;      /* +0x0 */
    Float4 to;        /* +0x10 */
    float angles[8];  /* +0x20 */
    float arc;        /* +0x40: 90 */
    float near;       /* +0x44: 10 */
    float far;        /* +0x48: 10 */
    int flags;        /* +0x4c */

    Span009873b0()
    {
        const Float4 w(VECTOR_W);
        from = w;
        to = w;
        angles[0] = 0.0f;
        angles[1] = 0.0f;
        angles[2] = 0.0f;
        angles[3] = 90.0f;
        angles[4] = 180.0f;
        angles[5] = 45.0f;
        angles[6] = 45.0f;
        angles[7] = 90.0f;
        arc = 90.0f;
        near = 10.0f;
        far = 10.0f;
        flags = 0;
    }
};

struct Source009873b0; /* derived name: the argument FUN_009f38d0 reads the span from */
/* derived name: what FUN_009f38d0 writes besides the span, where it is asked to (tested as a pointer
 * at 0x9f41c1) */
struct Detail009f38d0;

/* the file's own objects, built by its static initializer (0x98ba40) after
 * the vector constants of tlg_game_vector.h, in this order: three names from
 * strings, each registered with Name's destructor (0x1331800), the drawn
 * colours, and the three axes as float values, copied lane by lane from the
 * header's vectors (0x98bc2d, 0x98bc8f, 0x98bcd5) and read by other files
 * too (0x10ed646, 0x1381f29, 0x134265b) */
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];
extern const char D_15ca420[7];

Name D_5822110(D_15cb5dd, false);
Name D_5822114(D_15cb5e6, false);
Name D_5821fb0(D_15ca420, false);

Vector4 D_5821f80(0.0f, 0.0f, 0.0f, 0.0f);
Float4A D_5822000(VECTOR_X);
Vector4 D_5822020(1.0f, 1.0f, 1.0f, 1.0f);
Vector4 D_5821ff0(1.0f, 0.0f, 1.0f, 1.0f);
Vector4 D_5822120(1.0f, 1.0f, -1.0f, 1.0f);
Float4A D_5822010(VECTOR_Y);
static const Vector4 D_5822030(0.85f, 0.85f, 0.85f, 1.0f);
Float4A D_5821f70(VECTOR_Z);

void FUN_009f38d0(const Source009873b0 *source, Span009873b0 *span, Detail009f38d0 *detail,
                  float distance, Vector4 color); /* derived name */
void FUN_01381b90(Grid0097bb30 *self, Float4A *point, Float4A *direction, float t,
                  const Span009873b0 *span);                     /* derived name */
void FUN_0020c3b0(Float4A *rotation, float x, float y, float z); /* derived name */

/* derived name: whether a point lies on the grid (func_0113d440.cpp) */
int FUN_0097bc20(Grid0097bb30 *grid, const Float4A *point, int unknown2, void *unknown3,
                 void *unknown4);

/* derived name: one over the length of a direction, zero where it is shorter than 1e-5 (as
 * directionTo()'s: the limit's square folded in float, 0xaedbe6fe at 0x14d82c8); twice below */
static inline float inverseLength(const Float4A &v)
{
    const float squared = v.x * v.x + v.y * v.y + v.z * v.z;
    return squared - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(squared) : 0.0f;
}

/* derived names: the grid's points tried about a place: each point's lanes, scaled, laid along the
 * three axes of the rotation's side (its x axis, the level way across it and the third one square to
 * both), row by row; the first that does not lie on the grid is told by its index with what the test
 * found there, and 0 returned; 1 when all of them do */
// NONMATCHING: 20 of 223 instructions, 977 bytes of 963, in a mini of 20 units. The order the
// rotated axis is summed (0x97c063 to 0x97c12c), the test of the column count (0x97c289 to
// 0x97c29c), and the place's three steps: the base adds the side's product to the place first
// (0x97c2cd to 0x97c359).
int FUN_0097c020(Grid0097bb30 *self, const Float4A &point, const Float4A &rotation,
                 const Vector4 &scale, int &index, float &found) /* derived name */
{
    const Float4A side = rotatedAxis(rotation, D_5822000);
    const Float4A &up = VECTOR_Y.floats();
    Float4A across(side.y * up.z - side.z * up.y, side.z * up.x - side.x * up.z,
                   side.x * up.y - side.y * up.x, 0.0f);
    const float inverseAcross = inverseLength(across);
    across.x *= inverseAcross;
    across.y *= inverseAcross;
    across.z *= inverseAcross;
    Float4A third(side.y * across.z - side.z * across.y, side.z * across.x - side.x * across.z,
                  side.x * across.y - side.y * across.x, 0.0f);
    const float inverseThird = inverseLength(third);
    third.x *= inverseThird;
    third.y *= inverseThird;
    third.z *= inverseThird;
    for (unsigned row = 0; row < self->pointRows; ++row) {
        for (unsigned column = 0; column < self->pointColumns; ++column) {
            Float4A place;
            place = point;
            const Float4A &offset = self->points[int(self->pointColumns * row + column)];
            const float x = scale.floats().x * offset.x;
            const float y = scale.floats().y * offset.y;
            const float z = scale.floats().z * offset.z;
            place.x = place.x + side.x * x - third.x * y + across.x * z;
            place.y = place.y + side.y * x - third.y * y + across.y * z;
            place.z = place.z + side.z * x - third.z * y + across.z * z;
            float time = 0.0f;
            if (FUN_0097bc20(self, &place, 0, 0, &time) != 1) {
                index = self->pointColumns * row + column;
                found = time;
                return 0;
            }
        }
    }
    return 1;
}

/* derived name: the span the source gives, its start carried into the
 * object's world frame and drawn there, turned by the angles FUN_01381b90
 * gives at its start */
// The distance and colour arrive in xmm0/xmm1 and pass through to FUN_009f38d0
// untouched (the span's angle constant goes in ymm2 for that). The unit's
// VECTOR_W is 0x5821f30 (stored by the initializer 0x98ba40 at 0x98babd; its
// header_statics row is there).
int FUN_009873b0(Grid0097bb30 *self, const Source009873b0 *source, float distance, Vector4 color)
{
    Span009873b0 span;
    FUN_009f38d0(source, &span, 0, distance, color);
    const Float4 *m = self->world;
    const Float4 &from = span.from;
    Float4A point(from.x * m[0].x + from.y * m[1].x + from.z * m[2].x + m[3].x,
                  from.x * m[0].y + from.y * m[1].y + from.z * m[2].y + m[3].y,
                  from.x * m[0].z + from.y * m[1].z + from.z * m[2].z + m[3].z, 1.0f);
    int index = -1;
    float time = -1.0f;
    Float4A angles;
    Float4A direction;
    FUN_01381b90(self, &angles, &direction, 0.0f, &span);
    Float4A rotation;
    FUN_0020c3b0(&rotation, angles.x, angles.y, angles.z);
    return FUN_0097c020(self, point, rotation, D_5822030, index, time);
}
