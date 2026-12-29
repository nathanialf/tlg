/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_chain00757d30.h"
#include "tlg_game_point007560c0.h"
#include "tlg_game_rotationaxis.h"

/* derived names: the place on a node's own y axis that lies level with a point: the node's point
 * and the two it runs to (FUN_00757d30) give the signed distance along the way between them at
 * the height of the origin (FUN_00758090, in line from 0x7579e5 to 0x757c78), and the node's
 * point is moved by it along the axis; the w is the node's point's. The rotation is read ahead of
 * the call (0x75797a to 0x7579ad). */
// NONMATCHING: 10 of 227 instructions, 388 bytes of 1,013, in a mini. FUN_00758090 is in line in
// the base (0x7579e5 to 0x757c78) and called here, also with this function written in
// leaf_00758090.cpp.
void FUN_00757930(Float4A *out, Chain00757d30 **chains, int chain, int index,
                  const Float4A &origin) /* derived name */
{
    const Float4A rotation = chains[chain]->nodes[index]->unknown140.xyzw;
    Float4A point;
    Float4A from;
    Float4A to;
    FUN_00757d30(chains, chain, index, &point, &from, &to);
    const float along = FUN_00758090(&from.unaligned(), &to.unaligned(), &origin.unaligned(),
                                     point.x, point.y, point.z);
    const Float4A up = upOf(rotation);
    out->x = up.x * along + point.x;
    out->y = up.y * along + point.y;
    out->z = up.z * along + point.z;
    out->w = point.w;
}
