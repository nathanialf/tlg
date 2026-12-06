/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"

/* derived name: the object FUN_00301ea0 updates (rdi; its fields are not
 * traced here) */
struct Object00301ea0; /* derived name */

/* the three names of the function's static list, the base's own strings */
extern const char D_15ca27a[9];
extern const char D_15ca283[10];
extern const char D_15ca28d[10];

/* derived name: a 0x525e-byte update that, at 0x305a85, builds a guarded
 * static list of three names (literal, at 0x5821fd8, guard 0x5821fd0) and
 * looks one of them up by index in a table of its object; the list's
 * compiler-written destructor is FUN_0098cbd0 (registered at 0x305b23),
 * which releases the names from the last to the first. */
// NONMATCHING: only the static list is written; the rest of the function is not (round 995B)
void FUN_00301ea0(Object00301ea0 *object, float value)
{
    static const Name D_5821fd8[] = {Name(D_15ca27a), Name(D_15ca283), Name(D_15ca28d)};
}
