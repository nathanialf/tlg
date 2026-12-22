/* src/game/wrap_time.cpp: a looping time without its whole lengths. It has no
 * address of its own in the base: the link inlines it into timeInSpan
 * (clip_time.cpp), whose sums around it are therefore kept as written
 * (0x1475758 to 0x1475766, 0x147579f to 0x14757ad). */
#include "tlg_game_clipposition01475660.h"
#include "tlg_libc.h"

float wrapTime(float time, float length, unsigned loops) /* derived name */
{
    const float lengths = time / length; /* derived name */
    const float cycles = loops ? lengths : 1.0f;
    return time - floorf(cycles) * length;
}
