/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"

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

/* derived names: the object whose placement is the matrix at +0x360 (four
 * rows, the fourth the translation) */
struct Object009873b0 { /* derived name */
    u8 unknown0[0x360];
    Float4 world[4]; /* +0x360 */
};

struct Source009873b0; /* derived name: the argument FUN_009f38d0 reads the span from */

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

void FUN_009f38d0(const Source009873b0 *source, Span009873b0 *span, int mode, float distance,
                  Vector4 color); /* derived name */
void FUN_01381b90(Object009873b0 *self, Float4A *point, Float4A *direction, float t,
                  const Span009873b0 *span);                     /* derived name */
void FUN_0020c3b0(Float4A *rotation, float x, float y, float z); /* derived name */
int FUN_0097c020(Object009873b0 *self, const Float4 &point, const Float4A &rotation,
                 const Vector4 &color, int &index, float &time); /* derived name */

/* derived name: the span the source gives, its start carried into the
 * object's world frame and drawn there, turned by the angles FUN_01381b90
 * gives at its start */
// NONMATCHING: 75/91, 447 bytes as the base's: registers only, from the
// transform after FUN_009f38d0 on (the span's z in xmm4 in the base, xmm2
// here, and the products one register over). The distance and colour arrive
// in xmm0/xmm1 and pass through to FUN_009f38d0 untouched (the span's angle
// constant goes in ymm2 for that). The unit's VECTOR_W is 0x5821f30 (stored
// by the initializer 0x98ba40 at 0x98babd; its header_statics row is there).
int FUN_009873b0(Object009873b0 *self, const Source009873b0 *source, float distance, Vector4 color)
{
    Span009873b0 span;
    FUN_009f38d0(source, &span, 0, distance, color);
    const Float4 *m = self->world;
    const float x = span.from.x;
    const float y = span.from.y;
    const float z = span.from.z;
    Float4 point(x * m[0].x + y * m[1].x + z * m[2].x + m[3].x,
                 x * m[0].y + y * m[1].y + z * m[2].y + m[3].y,
                 x * m[0].z + y * m[1].z + z * m[2].z + m[3].z, 1.0f);
    int index = -1;
    float time = -1.0f;
    Float4A angles;
    Float4A direction;
    FUN_01381b90(self, &angles, &direction, 0.0f, &span);
    Float4A rotation;
    FUN_0020c3b0(&rotation, angles.x, angles.y, angles.z);
    return FUN_0097c020(self, point, rotation, D_5822030, index, time);
}
