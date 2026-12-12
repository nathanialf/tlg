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
// NONMATCHING: 165 of 173 instructions, 628 bytes for 628, in a mini with func_00503fb0.cpp and
// leaf_00cbc5a0.cpp (round 1781E): every instruction but the stack slots. The second name is made
// from the string's fields (FUN_013baad0 over a name whose reference is taken): the field loads are
// forwarded from the empty arm's stores (hash, length and mark passed as constants, 0xe759e8 to
// 0xe759f6) and loaded once as a word in the reader's arm (`bextr`, 0xe759bd to 0xe759d2); the
// by-value Name(HashedString) reads the word whole after the join and is not forwarded from three
// narrower stores. Left: the slots: the base places the made name at -0x48 and the second string at
// -0x58 (0xe75a08, 0xe759a2), here -0x58 and -0x50: the protected objects are laid out in the order
// of their allocas (PrologEpilogInserter's AddrOf set), so the base has the name's alloca before the
// string's; no source form found that declares the name first.
int FUN_00e758f0(lua_State *state) /* derived name */
{
    int result = 0;
    int count = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (count > 0 && isString(state, 1)) {
        HashedString classString;
        FUN_00e81bd0(&classString, state, 1);
        Name className(classString);
        HashedString string;
        if (typeOf(state, 2) == 4) {
            FUN_00e81bd0(&string, state, 2);
        } else {
            string.string = "";
            string.hash = 0;
            string.length = 0;
            string.unknownE = 1;
        }
        Name name(FUN_013baad0(string.string, string.hash, string.length, string.unknownE));
        int placed = 1;
        if (typeOf(state, 3) == 1)
            placed = toBoolean(state, 3);
        if (Object016b9108 *object = D_5945a38->object(className, name)) {
            if (placed && object->isKindOf(D_5939080))
                FUN_00c55dd0(static_cast<Object016b85e0 *>(object), D_5938c40->world, 0);
            FUN_00c89360(state, object);
            object->flags16 |= 2;
            result = 1;
        }
    }
    return result;
}
