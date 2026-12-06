/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_hks.h"

/* derived name: a script C function: for a node argument (of the type
 * D_5939080 points to or one derived from it) and a second argument naming
 * a type (D_5945a38's table), pushes the node's first component of that
 * type or one derived from it (null for none) and returns 1; 0 with
 * nothing pushed for any other argument, the empty name or a name of no
 * type */
// The reader is built before the object it fills is cleared (the base's `mov qword [rbp-0x68], 0`
// after the frame's size is read), and the search takes and drops the readers through one address
// (findComponent: `lea r14, [r13+0x30]`, `lock dec [r14]`).
int FUN_004779c0(lua_State *state) /* derived name */
{
    ArgumentReader00c8c290 reader(state);
    Object016b9108 *object = 0;
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5939080))
        return 0;
    Object016b85e0 *node = static_cast<Object016b85e0 *>(object);
    Name name = nameArgument(state, 2);
    if (name.index == 0)
        return 0;
    Type00503fb0 *type = D_5945a38->type(name);
    if (!type)
        return 0;
    FUN_00c89360(state, node->findComponent(type));
    return 1;
}
