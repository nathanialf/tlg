/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_object0135f9e0.h"

/* derived name: the type of the holder made at +0x40 (`mov rsi,
 * [0x59459e8]` at 0x618c6d) */
extern Type00503fb0 *D_59459e8;
/* derived name: the type of the objects the holder takes */
extern Type00503fb0 *D_58136c8;

/* derived names: the object at +0x38: its objects at +0x40 */
struct Source00618ba0 { /* derived name */
    u8 unknown0[0x40];
    Array05943280<Object016b9108 *> objects; /* +0x40 */
};

/* derived names: FUN_00618dc0's object; only the two fields used here are
 * traced */
struct Owner00618ba0 { /* derived name */
    u8 unknown0[0x38];
    Source00618ba0 *source;                   /* +0x38 */
    AtomicRef0045c470<Object016b9108> held40; /* +0x40 */
};

/* derived name: with a source, the reference at +0x40 emptied by
 * compare-and-swap and set to a new holder of the type at 0x59459e8 made
 * under the empty name; then each object of the source of the type at
 * 0x58136c8 (or one derived from it) is appended to the holder */
void FUN_00618ba0(Owner00618ba0 *self) /* derived name */
{
    if (!self->source)
        return;
    self->held40.clear();
    self->held40.set(static_cast<Object0135f9e0 *>(D_5945a38->object(Name(), D_59459e8)));
    Source00618ba0 *source = self->source;
    for (unsigned i = 0; i < source->objects.size(); ++i) {
        Object016b9108 *object = source->objects.at(i);
        if (object->isKindOf(D_58136c8))
            static_cast<Object0135f9e0 *>(self->held40.get())->add(object);
    }
}
