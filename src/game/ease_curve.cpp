/* The cubic ease the flow nodes share (FlowEase, FUN_00c65ce0; the blend of
 * FUN_00c10900). Its home is unknown: the link puts it in line in every
 * caller and drops it. */
#include "tlg_game_ease_curve.h"

float easeCurve(float t, float first, float second)
{
    const float t2 = t * t;
    return t2 * t + (t2 * second + (1.0f - t) * t * first) * ((1.0f - t) * 3.0f);
}
