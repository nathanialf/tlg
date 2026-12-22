/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_character00724ca0.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_hks.h"

/* derived name: the game's record (tlg_game_speed.h's Game057c9390) seen
 * from here: its holder at +0x38 */
struct Record00404620 { /* derived name */
    u8 unknown0[0x38];
    Holder00404620 *unknown38; /* +0x38 */
};

extern Record00404620 *D_57c9390;

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived name: a script C function: the object the game's holder keeps
 * under the name its argument holds, pushed (nil for none); 1 result. The
 * table is read before the argument. */
// NONMATCHING: 290/292, 1146 bytes for 1146 (round 2178S). Left: the name's release takes the reload of the
// spilled index before the table's address (0x404a4c the other way): the post-RA scheduler's tie between the two
// (docs/DECISIONS-2.md D120 and D122 meet on the reload)
int FUN_00404620(lua_State *state)
{
    Object016cabc8 *kept = D_57c9390->unknown38->kept;
    Name name;
    ArgumentReader00c8c290 reader(state);
    FUN_00c91140(&reader, &name);
    Counted00c14bc0 *object;
    const bool found = kept->find(name.string(), &object);
    FUN_00c89360(state, found ? static_cast<Object016b9108 *>(object) : 0);
    return 1;
}
