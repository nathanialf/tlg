/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"

/* derived names: the script C function "StopAllVibration" (FUN_00c83870
 * registers it, lea at 0xc84efb): with exactly one argument, passes the
 * pointer the number FUN_00db6f40 reads from it selects (truncated to an int,
 * 0 when the frame is empty) in the array at +0x98 of the object the pointer
 * at 0x5938c40 holds to FUN_00c66970, and returns 0 (no results). The C
 * function's own name is unknown; the pointers' type is not traced. */
struct Member05938c40_98; /* derived name */

struct Object05938c40 { /* derived name */
    u8 unknown0[0x98];
    Member05938c40_98 *unknown98[1]; /* +0x98: indexed by the argument */
};

extern Object05938c40 *D_5938c40;

void FUN_00c66970(Member05938c40_98 *member); /* derived name */

int FUN_00c87540(lua_State *state) /* derived name */
{
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count == 1) {
        int index = toNumber(state, 1);
        FUN_00c66970(D_5938c40->unknown98[index]);
    }
    return 0;
}
