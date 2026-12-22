/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_holder004b6fe0.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a8430.h"

/* derived names: sets the counted reference at +0x10 of the object to
 * another object, by compare-and-swap, then passes the object on with the
 * pointer at +0x50 to FUN_004b7270, a tail call. The classes are not
 * traced. */
struct Object00481980 { /* derived name */
    u8 unknown0[0x10];
    AtomicRef0045c470<Object016b9108> unknown10; /* +0x10 */
    u8 unknown18[0x38];
    Holder004b6fe0 *unknown50; /* +0x50 */
};

// NONMATCHING: 54/65, 218 bytes for 227: before the tail call the base tests
// the object again and passes null in a branch of its own (`test r15, r15;
// je; mov rsi, r15; jmp; xor esi, esi`), where the build passes it as it is:
// a select of the pointer and null kept as a branch (the parked class).
void FUN_00481980(Object00481980 *self, Object016a8430 *value) /* derived name */
{
    self->unknown10.set(value);
    self->unknown50->takeCondor(value);
}
