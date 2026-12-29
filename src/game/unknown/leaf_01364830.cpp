/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>
#include "tlg_libc.h"

#include "tlg_game_object0136a700.h"
#include "tlg_game_vector.h"

/* derived names: the w and y axes of func_006dbd70.cpp's unit (its VECTOR_W
 * and VECTOR_Y, config/header_statics.base.txt) */
extern Vector4 D_5814c80;
extern Vector4 D_5814c90;

/* derived name: the record emptied, its points the w and y axes, its indices -1 */
void Record01364830::reset()
{
    isDetect = 0;
    isDetectForward = 0;
    isDetectLanding = 0;
    heightDiff = FLT_MAX;
    point10 = Float4A(D_5814c80);
    point20 = Float4A(D_5814c90);
    point30 = Float4A(D_5814c90);
    memset(&groundAngles, 0, sizeof(groundAngles));
    held70.clear();
    held78.clear();
    pair80 = Pair01364660(-1, -1);
    hit90.reset();
    unknown108 = 0;
    memset(cleared114, 0, sizeof(cleared114));
    unknown124 = 0;
    index128 = -1;
    point130 = Float4A(D_5814c80);
    point140 = Float4A(D_5814c90);
    held150.clear();
    hit160.reset();
    memset(&angles1d0, 0, sizeof(angles1d0));
    unknown1e0 = 0;
    best1e4 = -FLT_MAX;
    unknown1ec = 0.0f;
    unknown1f0 = 0;
    unknown104 = 1;
    memset(cleared1f8, 0, sizeof(cleared1f8));
    unknown20c[0] = 1;
    unknown20c[1] = 0;
    unknown20c[2] = 0;
    unknown20c[3] = 0;
}
