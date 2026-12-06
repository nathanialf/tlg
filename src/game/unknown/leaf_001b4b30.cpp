/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_hks.h"

/* derived names: an entry of the game object's list of nodes to take out
 * later: the function that takes the node out (FUN_001b5930: out of its
 * parent, one reference dropped) and the node, which holds a reference of
 * the list's own */
struct Pending001b4b30 { /* derived name */
    int (*release)(Object016b85e0 *node);
    Object016b85e0 *node;
};

/* derived names: the game object (0x5938c40) as far as this function reads
 * it: the list at +0x8 and the node at +0x108 the new node goes under */
struct Object05938c40 { /* derived name */
    u8 unknown0[0x8];
    Array05943280<Pending001b4b30> pending; /* +0x8 */
    u8 unknown20[0xe8];
    Object016b85e0 *unknown108; /* +0x108 */
};

extern Object05938c40 *D_5938c40;
extern Type00503fb0 *D_5939080; /* derived name: the node's type */

extern const char D_155d813[12]; /* derived name: "TimeBlocker" */

int FUN_001b5930(Object016b85e0 *node); /* derived name */

/* derived names: the node's class, with the making as its own inline
 * function: the name's temporary ends inside it, so its release is gone
 * once the call is known not to change it (as Value00d48670's,
 * tlg_game_object016ba510.h: no release after the call at 0x1b4b6e) */
struct Node001b4b30 : Object016b85e0 {
    static Node001b4b30 *make()
    {
        return static_cast<Node001b4b30 *>(FUN_00cbc5a0(D_5945a38, D_5939080, Name(), 0));
    }
};

/* derived names: a script C function (its name not traced): a new node of
 * the type D_5939080 points to, named "TimeBlocker", put under the game
 * object's node at +0x108, entered with a reference in the game object's
 * list of nodes FUN_001b5930 takes out later, and pushed; 1 result */
int FUN_001b4b30(lua_State *state) /* derived name */
{
    Node001b4b30 *node = Node001b4b30::make();
    static Name D_57c9140(D_155d813, false);
    node->name210 = D_57c9140;
    FUN_00c55dd0(node, D_5938c40->unknown108, 0);
    addReference(node);
    Pending001b4b30 entry = {FUN_001b5930, node};
    D_5938c40->pending.push(entry);
    FUN_00c89360(state, node);
    return 1;
}
