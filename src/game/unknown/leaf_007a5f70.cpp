/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_float4_operators.h"
#include "tlg_game_path00b0bbf0.h"
#include "tlg_game_unitdirection.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: FUN_007a5d90's twin for the side a holder stands off to
 * (+0x30), turned round where the point is walked backward: within reach of
 * either end it turns towards the neighbour's there, which is turned round by
 * the way the neighbour is walked from here (0x7a60e7 to 0x7a60fa). The
 * vector is returned by value: it is built in place in either arm (0x7a5fcb,
 * 0x7a601c) and the side is not read again behind its stores (0x7a60ac) */
// NONMATCHING: 705 bytes for 702, 170 instructions for 169, 138 alike and 168 by mnemonic (a
// mini, round 3010S). One instruction too many: the result address is copied to rax at the return,
// which the base does not do (0x7a622b): a function local to its file returns so (docs/COOKBOOK.md,
// ArgumentPromotion). The base calls it four times and holds no pointer to it: 0x776512, 0x7773eb,
// 0x79b1be and 0x79beee, none of whose functions is matched yet. Left beside it: y is summed ahead
// of x in the base (0x7a6139), x first here, and the registers of the other side (0x7a60d6 to
// 0x7a611a)
Float4 FUN_007a5f70(const PathPoint00b0bbf0 *path, int index, int forward, unsigned mask,
                    float reach, float distance) /* derived name */
{
    const PathPoint00b0bbf0 &point = path[index];
    const float half = point.length * 0.5f;
    const float range = reach < half ? reach : half;
    const float left = point.length - distance;
    const bool nearStart = range > distance;
    const bool nearEither = nearStart || left < range;
    const float near = nearStart ? distance : left;
    Float4 result(forward ? point.side
                          : Float4(-point.side.x, -point.side.y, -point.side.z, point.side.w));
    if (!nearEither)
        return result;
    const int onward = nearStart ? forward : !forward;
    const float share = 1.0f - near / range;
    const float weight = share < 0.0f ? 0.0f : (share < 1.0f ? share : 1.0f);
    int neighbour;
    int neighbourForward;
    if (onward) {
        if (!point.hasNext)
            return result;
        neighbour = point.next;
        neighbourForward = point.nextForward;
    } else {
        if (!point.hasPrevious)
            return result;
        neighbour = point.previous;
        neighbourForward = point.previousForward;
    }
    if (neighbour == -1)
        return result;
    const PathPoint00b0bbf0 &other = path[neighbour];
    if (mask && !(other.flags & mask))
        return result;
    const Float4 own =
        forward ? point.side : Float4(-point.side.x, -point.side.y, -point.side.z, point.side.w);
    const Float4 &side = other.side;
    const Float4 next = (nearStart ? !neighbourForward : neighbourForward != 0)
                            ? side
                            : Float4(-side.x, -side.y, -side.z, side.w);
    Float4A turned(own + next);
    makeUnit(turned); /* the half-way side (0x7a6149 to 0x7a61a0) */
    turned.x = own.x + (turned.x - own.x) * weight;
    turned.y = own.y + (turned.y - own.y) * weight;
    turned.z = own.z + (turned.z - own.z) * weight;
    makeUnit(turned); /* the blend (0x7a61c7 to 0x7a6215) */
    result = turned;  /* w stored again (0x7a6227) */
    return result;
}
