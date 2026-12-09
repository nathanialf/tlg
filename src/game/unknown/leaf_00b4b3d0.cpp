/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_dispatcher00c644d0.h"
#include "tlg_game_name.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b64f8.h"
#include "tlg_game_object016b85e0.h"

/* derived name: a level moved toward its target at a rate for the time
 * passed, up or down, and held at the target once reached */
static inline void approach(float &level, float target, float time, float rate) /* derived name */
{
    const float distance = target - level;
    if (distance < 0) {
        level -= time * rate;
        if (level < target)
            level = target;
    } else if (distance > 0) {
        level += time * rate;
        if (level > target)
            level = target;
    }
}

/* derived name: the name of a marker that no node holds */
static const Name &standalone() /* derived name */
{
    static const Name name("standalone", false);
    return name;
}

/* derived name: slot 9 of the vtable at 0x16b64f8 (Object016b64f8), the
 * update for the time passed: the two levels stepped toward their targets
 * while +0x80 is set; then, for the first 300 updates (none while the node
 * is marked, which starts the count again), the count raised, and at the
 * 300th the end marker posted with the object's name and its node's (or
 * "standalone") */
// NONMATCHING: equal in the module under remat-01 (D104, land1692), 864 bytes; not a row: the
// layout cannot place the function's static `sndEnd` (no D_<hex> name: its address in the base
// is not yet read from the guard's and the static's references).
void FUN_00b4b3d0(Object016b64f8 *self, float time) /* derived name */
{
    if (self->unknown80) {
        approach(self->level8c, self->target88, time, 1.4285f);
        approach(self->level98, self->target94, time, 142.85f);
    }
    if (self->ticks18c < 300) {
        if (self->node && (self->node->unknown24 & 1)) {
            self->ticks18c = 0;
            return;
        }
        if (++self->ticks18c == 300) {
            static const Name sndEnd("SoundMarker.SndEnd", false);
            const Name &holder = self->node ? self->node->name : standalone();
            Name a = sndEnd;
            Name b = self->name;
            Name c = holder;
            D_5938c40->links->send(a, b, c);
        }
    }
}
