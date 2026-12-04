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
// NONMATCHING: 11/292 (round 618D): KeptTable00724ca0::find is a call here, inlined in the base (FUN_00724ca0's
// note); its lock's wait loop is D88's open class
int FUN_00404620(lua_State *state)
{
    KeptTable00724ca0 *table = D_57c9390->unknown38->kept;
    Name name;
    ArgumentReader00c8c290 reader(state);
    FUN_00c91140(&reader, &name);
    FUN_00c89360(state, table->find(name.string()));
    return 1;
}
