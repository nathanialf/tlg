/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_charactercontrollerext.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_counted00474a20.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

extern Type00503fb0 *D_58143e0; /* derived name: CharacterControllerExt's type */

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* the template's addUnique over names, compiled once in leaf_004cd930.cpp */
extern template void Array05943280<Name>::addUnique(const Name &);

/* derived name: a script C function: for a node argument (of the type
 * D_5939080 points to or one derived from it), the name of its second
 * argument is added once to the "RequestControlCommands" of the node's first
 * CharacterControllerExt (the type D_58143e0 points to) when it names a
 * ControlCommand (the type D_5814dc8 points to, or one derived from it) this
 * thread may use. Returns 1, also
 * for any other first argument. */
int FUN_002a5610(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5939080))
        return 1;
    Object016b85e0 *node = static_cast<Object016b85e0 *>(object);
    Name name;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c91140(&second, &name);
    Object01343880 *component = node->findComponent(D_58143e0);
    if (findNamed<Counted00474a20>(name, D_5814dc8))
        static_cast<CharacterControllerExt *>(component)->requestControlCommands.addUnique(name);
    return 1;
}
