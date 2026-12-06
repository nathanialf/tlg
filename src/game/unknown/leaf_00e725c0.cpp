/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_lua_bindings.h"

/* The script C function the VM knows as "EulerToQuat" (the name
 * FUN_00e72800's registration gives it, lea at 0xe728ba): with exactly one
 * table argument whose fields X, Y and Z are all set, the rotation of those
 * three angles (FUN_0020c3b0, as leaf_00e7ff00.cpp's) is pushed as a vector;
 * with anything else the identity (0, 0, 0, 1), a temporary, is pushed, as
 * QuatToEuler's (leaf_00e72510.cpp). Returns 1. The keys are read with
 * lua_getfield (FUN_00c89ca0, inlined by the link). The rotation is copied
 * lane by lane through the four-float constructor: its four reads come
 * before the stores, which GVN widens into the base's two quadword loads
 * first (`mov rax, [rbp-0x40]; mov rcx, [rbp-0x38]`, 0xe7279a); the copy
 * constructor interleaves them. FUN_0020c3b0 is declared as its rowed
 * callers declare it (leaf_0020c3b0.cpp's OPEN note). derived names. */
void FUN_0020c3b0(Float4A *rotation, float x, float y, float z); /* derived name */
void FUN_00c89ca0(lua_State *s, int index, const char *k);       /* derived name */

/* derived name: the number the table argument holds under a key, false
 * (the key's value left pushed) when it holds nil there */
static inline bool numberField(lua_State *state, const char *key, float *number)
{
    FUN_00c89ca0(state, 1, key);
    if (typeAt(state, -1) == 0)
        return false;
    *number = numberAtUnchecked(state, -1);
    pop(state, 1);
    return true;
}

int FUN_00e725c0(lua_State *state) /* derived name */
{
    float x, y, z;
    if (argumentCount(state) == 1 && typeOf(state, 1) == 5 && numberField(state, "X", &x) &&
        numberField(state, "Y", &y) && numberField(state, "Z", &z)) {
        Float4A rotation;
        FUN_0020c3b0(&rotation, x, y, z);
        Float4A pushed(rotation.x, rotation.y, rotation.z, rotation.w);
        FUN_00c8aa70(state, &pushed);
    } else {
        const Float4A &identity = Float4A(0, 0, 0, 1);
        FUN_00c8aa70(state, &identity);
    }
    return 1;
}
