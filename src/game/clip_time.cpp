/* src/game/clip_time.cpp: a played time brought into a clip's span. It has no
 * address of its own in the base: the link inlines it at each caller
 * (FUN_01475660 at 0x14756f5 to 0x14757b5, and its copies). The span's begin and
 * end are made before its length is tested: FUN_01068100 loads 1/30 once for the
 * three products (0x106814d), FUN_0059cc80 keeps it over its walk (0x59cd46). The
 * frames and the flag come by reference: FUN_01068100 ends with plain calls
 * (0x106825e to 0x1068295), which a caller whose locals' addresses are handed out
 * keeps when the link then puts this function in line. */
#include "tlg_game_clipposition01475660.h"

float timeInSpan(float played, const unsigned &first, const unsigned &last,
                 const unsigned &loops) /* derived name */
{
    const float begin = (float)first * (1.0f / 30.0f);
    const float end = (float)last * (1.0f / 30.0f);
    const float length = end - begin;
    if (length == 0.0f)
        return 0.0f;
    if (end <= played) {
        const float wrapped = wrapTime(played - begin, length, loops) + begin;
        return loops == 0 ? end : wrapped;
    }
    if (begin > played) {
        const float wrapped = end - wrapTime(begin - played, length, loops);
        return loops == 0 ? begin : wrapped;
    }
    return played;
}
