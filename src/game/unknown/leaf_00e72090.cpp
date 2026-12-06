/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_lua_bindings.h"

/* The script C function the VM knows as "VectorRotate" (the name
 * FUN_00e72800's registration gives it, lea at 0xe72949): with exactly two
 * table arguments, the first's X, Y, Z and W a vector and the second's X, Y
 * and Z the angles of a rotation (FUN_0020c3b0, as EulerToQuat's), the
 * vector rotated by it (FUN_01343bb0) is pushed; with anything else, or a
 * field missing, (0, 0, 0, 1), a temporary, is pushed. Returns 1. The keys
 * are read with lua_getfield (FUN_00c89ca0, inlined by the link), as
 * leaf_00e725c0.cpp's. derived names. */
void FUN_0020c3b0(Float4A *rotation, float x, float y, float z);         /* derived name */
void FUN_00c89ca0(lua_State *s, int index, const char *k);               /* derived name */
void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */

/* derived name: the number a table argument holds under a key, false (the
 * key's value left pushed) when it holds nil there */
static inline bool numberField(lua_State *state, int argument, const char *key, float *number)
{
    FUN_00c89ca0(state, argument, key);
    if (typeAt(state, -1) == 0)
        return false;
    *number = numberAtUnchecked(state, -1);
    pop(state, 1);
    return true;
}

// NONMATCHING: equal single-unit (round 1144B), 102/343 in the whole module at the gate (land1162): the layout
// finds its four assertion strings at other offsets (+0x94, +0x106, +0x17f, +0x1f2), so inlined callees
// come out differently with the module's other units present; not looked at further
int FUN_00e72090(lua_State *state) /* derived name */
{
    float x, y, z, w, ax, ay, az;
    if (argumentCount(state) == 2 && typeOf(state, 1) == 5 && typeOf(state, 2) == 5 &&
        numberField(state, 1, "X", &x) && numberField(state, 1, "Y", &y) &&
        numberField(state, 1, "Z", &z) && numberField(state, 1, "W", &w) &&
        numberField(state, 2, "X", &ax) && numberField(state, 2, "Y", &ay) &&
        numberField(state, 2, "Z", &az)) {
        const Float4A vector(x, y, z, w);
        Float4A rotation;
        FUN_0020c3b0(&rotation, ax, ay, az);
        Float4A rotated;
        FUN_01343bb0(&rotated, vector, rotation);
        FUN_00c8aa70(state, &rotated);
    } else {
        const Float4A &identity = Float4A(0, 0, 0, 1);
        FUN_00c8aa70(state, &identity);
    }
    return 1;
}
