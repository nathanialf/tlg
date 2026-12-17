/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016a78c8.h"
#include "tlg_game_object016aed28.h"

extern Type00503fb0 *D_57cb390; /* derived name */

/* derived names: a script C function: the object its first argument holds,
 * when it is of the type D_57cb390 points to (or one derived from it), is
 * referenced (0x46e661) and appended to the references of the object the
 * world's object at +0x38 owns (+0x908); returns 0 (no results). */
// NONMATCHING: 39/234 in a mini with func_00503fb0.cpp (the walk in line there, a call alone), every
// block the base's in order (round 1858E, 2 compiles). Left: the wait loop's registers (the base spills
// the object and its count's address, [rbp-0x90] and [rbp-0x98], and keeps the frame addresses in rbx and
// r13 across the loop; here they stay in r14 and r15), and the argument's release tests its pointer for
// null after the unlock in the base (`test r14, r14` at 0x46e841), not here.
int FUN_0046e5a0(lua_State *state) /* derived name */
{
    Object016b9108 *object = objectArgument(state, D_57cb390);
    if (!object)
        return 0;
    AtomicRef0045c470<Object016b9108> reference(object);
    D_57c9390->game()->owned->addReference(reference);
    return 0;
}
