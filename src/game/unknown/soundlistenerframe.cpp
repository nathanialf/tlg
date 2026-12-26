/* src/game/unknown/soundlistenerframe.cpp: the listener's frame's own
 * function (game region; docs/TARGETS.md). */
#include "tlg_game_soundlistenerext.h"

/* A place's side and front in the frame: the place through the rows' first
 * and third floats, with the fourth row added, as one pair. No body of its
 * own is found in the executable: FUN_00eb6be0 holds it in line at three
 * sites, the pair as the two lanes of one register (0xeb7831 to 0xeb7898,
 * 0xeb8fab to 0xeb900f, 0xeb905c to 0xeb90c0). */
Float2 SoundListenerFrame::sideAndFront(float x, float y, float z) const /* derived name */
{
    return Float2(x * rows[0].x + y * rows[1].x + z * rows[2].x + rows[3].x,
                  x * rows[0].z + y * rows[1].z + z * rows[2].z + rows[3].z);
}
