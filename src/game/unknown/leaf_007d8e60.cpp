/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_holder057ca570.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived names: a script C function: reads its first argument as a Name
 * (FUN_00c91140) and pushes, as a number, what the table at +0x68 of the
 * object answers for the name's string; returns 1 */
int FUN_007d8e60(lua_State *state) /* derived name */
{
    Name name;
    ArgumentReader00c8c290 reader(state);
    FUN_00c91140(&reader, &name);
    pushNumber(state,
               (*static_cast<Holder057ca570 *>(D_57ca570.get())->object28)->find(name.string()));
    return 1;
}
