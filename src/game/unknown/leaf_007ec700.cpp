/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016ae088.h"
#include "tlg_game_object016c8208.h"

/* derived name: the object an entry names found, or made, in the record
 * (not traced; leaf_00c24ac0.cpp) */
int FUN_00d44120(Member05938c40_38 *record, Object016b9108 **found, const Name &entry, int mode);

/* derived name: the object handed to the object at 0x5989c08 (not traced) */
void FUN_00d6c930(Object016c8208 *owner, Object016b9108 *object);

/* the script command (leaf_007f2e90.cpp) */
int FUN_007ecec0(lua_State *state); /* derived name */

/* derived name: DemoManager's initialise step, called once by the game's
 * start (FUN_001db8b0, 0x1ddcfa): the four animation graphs of the demos and
 * their lights' found by name, each kept when it is there; the links with
 * room for 64 made and put under the name of the markers' event with an
 * empty second name; the script command registered, which FUN_007ec5a0 takes
 * out; the manager handed to the tasks' owner */
void FUN_007ec700(Object016ae088 *self)
{
    Object016b9108 *found = 0;
    if (FUN_00d44120(D_5938c40->unknown38, &found, Name("game/graphs/demo/AnimGraph_Demo"), 0))
        self->held108.set(found);
    if (FUN_00d44120(D_5938c40->unknown38, &found, Name("game/graphs/demo/AnimGraph_Demo_Single"),
                     0))
        self->held110.set(found);
    if (FUN_00d44120(D_5938c40->unknown38, &found, Name("game/graphs/demo/AnimGraph_Demo_Custom"),
                     0))
        self->held118.set(found);
    if (FUN_00d44120(D_5938c40->unknown38, &found,
                     Name("game/graphs/demo/AnimGraph_Demo_Single_Custom"), 0))
        self->held120.set(found);
    if (FUN_00d44120(D_5938c40->unknown38, &found, Name("game/graphs/demo/DemoLightAnime"), 0))
        self->held128.set(found);
    self->held2e70.set(FUN_00c63220(0x40));
    FUN_00c633b0(D_5938c40->links, Name("Marker.phy_ChangeMotion2Dynamic.enter"), Name(),
                 self->held2e70);
    FUN_00c87e30(D_5938c40->functions, "DemoMngr_Command", FUN_007ecec0, "DemoMngr_Command()\n");
    FUN_00d6c930(D_5989c08, self);
}
