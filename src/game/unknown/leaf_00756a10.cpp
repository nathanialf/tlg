/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_matrix01343890.h"
#include "tlg_game_object016ad3b8.h"
#include "tlg_game_path00b0bbf0.h"
#include "tlg_game_point007560c0.h"
#include "tlg_game_rotationaxis.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"
#include "tlg_game_unitdirection.h"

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

/* the heading of a direction seen by a rotation (func_007606f0.cpp) */
float FUN_0075cee0(const Float4A &rotation, const Float4A &direction); /* derived name */

/* derived names: a stretch of a path written down as found from `origin`: its ends, the nearer one
 * first; how far `target` is, whole and laid flat; the height of `origin` over `place`; the
 * point's flags and support; the headings of the stretch's side, turned to where `place` is
 * (0x756e88 to 0x756eb6), and of the way to `target` */
/* NONMATCHING: 1334 of 1332 bytes, 255 of 282 instructions aligned, 241 in place. Open: the places of
 * `facing` and `way` in the frame (rbp-0x80 and rbp-0x90 in the base, turned in ours, which is the 2
 * bytes), the places of the plane's products among their neighbours (0x756d8c to 0x756dc6), and the
 * offset's order (0x756df9 to 0x756e0c: the base takes y, z, x from zero, ours y, x, z). Refuted, each
 * measured: the offset by dot() (249 aligned, x, y, z), and as three subtractions of the turned lanes
 * (169 aligned). The inverse doubled once is kept. A helper for the axis and its sums was
 * refused: the base has no second site of it. */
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
    const float whole = sqrtf(wholeSquare);
    const float flat = sqrtf(flatSquare);

    /* the frame that faces along the side, laid flat (0x756c68 to 0x756d26) */
    const Float4A along = unitDirection(Float4A(point.side.x, 0.0f, point.side.z, 0.0f));
    Matrix01343890 frame;
    frame.rows[0] = Float4A(along.z, 0.0f, -along.x, 0.0f);
    frame.rows[1] = Float4A(0.0f, 1.0f, 0.0f, 0.0f);
    frame.rows[2] = Float4A(along.x, 0.0f, along.z, 0.0f);
    frame.rows[3] = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
    const Quaternion facing = rotationOf(frame);

    /* the plane through `origin` across the frame's x axis (0x756d32 to 0x756e0c) */
    const Float4A across = rightOf(facing.xyzw);
    float acrossX = across.x;
    float acrossY = across.y;
    float acrossZ = across.z;
    const float offset = -(acrossX * origin.x + acrossY * origin.y + acrossZ * origin.z);

    out->origin = origin;
    out->nearEnd = nearEnd;
    out->farEnd = farEnd;
    out->distance = whole;
    out->flat = flat;
    out->height = origin.y - place.y;
    out->unknown30 = 1;
    /* stored twice: the point's flags are read again for the second (0x756e70, 0x756e78) */
    out->flags = point.flags & self->flags8;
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
