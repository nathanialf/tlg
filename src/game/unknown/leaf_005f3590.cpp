/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_record0052d2f0.h"
#include "tlg_hks.h"

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */
void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name);              /* derived name */

extern Type00503fb0 *D_57db090; /* derived name: the object's type (leaf_005f3770.cpp) */

/* derived names: a script C function: the object its first argument names
 * (of the type D_57db090 points to) gets a record of the names its second
 * and third arguments hold (FUN_0052c610); returns 0 (no results) */
int FUN_005f3590(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state, 0);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_57db090)) {
        Name first;
        ArgumentReader00c8c290 firstReader(state, 1);
        FUN_00c91140(&firstReader, &first);
        Name second;
        ArgumentReader00c8c290 secondReader(state, 2);
        FUN_00c91140(&secondReader, &second);
        FUN_0052c610(static_cast<Owner0052c610 *>(object), first, second);
    }
    return 0;
}
