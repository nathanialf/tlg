/* src/include/tlg_game_cursorray.h: the ray of the world under the cursor (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_CURSORRAY_H
#define TLG_GAME_CURSORRAY_H

#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016b9e98.h"
#include "tlg_game_object016ba2c8.h"
#include "tlg_math.h"

/* the point of the world under a place of the main view at a depth (it writes four lanes through
 * its first argument, the last one 1, 0x606e93 to 0x606ecb; func_006151c0.cpp) */
void FUN_006067a0(Float4A &point, int x, int y, float depth); /* derived name */

/* derived name: the points under the cursor at the main camera's near and far limits. The same
 * steps in FUN_007d7f90 (0x7d80a3 to 0x7d811c) and in FUN_007d8880 (0x7d8937 to 0x7d899c) */
static inline void cursorRay(Float4A &nearPoint, Float4A &farPoint)
{
    const Object016ba2c8 *viewport =
        static_cast<const Object016ba2c8 *>(D_5938c40->viewports[0].get());
    const Object016b9e98 *camera =
        static_cast<const Object016b9e98 *>(D_5938c40->world->Camera.get());
    const int x = D_5938c40->input.cursorX - viewport->xoff;
    const int y = D_5938c40->input.cursorY - viewport->yoff;
    FUN_006067a0(nearPoint, x, y, camera->minz);
    FUN_006067a0(farPoint, x, y, camera->maxz);
}

#endif
