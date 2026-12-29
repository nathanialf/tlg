/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016ac8c8.h"

/* derived name: the complete destructor (the class: tlg_game_object016ac8c8.h) */
Object016ac8c8::~Object016ac8c8() {}

/* derived name: slot 14: the body put back home (Object00774560::goHome),
 * then, when the int at +0x1e4 is 1 and the body is held (+0x1330), the
 * vector at +0x110 scaled by the float at +0x174; the pose is not read */
void Object016ac8c8::slot14(Pose0077bac0 *)
{
    goHome();
    if (InnerState == 1 && unknown68->record1330.state)
        inheritVelocity = InheritVelocityContactDumping * inheritVelocity;
}
