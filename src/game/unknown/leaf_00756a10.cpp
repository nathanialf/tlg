/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_matrix01343890.h"
#include "tlg_game_path00b0bbf0.h"
#include "tlg_game_point007560c0.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: what the search keeps of itself, as seen from here */
struct Search00756a10 { /* derived name */
    u8 unknown0[8];
    u32 flags8; /* +0x8 */
};

/* derived names: a stretch of a path as found from a place (0x756dd4 to 0x756f1d) */
struct Found00756a10 {             /* derived name */
    Float4A origin;                /* +0x0: copied whole by an aligned move (0x756dd4) */
    Float4 nearEnd;                /* +0x10 */
    Float4 farEnd;                 /* +0x20 */
    int unknown30;                 /* +0x30 */
    float distance;                /* +0x34 */
    float flat;                    /* +0x38 */
    float height;                  /* +0x3c */
    u32 flags;                     /* +0x40 */
    u32 unknown44;                 /* +0x44: the number handed in (0x756e7c) */
    const Object016b9108 *support; /* +0x48 */
    float sideHeading;             /* +0x50 */
    float heading;                 /* +0x54 */
    float length;                  /* +0x58 */
};

/* the quaternion of a 4x4 matrix's rotation (leaf_013435f0.cpp) */
void FUN_013435f0(Quaternion *out, const Matrix01343890 *matrix); /* derived name */
/* the heading of a direction seen by a rotation (func_007606f0.cpp) */
float FUN_0075cee0(const Float4A &rotation, const Float4A &direction); /* derived name */

/* derived names: a stretch of a path written down as found from `origin`: its ends, the nearer one
 * first; how far `target` is, whole and laid flat; the height of `origin` over `place`; the
 * point's flags and support; the headings of the stretch's side, turned to where `place` is
 * (0x756e88 to 0x756eb6), and of the way to `target` */
/* NONMATCHING: 1334 of 1332 bytes, 205 of 282 instructions aligned, 123 in place. Open: the steps of
 * the two roots (0x756c24 to 0x756c80), the places of `facing` and `way` in the frame (turned), and
 * the flags' two reads (0x756e69: the base reads the search's first). */
void FUN_00756a10(const Search00756a10 *self, Found00756a10 *out, u32 kind,
                  const PathPoint00b0bbf0 &point, const Float4A &origin, const Float4A &rotation,
                  const Float4 &place, const Float4 &target) /* derived name */
{
    const Float4 start = point.position.unaligned();
    const Float4 end = point.end.unaligned();
    Float4 nearEnd = start;
    Float4 farEnd = end;
    if (distance(farEnd, origin.x, origin.y, origin.z) <
        distance(nearEnd, origin.x, origin.y, origin.z)) {
        nearEnd = end;
        farEnd = start;
    }
    const float length = distance(farEnd, nearEnd.x, nearEnd.y, nearEnd.z);

    const Float4A way(target.x - origin.x, target.y - origin.y, target.z - origin.z, target.w);
    const float flatSquare = way.x * way.x + way.z * way.z;
    const float wholeSquare = flatSquare + way.y * way.y;
    const float flat = sqrtf(flatSquare);
    const float whole = sqrtf(wholeSquare);

    /* the frame that faces along the side, laid flat (0x756c68 to 0x756d26) */
    const float square = point.side.x * point.side.x + point.side.z * point.side.z;
    float share = 0.0f;
    if (square - 0.00001f * 0.00001f > 0.0f)
        share = 1.0f / sqrtf(square);
    const float x = point.side.x * share;
    const float z = point.side.z * share;
    Matrix01343890 frame;
    frame.rows[0] = Float4A(x, 0.0f, -z, 0.0f);
    frame.rows[1] = Float4A(0.0f, 1.0f, 0.0f, 0.0f);
    frame.rows[2] = Float4A(z, 0.0f, x, 0.0f);
    frame.rows[3] = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    Quaternion facing;
    FUN_013435f0(&facing, &frame);

    /* the plane through `origin` across the frame's x axis (0x756d32 to 0x756e0c) */
    const Float4A &turn = facing.xyzw;
    const float inverse =
        1.0f / (turn.x * turn.x + turn.y * turn.y + turn.z * turn.z + turn.w * turn.w);
    float acrossX =
        (turn.x * turn.x - turn.y * turn.y - turn.z * turn.z + turn.w * turn.w) * inverse;
    const float twice = 2.0f * inverse;
    float acrossY = (turn.x * turn.y + turn.z * turn.w) * twice;
    float acrossZ = (turn.x * turn.z - turn.y * turn.w) * twice;
    const float offset = -(acrossX * origin.x + acrossY * origin.y + acrossZ * origin.z);

    out->origin = origin;
    out->nearEnd = nearEnd;
    out->farEnd = farEnd;
    out->distance = whole;
    out->flat = flat;
    out->height = origin.y - place.y;
    out->unknown30 = 1;
    /* stored twice: the point's flags are read again for the second (0x756e70, 0x756e78) */
    out->flags = self->flags8 & point.flags;
    out->flags = point.flags;
    out->unknown44 = kind;
    out->support = point.support.object.get();
    if (acrossX * place.x + acrossY * place.y + acrossZ * place.z + offset < 0.0f) {
        acrossX = -acrossX;
        acrossY = -acrossY;
        acrossZ = -acrossZ;
    }
    out->sideHeading = FUN_0075cee0(rotation, Float4A(acrossX, acrossY, acrossZ, 1.0f));
    out->length = length;
    out->heading = FUN_0075cee0(rotation, way);
}
