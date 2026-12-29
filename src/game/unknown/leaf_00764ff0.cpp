/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac990.h"

/* derived names: a rotation with its axis reversed (x, y and z negated, w
 * copied as it is) */
static inline Quaternion conjugate(const Float4A &q) /* derived name */
{
    return Quaternion(-q.x, -q.y, -q.z, q.w);
}

/* derived names: slot 14 of the vtable at 0x16ac990: the body at +0x68 put
 * back to its point and rotation; then, unless the body's int at +0x1330 is
 * set or nothing is held at +0x118, the body is turned and moved: by the
 * object held at +0x120 when there is one (its rotation turned back by the
 * rotation at +0x130 and made unit length, its point less the offset at
 * +0x140; the held object read again for the point), else by the pose */
void Object016ac990::slot14(Pose0077bac0 *pose)
{
    goHome();
    if (unknown68->record1330.state || !held118.get())
        return;
    if (held120.get()) {
        Quaternion turn;
        const Quaternion back = conjugate(unknown130);
        Quaternion product;
        FUN_013439c0(&product.xyzw, &back.xyzw, &held120.get()->rotDelta.xyzw);
        turn = normalized(product);
        const Float4A &point = held120.get()->posDelta;
        const Vector0077bac0 offset(point.x - unknown140.x, point.y - unknown140.y,
                                    point.z - unknown140.z);
        unknown68->turn(turn.xyzw);
        unknown68->move(offset);
    } else {
        follow(pose);
    }
}
