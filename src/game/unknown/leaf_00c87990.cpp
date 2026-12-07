/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern Type00503fb0 *D_5938708; /* derived name: the decal holder's type */

/* derived names: a node of D_5938708's type: its decals, an array of
 * counted references with its own lock at +0x24c (FUN_00c2a2e0 takes it),
 * right after the node's fields */
class Decals00c87990 : public Object016b85e0 /* derived name */
{
  public:
    Array01343a80<Ref00503fb0<Object016b9108>> decals; /* +0x238 */
};

/* derived name: the holder's decals replaced by a copy of `decals` under
 * the array's lock (its body not written) */
void FUN_00c2a2e0(Decals00c87990 *holder, const Array01343a80<Ref00503fb0<Object016b9108>> &decals);

/* derived name: an argument's string, null past the frame's top */
static inline const char *stringArgument(lua_State *state, int argument)
{
    HksObject *value = state->base + (argument - 1);
    return value < state->top ? FUN_00db6b20(state, value, 0) : 0;
}

/* derived names: the script C function "AddDecal" (FUN_00c83870's
 * registration names it): the first argument names a node; when it is a
 * decal holder, the second and third arguments' strings are read (and not
 * used in this build), and the holder's decals are set again from a copy
 * that drops the first one when all sixteen are taken. No result. The
 * holder is looked up a second time as a usable named object (the node's
 * walk has no null test: its result is used). */
// NONMATCHING: in a probe module (this unit, func_00503fb0.cpp, func_00cbb000.cpp, func_00c14bc0.cpp,
// leaf_0139e0d0.cpp) every block is the base's (989 bytes for 979; the string at -0x40 and the copy at
// -0x60 as the base has them, the copy's counter 32-bit with `movsxd`). Left: the node's walk keeps the
// type in rax and walks a copy in rdx where the build reloads it after the loop; the copy's destructor
// reads its block again at each element where the base holds it in r15; the probe's thread flags are
// general-dynamic calls (a third spill, frame 0x58 for 0x48), not the module's form.
int FUN_00c87990(lua_State *state)
{
    HashedString string;
    FUN_00e81bd0(&string, state, 1);
    Name name(string);
    Object016b85e0 *node = static_cast<Object016b85e0 *>(
        kindOf(static_cast<Object016b9108 *>(D_17ac870[name.index].record18), D_5939080));
    if (isA(node, D_5938708)) {
        stringArgument(state, 2);
        stringArgument(state, 3);
        Object016b9108 *object = usableNamed(name);
        Decals00c87990 *holder =
            object ? static_cast<Decals00c87990 *>(kindOf(object, D_5938708)) : 0;
        Array01343a80<Ref00503fb0<Object016b9108>> decals;
        for (unsigned i = holder->decals.size() == 16; i < holder->decals.size(); ++i)
            decals.push(holder->decals.at(i));
        FUN_00c2a2e0(holder, decals);
    }
    return 0;
}
