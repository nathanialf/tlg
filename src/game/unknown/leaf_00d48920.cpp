/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_counted00c23a40.h"
#include "tlg_game_object016ba510.h"
#include "tlg_game_registry00cb8240.h"

/* derived name: the table of every Object016ba510 made (the record of its
 * type, leaf_00d48670.cpp's D_5948c38, seen as the table it is here) */
extern Registry00cb8240 *D_5948c38;

struct Owner00d2fff0; /* derived name; leaf_00d2fff0.cpp */

/* the object appended to the owner's array (leaf_00d2fff0.cpp) */
void FUN_00d2fff0(Owner00d2fff0 *self, Counted00c23a40 *object);

/* derived names: every Object016ba510 stepped by `delta` (from
 * FUN_00d3b1c0): one that is on (bit 0 at +0x24), not stopped (bit 0 at
 * +0x238) and holds both references it blends between: at the end of the
 * blend the next one made current and the blend restarted; else, blending
 * between two over a length, the fraction raised by delta over the length
 * up to 1 and the object handed to the owner (FUN_00d2fff0); then +0x268
 * copied to +0x284 */
// NONMATCHING: single-unit the array's constructor and destructor are calls
// (their bodies are in leaf_0139e0d0.cpp and leaf_00ebf3f0.cpp); in a mini
// with those units and leaf_00cb8240.cpp every instruction of the loop is
// the base's, but the stack guard's address is kept in r14 over the loop,
// so self is spilled (frame 0x48, the base 0x38: it loads the guard again
// after the loop and keeps self in r14); the thread's heap is read through
// __tls_get_addr there, a call the base's initial-exec read does not have
void FUN_00d48920(Owner00d2fff0 *self, float delta) /* derived name */
{
    Array01343a80<Object016b9108 *> objects;
    const unsigned count = FUN_00cb8240(D_5948c38, &objects);
    for (unsigned i = 0; i < count; ++i) {
        Object016ba510 *object = static_cast<Object016ba510 *>(objects.at(i));
        if (!(object->unknown24 & 1) || (object->unknown238 & 1))
            continue;
        if (!object->held[object->current].get() || !object->held[object->next].get())
            continue;
        float progress = object->progress;
        if (progress == 1.0f) {
            object->current = object->next;
            progress = 0.0f;
        } else if (object->current != object->next && object->length > 0.0f) {
            progress = progress + delta / object->length;
            if (!(progress < 1.0f))
                progress = 1.0f;
            FUN_00d2fff0(self,
                         static_cast<Counted00c23a40 *>(static_cast<Counted00c14bc0 *>(object)));
        }
        object->progress = progress;
        object->unknown284 = object->unknown268;
    }
}
