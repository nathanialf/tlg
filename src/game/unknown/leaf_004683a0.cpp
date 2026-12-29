/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_node.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_simplesoldierai2ext.h"

/* derived names: the script C function "Soldier_IsWaitingForDelete"
 * (FUN_002212a0 registers it through FUN_00c89b70, lea at 0x222ffa): reads
 * its first argument as an object through FUN_00c8c290 with a reader of the
 * frame (as leaf_0046f650.cpp's); when it is a node of the type D_5939080
 * points to (or one derived from it) with bit 0 of its +0x24 set and a
 * component of the type D_57d4a68 points to, pushes whether the first such
 * component's int at +0x47c (FUN_0046f290 makes it 5) is not 0, else the
 * string "not exist"; returns 1. The C function's own name is unknown. */

extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */

int FUN_004683a0(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_5939080)) {
        Object016b85e0 *node = static_cast<Object016b85e0 *>(object);
        if (node->unknown24 & 1) {
            SimpleSoldierAi2Ext *component =
                static_cast<SimpleSoldierAi2Ext *>(node->findComponent(D_57d4a68));
            if (component) {
                if (component->unknown47c != 0)
                    pushBoolean(state, true);
                else
                    pushBoolean(state, false);
                return 1;
            }
        }
    }
    pushString(state, "not exist");
    return 1;
}
