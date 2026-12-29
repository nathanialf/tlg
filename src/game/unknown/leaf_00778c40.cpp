/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016acfd0.h"
#include "tlg_libc.h"

/* derived names: slot 14 of the vtable at 0x16acfd0: the body put back home
 * (Object00774560::goHome); unless it is held, turned by the pose and, when
 * the pose's position is longer than 5e-5 (the length under -ffast-math: the
 * estimate times the square, zero for zero, `vrsqrtss` ... `vandnps`), moved
 * by that position less the body's vector at +0x1440; then the body's int at
 * +0x1b0c copied to +0x3c */
void Object016acfd0::slot14(Pose0077bac0 *pose)
{
    goHome();
    if (!unknown68->record1330.state) {
        unknown68->turn(pose->rotation.xyzw);
        const Float4A &position = pose->position;
        if (sqrtf(position.x * position.x + position.y * position.y + position.z * position.z) >
            5e-5f)
            unknown68->move(Vector0077bac0(position) -
                            Vector0077bac0(unknown68->record1330.unknown110));
    }
    unknown24.unknown18 = unknown68->onLand;
}
