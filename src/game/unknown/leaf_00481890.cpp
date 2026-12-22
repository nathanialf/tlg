/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_holder004b6fe0.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a96d0.h"

/* derived names: sets the counted reference at +0x8 of the object to
 * another object, by compare-and-swap, then passes the object on with the
 * pointer at +0x50 to FUN_004b6d00, a tail call. The classes are not
 * traced. */
struct Object00481890 { /* derived name */
    u8 unknown0[0x8];
    AtomicRef0045c470<Object016b9108> unknown8; /* +0x8 */
    u8 unknown10[0x40];
    Holder004b6fe0 *unknown50; /* +0x50 */
};

// NONMATCHING: 54/65, 218 bytes for 227: before the tail call the base tests
// the object again and passes null in a branch of its own (`test r15, r15;
// je; mov rsi, r15; jmp; xor esi, esi`), where the build passes it as it is:
// a select of the pointer and null kept as a branch (the parked class).
/* OPEN (FINISHING rule 6): its callers declare it under another signature; with one signature
 * the link inlines it into 0 rowed callers where the base calls it (round 513D: cost 220 at the
 * link, over its threshold of 175: one signature changes no row) */
void FUN_00481890(Object00481890 *self, Object016a96d0 *value) /* derived name */
{
    self->unknown8.set(value);
    self->unknown50->takePlayer(value);
}
