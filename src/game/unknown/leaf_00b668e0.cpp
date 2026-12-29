/* src/game/unknown/leaf_00b668e0.cpp: two pieces of the spells against each
 * other (game region; docs/TARGETS.md). */
#include "tlg_libc.h"
#include "tlg_game_object016b6b30.h"

/* derived names: two distances set by the static initializer FUN_00b66e00 */
extern float D_5834644;
extern float D_5834648;

/* the free ends of the first node joined to the second's */
void FUN_00b6b670(Node0139c910 *node, Node0139c910 *other); /* derived name */

/* NONMATCHING: 765 bytes for 774, 122 of 159 instructions equal in an aligned listing. The first difference is at
 * 0xb66903: the way and its squared length stand in xmm3 and xmm2 in the base, in xmm2 and xmm3 here. The base forms
 * both nodes' addresses ahead of the group test (0xb6698f), here the first stands at the call, also where the two are
 * named ahead of the test; at 0xb66a2c the base tests the groups before the distance, here after it. */
void FUN_00b668e0(Piece00b66bf0 *piece, Piece00b66bf0 *other) /* derived name */
{
    const Point0139c660 way(other->position.x - piece->position.x,
                            other->position.y - piece->position.y);
    const float distanceSquared = way.x * way.x + way.y * way.y;

    if (piece->node.unknowne0 > 0 && other->node.unknowne0 > 0) {
        static const float D_5835348 = D_5834644 * D_5834644;
        if (distanceSquared > 0.0f && distanceSquared < D_5835348) {
            bool meets = piece->node.unknown450 != other->node.unknown450;
            if (!meets) {
                for (int i = 0; i < piece->node.linkCount; ++i) {
                    if (piece->node.linkedNodes[i] == &other->node) {
                        meets = true;
                        break;
                    }
                }
            }
            if (meets)
                FUN_00b6b670(&piece->node, &other->node);
        }

        static const float D_5835358 = D_5834648 * D_5834648;
        if (piece->node.unknown450 != other->node.unknown450 && distanceSquared > 0.0f &&
            distanceSquared < D_5835358) {
            if (distanceSquared < piece->nearest.distanceSquared) {
                piece->nearest.piece = other;
                piece->nearest.distanceSquared = distanceSquared;
                piece->nearest.way = way;
            }
            if (distanceSquared < other->nearest.distanceSquared) {
                other->nearest.piece = piece;
                other->nearest.distanceSquared = distanceSquared;
                other->nearest.way = Point0139c660(-way.x, -way.y);
            }
        }
    }

    if (distanceSquared > 0.0f) {
        const float reach = piece->node.unknown468 + other->node.unknown468;
        const float reachSquared = reach * reach;
        if (distanceSquared < reachSquared) {
            const Point0139c660 apart(other->position.x - piece->position.x,
                                      other->position.y - piece->position.y);
            const float lengthSquared = apart.x * apart.x + apart.y * apart.y;
            Point0139c660 push;
            if (lengthSquared < reachSquared) {
                const float scale = 1.0f / sqrtf(lengthSquared);
                const float strength = (reachSquared - lengthSquared) / reachSquared * 300.0f;
                push = Point0139c660(apart.x * scale * strength, apart.y * scale * strength);
            } else {
                push = Point0139c660::zero();
            }
            piece->unknown20.x -= push.x;
            piece->unknown20.y -= push.y;
            other->unknown20.x += push.x;
            other->unknown20.y += push.y;
        }
    }
}
