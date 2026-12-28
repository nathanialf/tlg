/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_holder004b6fe0.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a96d0.h"

/* derived names: sets the counted reference at +0x8 of the object to
 * another object, by compare-and-swap, then passes the object on with the
 * pointer at +0x50 to FUN_004b6d00, a tail call. The classes are not
 * traced. */
struct Record057c9390_38_900 { /* derived name */
    u8 unknown0[0x8];
    AtomicRef0045c470<Object016b9108> unknown8; /* +0x8 */
    u8 unknown10[0x40];
    Holder004b6fe0 *unknown50; /* +0x50 */
};

// The pointer and null are handed on by two calls, whose tails the compiler joins behind the argument
// (`test r15, r15; je; mov rsi, r15; jmp; xor esi, esi`, 0x48195a)
void FUN_00481890(Record057c9390_38_900 *record, Object016b9108 *object) /* derived name */
{
    record->unknown8.set(object);
    if (object)
        record->unknown50->takePlayer(static_cast<Object016a96d0 *>(object));
    else
        record->unknown50->takePlayer(0);
}
