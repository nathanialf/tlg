/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c0f78.h"

/* derived name: a callback FUN_0104c900 passes to FUN_010622f0 (lea at
 * 0x104f04f): when its int argument is zero, the object at +0x2a0 put back
 * where the model stands, a tail call. The return type is not traced. */
void FUN_01051e30(Object016c0f78 *self, int flag)
{
    if (!flag) {
        self->object2a0->FUN_01053020();
    }
}
