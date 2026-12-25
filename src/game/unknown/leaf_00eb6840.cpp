/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_dispatcher00c644d0.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016d3628.h"

/* derived names: the sound runtime's callback for a sound that carries
 * markers, handed over twice by FUN_00eb6be0 (0xeb751e under
 * "SetCallbackHandler", 0xeb75ce) and called through the pointer alone. An
 * event with a marker's name posts that marker to the dispatcher, for the
 * receivers of the message the sound was started with: the kinds 0, 16 and 35
 * by the name (0xeb6a28), 36 with its number too (0xeb6897), which alone gives
 * 1 back. The first and the fourth argument are not read; their types are
 * INFERRED. What the kinds stand for is not traced. */
// NONMATCHING: 925 bytes of 923, 161/220 (round 2520E): the second name's index is copied later than the base's (0xeb690f, 0xeb6aa3)
int FUN_00eb6840(void *, int event, int number, int, const char *marker,
                 const Object016a7620 *started) /* derived name */
{
    if (!marker)
        return 0;
    switch (event) {
    case 0:
    case 16:
    case 35: {
        Object016d3628 message(*started, marker);
        D_5938c40->links->sendCopy(message);
        break;
    }
    case 36: {
        Object016d3628 message(*started, marker, number);
        D_5938c40->links->sendCopy(message);
        return 1;
    }
    }
    return 0;
}
