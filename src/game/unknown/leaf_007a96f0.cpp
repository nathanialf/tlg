/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00774560.h"
#include "tlg_game_object00c14000.h"
#include "tlg_game_object016add18.h"

void FUN_00c14490(Object016b7e70 *object, unsigned index); /* derived name; not traced */

/* derived names: slot 6 of the vtable at 0x16add18: a started constraint's
 * time goes on and it is placed from its joint (brought up to date when
 * marked stale): the joint's position turned by `rotation` and moved by
 * `position`, the joint's rotation after `rotation`, both handed to
 * FUN_007a7ef0; then its limits kept as leaf_007aa080.cpp's. */
void Object016add18::slot6(const Quaternion &rotation, const Float4A &position, float elapsed)
{
    if (isActive) {
        elapsedTime += elapsed;
        Object016b7e70 *pose = poseb8;
        unsigned joint = jointc8;
        if (pose->marks[joint] & 2) {
            FUN_00c14490(pose, joint);
            pose->marks[joint] &= ~2;
        }
        const Entry00c14000 &placement = pose->entries40[joint];
        const Float4A placed =
            FUN_01343bb0(placement.transform.position, rotation.xyzw) + Vector0077bac0(position);
        Quaternion product;
        FUN_013439c0(&product.xyzw, &rotation.xyzw, &placement.transform.rotation.xyzw);
        FUN_007a7ef0(product.xyzw, placed);
        FUN_007a86a0();
    }
}
