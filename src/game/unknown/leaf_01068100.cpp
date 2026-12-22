/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_clipposition01475660.h"
#include "tlg_game_node.h"

/* derived names: a clip held by a counted reference and the time it is
 * played at */
struct HeldClip01068100 {                   /* derived name */
    AtomicRef0045c470<Target0059d4e0> clip; /* +0x0 */
    const float *time;                      /* +0x8: seconds */
};

/* derived names: the player of a clip */
struct Player01068100 { /* derived name */
    u8 unknown0[0x380];
    HeldClip01068100 held; /* +0x380 */
};

/* derived names: where the player's clip is at its time, the clip held by a
 * reference of the function's own meanwhile */
void FUN_01068100(const Player01068100 *self, ClipPosition013fa6f0 *position) /* derived name */
{
    const float *time = self->held.time;
    const AtomicRef0045c470<Target0059d4e0> clip = self->held.clip;
    placeClip(position, time, clip.get());
}
