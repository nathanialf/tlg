/* src/include/tlg_game_pointing_spring.h: a spring of the registered camera
 * parameters (game region; docs/TARGETS.md): PointingCameraParam's
 * (tlg_game_object016cb5b8.h) and GameCameraParam's (tlg_game_object016ac060.h). */
#ifndef TLG_GAME_POINTING_SPRING_H
#define TLG_GAME_POINTING_SPRING_H

#include "tlg_game_float2.h"

/* derived names: a spring of a camera's parameters: a kind (+0x0, not
 * registered: 1, or 3 for an angle), then the registered "_Str", "_Range"
 * and "_Fric" (0x690560 and 0x66dcc0: each spring's four stores) */
struct PointingSpring { /* derived name */

    PointingSpring(float Str, float rangeX, float rangeY, float fricX, float fricY)
        : kind(1), Str(Str), Range(rangeX, rangeY), Fric(fricX, fricY)
    {
    }

    /* a spring of another kind: built as the first, then its kind set
     * (the stores of 3 at +0x60 and +0x280 follow the spring's others) */
    PointingSpring(int kind, float Str, float rangeX, float rangeY, float fricX, float fricY)
        : PointingSpring(Str, rangeX, rangeY, fricX, fricY)
    {
        this->kind = kind;
    }

    int kind;     /* +0x0 */
    float Str;    /* +0x4 */
    Float2 Range; /* +0x8 */
    Float2 Fric;  /* +0x10 */
};

#endif
