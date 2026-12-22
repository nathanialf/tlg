/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object00c29c00.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern Type00503fb0 *D_5938708; /* derived name: the decal holder's type */

/* derived name: the object as a decal holder, null when it is not one (the
 * walk's answer a flag, `mov dl, 1` at 0xc87ad8, tested at 0xc87ae9) */
static inline Object00c29c00 *castDecals(Object016b9108 *object)
{
    return isA(object, D_5938708) ? static_cast<Object00c29c00 *>(object) : 0;
}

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
// NONMATCHING: round 2164C, 2 compiles, mini of 15 units: 204 of the build's instructions in the base's
// order but for registers up to FUN_00c2a2e0's call: the node's walk keeps the type in rax (0xc87a03) and the
// holder's cast answers a flag (`mov dl, 1` at 0xc87ad8). Left: the copy's destructor, a call to 0x134f620
// here, stands in line in the base (0xc87c23 to 0xc87d23, the block held in r15, the count read again): the
// copy's array is an instance of its own with one caller, though FUN_00c2a2e0 hands its elements by
// address to FUN_0138e360, the shared array's append (0xc2a3f9): its element type is not found. The
// registers (r12 for r15, the frame's two spills) follow from the destructor's.
int FUN_00c87990(lua_State *state)
{
    Name name = Name(HashedString(state, 1));
    Object016b9108 *object = static_cast<Object016b9108 *>(D_17ac870[name.index].record18);
    Object016b9108 *node = object->isKindOfInLine(D_5939080) ? object : 0;
    if (isA(node, D_5938708)) {
        stringArgument(state, 2);
        stringArgument(state, 3);
        Object016b9108 *usable = usableNamed(name);
        Object00c29c00 *holder = usable ? castDecals(usable) : 0;
        Array01343a80<Ref00503fb0<Object016b9108>> decals;
        for (unsigned i = holder->Decal.size() == 16; i < holder->Decal.size(); ++i)
            decals.push(holder->Decal.slot(i));
        holder->FUN_00c2a2e0(decals);
    }
    return 0;
}
