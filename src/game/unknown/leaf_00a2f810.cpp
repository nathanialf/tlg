/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gameobjectext.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b1d98.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"

Object016b1d98::~Object016b1d98()
{
    pool.shutdown();
}

extern Type00503fb0 *D_581b510; /* derived name */
extern Name D_582790c;          /* derived name: the name of the component slot 8 keeps */

/* slot 8: in mode 1, unless the node has a component of D_581b510's type
 * named D_582790c, one is made under the empty name, named so and added
 * under the world's write lock */
// NONMATCHING: 112/121 in a module with func_00503fb0.cpp, func_00d8f040.cpp
// and leaf_00cbc5a0.cpp (the empty name's release folds once FUN_00cbc5a0's
// body is seen), 490 bytes as the base's (3 compiles): in the search the
// count and the found component swap eax and ecx (the base keeps the count in
// ecx and the component in rax); every instruction else is the base's. The
// search by findComponent() and a loop with its test at the end give the
// same 112 (rounds 2932D, 2934D).
void Object016b1d98::slot8()
{
    if (type != 1)
        return;
    unsigned next = 0;
    while (Object01343880 *component = nextComponent(D_581b510, next)) {
        if (static_cast<GameObjectExt *>(component)->name == D_582790c)
            return;
    }
    GameObjectExt *made = static_cast<GameObjectExt *>(D_5945a38->object(Name(), D_581b510));
    made->name = D_582790c;
    D_5938c40->world->lockWrite();
    addChild(made);
    D_5938c40->world->unlockWrite();
}
