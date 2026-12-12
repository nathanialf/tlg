/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived name: the names of the types, from none (-1) (leaf_00dd38c0.cpp) */
extern const char *const D_16bbfa0[14];

/* lua_pushfstring (vm-core.cpp) */
const char *FUN_00d97520(lua_State *s, const char *format, ...);

/* hksi_lua_typename (the name from its assertion messages), inlined
 * (vm-core.cpp's; static as there: leaf_00db75c0.cpp holds an external
 * inline of this name with another body) */
static inline const char *hksi_lua_typename(lua_State *s, int tp)
{
    if (!(s != 0)) {
        hksAssertFailed(0xa01a276, "s != NULL", "hksi_lua_typename",
                        "Parameter 's' must be a valid state pointer", HKS_VM_CORE_FILE, 1238);
    }
    if (!(tp >= -1 && tp < -1 + 14)) {
        hksAssertFailed(0xee4233, "tp >= LUA_TNONE && tp < (LUA_TNONE + NUM_TYPE_OBJECTS)",
                        "hksi_lua_typename", "Parameter 'tp' is not in the valid range",
                        HKS_VM_CORE_FILE, 1239);
    }
    return D_16bbfa0[tp + 1];
}

/* derived name: Lua's lua_topointer at an index, null when the index
 * reaches nothing (leaf_00d9bbd0.cpp) */
static inline void *toPointerAt(lua_State *s, int index)
{
    HksObject *value;
    if (indexToHksObjectSafe(s, index, &value))
        return 0;
    switch (value->type & 0xf) {
    case 5:
    case 8:
    case 9:
    case 10:
    case 12:
        return value->value.pointer;
    case 2:
        return value->value.pointer;
    case 7:
        return static_cast<HksUserdata *>(value->value.pointer) + 1;
    default:
        return 0;
    }
}

/* derived name: Lua's lua_toboolean at an index, 0 when the index reaches
 * nothing (booleanAtUnchecked's, the index resolved with the assertion) */
static inline int booleanAt(lua_State *s, int index)
{
    HksObject *object;
    if (indexToHksObjectSafe(s, index, &object))
        return 0;
    const int type = object->type & 0xf;
    return type != 0 && (type != 1 || object->value.boolean != 0);
}

/* hksL_tostring (the name from its assertion message; vm-aux.cpp, line
 * 1410): the text of the value at an index pushed, without a metamethod:
 * "none" outside the frame, "nil", "true" or "false", a number as its
 * string, a string itself, the type's name and the object's address for
 * the rest (Lua's luaB_tostring past its metamethod). */
// NONMATCHING: module only, and only once D_16bbfa0 is a constant object there: 1665 bytes for 1645 in
// the mini leaf_00dd54f0.cpp + hks_assert.cpp (round 1772S, 2 compiles): the base loads the type's name
// in the block of the call (0xdd5838 to 0xdd5846, after the object's address is found; only the index
// is kept from the range test, `mov edi, eax` at 0xdd5651): the load of a constant object, sunk by the
// code generator. The module's stand-in for D_16bbfa0 is a plain `global` (not `constant`), so the load
// stays above the lookup and the name is held in a register across it. With a constant definition of
// the 14 names in the mini (a probe file, not kept) the function is EQUAL: 401 instructions, 1645 bytes
// (log/mini_dd54f0_c2.txt). What it waits for: the table defined const in the tree (its content
// generated, D18) or claimed as a constant data object.
void FUN_00dd54f0(lua_State *s, int index)
{
    if (!(s != 0)) {
        hksAssertFailed(0x211238a, "s != NULL", "hksL_tostring",
                        "Parameter 's' must be a valid state pointer", HKS_VM_AUX_FILE, 1410);
    }
    const int type = hksi_lua_type(s, index);
    switch (type) {
    case -1:
        pushLiteral(s, "none", 4, 0x8d0e7465);
        break;
    case 0:
        pushLiteral(s, "nil", 3, 0x6b8ba168);
        break;
    case 1:
        pushString(s, booleanAt(s, index) ? "true" : "false");
        break;
    case 3:
        hksi_lua_pushvalue(s, index);
        stringAtUnchecked(s, -1);
        break;
    case 4:
        hksi_lua_pushvalue(s, index);
        break;
    case 11:
        FUN_00d97520(s, "0x%8.8x%8.8x", 0, 0);
        break;
    default:
        FUN_00d97520(s, "%s: %p", hksi_lua_typename(s, type), toPointerAt(s, index));
        break;
    }
}
