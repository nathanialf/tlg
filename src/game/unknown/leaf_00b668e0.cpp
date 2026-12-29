/* src/game/unknown/leaf_00b668e0.cpp: two pieces of the spells against each
 * other (game region; docs/TARGETS.md). */
#include "tlg_libc.h"
#include "tlg_game_object016b6b30.h"

/* derived names: two distances set by the static initializer FUN_00b66e00 */
extern float D_5834644;
extern float D_5834648;

/* the free ends of the first node joined to the second's */
void FUN_00b6b670(Node0139c910 *node, Node0139c910 *other); /* derived name */

/* derived name: a squared distance that is not nothing and under a limit (0xb66a48 to 0xb66a56, and ahead of the
 * nodes' join) */
static inline bool isWithin(float distanceSquared, float limitSquared) /* derived name */
{
    return distanceSquared > 0.0f && distanceSquared < limitSquared;
}

void FUN_00b668e0(Piece00b66bf0 *piece, Piece00b66bf0 *other) /* derived name */
{
    const Point0139c660 way(other->position.x - piece->position.x,
                            other->position.y - piece->position.y);
    const float distanceSquared = way.x * way.x + way.y * way.y;

    if (piece->node.unknowne0 > 0 && other->node.unknowne0 > 0) {
        static const float D_5835348 = D_5834644 * D_5834644;
        if (isWithin(distanceSquared, D_5835348)) {
            if (piece->node.unknown450 != other->node.unknown450) {
                FUN_00b6b670(&piece->node, &other->node);
            } else {
                for (int i = 0; i < piece->node.linkCount; ++i) {
                    if (piece->node.linkedNodes[i] == &other->node) {
                        FUN_00b6b670(&piece->node, &other->node);
                        break;
                    }
                }
            }
        }

        static const float D_5835358 = D_5834648 * D_5834648;
        if (piece->node.unknown450 != other->node.unknown450 &&
            isWithin(distanceSquared, D_5835358)) {
            piece->nearest.keepNearer(other, way, distanceSquared);
            other->nearest.keepNearer(piece, Point0139c660(-way.x, -way.y), distanceSquared);
        }
    }

    if (distanceSquared > 0.0f) {
        const float reach = other->node.unknown468 + piece->node.unknown468;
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
