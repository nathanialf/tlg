/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_followcamera.h"

/* FUN_0061c4a0: FollowCamera's slot 7 (tlg_game_followcamera.h; its pointer
 * at 0x16abfb8 of the vtable at 0x16abf70): the float at +0xa0 copied to
 * +0x90 (`mov eax; mov`: a float load stored unchanged is an integer move). */
void FollowCamera::slot7(const Source0061aeb0 *)
{
    frame70.unknown20 = distance;
}
