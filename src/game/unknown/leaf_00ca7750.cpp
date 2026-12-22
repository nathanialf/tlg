/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cc398.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_table00ca41c0.h"

extern Type00503fb0 *D_59455b0; /* derived name: VertexClusterGroup's type (leaf_00caf910.cpp) */
extern Type00503fb0 *D_59455a0; /* derived name: its modifiers' type (leaf_00cac080.cpp) */

/* derived name: a new group, with no name (mode 0), its slot 5 called. A
 * function of its own: the empty name and the caller's reference share one
 * stack slot (0xca7769, 0xca77cc) */
static Object016cc398 *createGroup()
{
    Object016cc398 *group =
        static_cast<Object016cc398 *>(FUN_00cbc5a0(D_5945a38, D_59455b0, Name(), 0));
    group->slot5();
    return group;
}

/* derived name: the group of the vertex clusters made and put in the table
 * of counted objects (+0xf8 of the game, FUN_00c32940 passes it) under the
 * name of its modifiers' type, where their constructor looks for it
 * (0xca34c0); 1 */
int FUN_00ca7750(Table00ca41c0 *objects) /* derived name */
{
    Object016cc398 *group = createGroup();
    objects->put(D_59455a0->name, D_59455a0->name.index, group);
    return 1;
}
