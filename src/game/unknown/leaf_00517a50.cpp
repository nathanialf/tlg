/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_curve00517a50.h"
#include "tlg_game_path01405660.h"
#include "tlg_game_stretch013304f0.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived name: a direction made of unit length in place, its w kept */
static inline void normalize(Float4 &v)
{
    v = v * unitScale(v.x * v.x + v.y * v.y + v.z * v.z);
}

/* derived names: the path at `t`: the point between its start and end, the
 * track's value there, the offset of the curve's point from the point
 * between its two ends, and the curve's direction made unit length (scale 0
 * for a length within 1e-5). That it stands in this file is not shown by the
 * base: its constants (0x14dd09c) lie among those of FUN_010a9970 and
 * FUN_010abee0, FUN_00517a50's (0x14d60b8) among the path's. */
void FUN_01405660(Path01405660 *path, Float4A *value, Float4 *point, Float4 *offset,
                  Float4 *direction, float t) /* derived name */
{
    *point = path->start + (path->end - path->start) * t;
    Key013304f0 key;
    FUN_013304f0(path, &key, t, 1);
    *value = key.position;

    const Float4A from(path->from);
    const Float4A to(path->end);
    const Float4A middle = from + (to - from) * t;
    const Float4 fromTangent(path->fromTangent);
    const Float4 toTangent(path->toTangent);
    Float4 curve;
    Curve00517a50::FUN_00517a50(&curve, direction, from, to, fromTangent, toTangent, t);
    *offset = Float4(curve.x - middle.x, curve.y - middle.y, curve.z - middle.z, curve.w);
    normalize(*direction);
}
