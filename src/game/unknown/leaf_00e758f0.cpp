/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object05945a38.h"
#include "tlg_hks.h"

extern Type00503fb0 *D_5939080; /* derived name: the node's type (leaf_00e6d420.cpp) */

void FUN_00c55dd0(Object016b85e0 *node, Object016b85e0 *parent, int flags); /* derived name */

/* derived name: Lua's lua_isstring: an argument holding a string or a
 * number (as leaf_00e778e0.cpp's) */
static inline bool isString(lua_State *state, int argument)
{
    const HksObject *value = state->base + (argument - 1);
    if (!(value < state->top))
        return false;
    const int type = value->type & 0xf;
    return type == 4 || type == 3;
}

/* derived names: the script C function "NewObject" (FUN_00e77a00 registers
 * it, as leaf_00e778e0.cpp's siblings): with a first argument holding a
 * string, the object of the type that string names is made (FUN_00cbc5a0,
 * mode 0) under the second argument's name (the empty name when it holds no
 * string); a node is put in the world (FUN_00c55dd0) unless the third
 * argument is false; the object is pushed (FUN_00c89360) and its flag 2 at
 * +0x16 set. Returns 1 with the object, else 0 (no results). */
// NONMATCHING: 596 bytes for 628 in a mini with func_00503fb0.cpp and leaf_00cbc5a0.cpp (round
// 1775E, two compiles: the registry's object() by the type's name gives the base's walk and call,
// 0xe75a3f to 0xe75a6e, and ::isKindOf is inline in the mini as in the base). Left, both untested
// leads read from the base: (1) the second name's STRING is chosen, not the name: both arms write
// a hashed string to the one slot the first argument's reader used ([rbp-0x58]: 0xe759ec the
// empty string's two words, `movabs rax, 0x1000000000000`) and one intern call follows: the
// choice is between two hashed strings and the Name is made from the chosen one; (2) the third
// argument's flag is an int in a stack slot (`mov dword [rbp-0x5c], 1`; `setne al; movzx; mov
// [rbp-0x5c], eax`; `cmp dword [rbp-0x5c], 0`): an int set to 1 and assigned under the type
// test, not a bool chosen by ?:.
int FUN_00e758f0(lua_State *state) /* derived name */
{
    int result = 0;
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count > 0 && isString(state, 1)) {
        Name className = nameArgument(state, 1);
        const HashedString none = {"", 0, 0, 1};
        Name name = typeOf(state, 2) == 4 ? nameArgument(state, 2) : Name(none);
        const bool placed = typeOf(state, 3) == 1 ? toBoolean(state, 3) : true;
        if (Object016b9108 *object = D_5945a38->object(className, name)) {
            if (placed && object->isKindOf(D_5939080))
                FUN_00c55dd0(static_cast<Object016b85e0 *>(object),
                             reinterpret_cast<Object016b85e0 *>(D_5938c40->world), 0);
            FUN_00c89360(state, object);
            object->flags16 |= 2;
            result = 1;
        }
    }
    return result;
}
