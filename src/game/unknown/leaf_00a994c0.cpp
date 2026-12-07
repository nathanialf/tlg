/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

extern Type00503fb0 *D_5829b28; /* derived name: the node's type */
extern Type00503fb0 *D_5829b30; /* derived name: its children's type */

/* derived names: a script C function (no caller; its registration not
 * traced): a new table is pushed, then when the first argument holds a node
 * of the type D_5829b28 points to, each of its children of the type
 * D_5829b30 points to (FUN_00c57870 with a cursor) is gathered and put in
 * the table under its number from 1 (FUN_00c89360 pushes it); returns 1, the
 * table. */
// NONMATCHING: mini with func_00503fb0.cpp and leaf_0139e0d0.cpp 37/188, 638 bytes for 716: the push's growth (count + 1 + min((count + 1) / 2 + 1, 0x80000), capped at 0x1fffffff) is computed in the base from a second induction variable (r14 from 1, `shr ecx, 1; mov eax, -2; sub eax, ecx; cmp eax, 0xfff7ffff; cmovbe; neg`) where the build derives it from the new count; the heap index is a general-dynamic TLS call in the mini (initial-exec `fs:0` in the base), and the registers follow. The reader, the table, the type tests and the gathering order are the base's.
int FUN_00a994c0(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    FUN_00d91880(state, 0, 0);
    if (object && object->isKindOf(D_5829b28)) {
        Object016b85e0 *node = static_cast<Object016b85e0 *>(object);
        Array05943280<Object016b85e0 *> children;
        int cursor = 0;
        for (Object016b85e0 *child = FUN_00c57870(node, D_5829b30, &cursor); child;
             child = FUN_00c57870(node, D_5829b30, &cursor))
            children.push(child);
        for (unsigned i = 0; i < children.size(); ++i) {
            pushNumber(state, float(int(i + 1)));
            FUN_00c89360(state, children[i]);
            setTable(state);
        }
    }
    return 1;
}
