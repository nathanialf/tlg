/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b56c0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_scripteval00a2efa0.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name */

extern Type00503fb0 *D_5939080; /* derived name: the node's type */

/* a C function registered as a script global under its name
 * (leaf_00c89b70.cpp) */
void FUN_00c89b70(lua_State *s, const char *name, int (*function)(lua_State *state));

/* the constructor FUN_00b36290: the base's (0xc55320, a call), the
 * members, the two nodes made under their names and handed this object as
 * their parent, the values at +0x270, then the update registered as a
 * script C function when the game has its script functions */
/* module-only: equal in a mini with leaf_00b36600.cpp (the update defined in
 * the module, its address a `lea`), leaf_00c89b70.cpp, leaf_0139e0d0.cpp and
 * leaf_00cbc5a0.cpp (the names' temporaries kept in registers once the node
 * maker is defined); single-unit the names are reloaded from their slots */
Object016b56c0::Object016b56c0(const Name &name)
    : Object016b85e0(name), queryType(0), areaId(0), areaCost(20.0f), yfit(0),
      raycastVUpperLimit(3.0f), raycastVBack(0)
{
    start.set(D_5945a38->object(Name("NavmeshChecker_S_NODE"), D_5939080));
    goal.set(D_5945a38->object(Name("NavmeshChecker_G_NODE"), D_5939080));
    FUN_00c55dd0(start.get(), this, 0);
    FUN_00c55dd0(goal.get(), this, 0);
    inFromExtents.set(0.3f, 5.0f, 0.3f, 1.0f);
    inToExtents.set(0.3f, 5.0f, 0.3f, 1.0f);
    if (Object016b89c8 *functions = D_5938c40->functions)
        FUN_00c89b70(functions->state(), "NavmeshCheckerUpdate", FUN_00b36600);
}

/* the destructor is the class's key function: this file emits the vtable */
Object016b56c0::~Object016b56c0()
{
    if (Object016b85e0 *node = start.get()) {
        FUN_00c57220(node);
        start.clear();
    }
    if (Object016b85e0 *node = goal.get()) {
        FUN_00c57220(node);
        goal.clear();
    }
    if (Pool016b56c0 *held = pool.get())
        held->close();
    pool.clear();
}
