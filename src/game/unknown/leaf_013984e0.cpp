/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cf9f8.h"

/* derived names: slot 7 of the vtable at 0x16cf9f8 (its pointer at
 * 0x16cfa40; also at 0x16cfd50 and 0x16cfdf0) and, through the thunk
 * 0x1397f30 (this - 0x38, the body inlined into it), the one slot of the
 * base at +0x38: the context's view, when there is one, given the object's
 * scale; then the motion's constants from the velocity's factor and the
 * acceleration, for one layer (FUN_01399fd0 and its thunk FUN_01397b50 hand
 * over two); returns 1. */
int Object016cf9f8::FUN_013984e0(Context013984e0 *context)
{
    if (View013984e0 *view = context->view) {
        context->unknown1c = unknown98 ? 2 : 1;
        view->scale = Float4(scale.x, scale.y, 1.0f, 1.0f);
    }
    Constants01376390 *constants = context->view->constants;
    constants->setMotion(
        MotionValues01376390(damping, acceleration, second.centre.x, second.centre.y));
    return 1;
}
