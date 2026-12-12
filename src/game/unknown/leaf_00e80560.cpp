/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"

/* hksi_hks_pushnamedcclosure (the name from its assertion message,
 * vm-core.cpp line 1118), inlined, as leaf_00c89b70.cpp, leaf_00e72800.cpp
 * and leaf_00e796f0.cpp have it */
void FUN_00dd6ba0(lua_State *s, int (*function)(lua_State *state), int upvalueCount,
                  const char *name, int unknown4, int unknown5);

static inline void hksi_hks_pushnamedcclosure(lua_State *s, int (*function)(lua_State *state),
                                              const char *name)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x1aa1ab76, "s != NULL", "hksi_hks_pushnamedcclosure",
               "Parameter 's' must be a valid state pointer", HKS_VM_CORE_FILE, 1118);
        __builtin_trap();
    }
    FUN_00dd6ba0(s, function, 0, name, 0, 0);
}

/* Lua's lua_setglobal: the stack's top value stored in the globals' table
 * under a name and popped (the second half of leaf_00e72800.cpp's
 * lua_register: room for two values, the name pushed and swapped under the
 * value) */
static inline void lua_setglobal(lua_State *s, const char *name)
{
    if (s->top + 2 > s->last)
        FUN_00dbb2e0(&s->callInfos, s, 2);
    pushString(s, name);
    HksObject *top = s->top;
    const HksObject key = top[-1];
    top[-1] = top[-2];
    top[-2] = key;
    s->top = top;
    FUN_00db84e0(s, &s->globalTable, top - 2, top - 1);
    s->top -= 2;
}

/* the vector and rotation script functions, under the names the VM is given
 * for them */
/* defined in their units under the names the VM is given for them; they have
 * no row yet, so they are declared here by address (as leaf_00e796f0.cpp
 * declares the functions it registers that have no row) */
int FUN_00e7df10(lua_State *state); /* derived name: "LuaBindings::VectorIndexM" to the VM */
int FUN_00e7e230(lua_State *state); /* derived name: "LuaBindings::VectorNewIndexM" to the VM */
int FUN_00e7ed70(lua_State *state); /* derived name: "LuaBindings::VectorNormalize3" to the VM */
int FUN_00e7eee0(lua_State *state); /* derived name: "LuaBindings::VectorLerp3" to the VM */

namespace LuaBindings
{
int VectorAdd2(lua_State *state);
int VectorSub2(lua_State *state);
int VectorMul2(lua_State *state);
int VectorDiv2(lua_State *state);
int VectorDot2(lua_State *state);
int VectorCross2(lua_State *state);
int VectorLength2(lua_State *state);
int VectorLengthXZ(lua_State *state);
int VectorNormalize2(lua_State *state);
int VectorLerp2(lua_State *state);
int VectorToString2(lua_State *state);
int VectorAdd3(lua_State *state);
int VectorAdd4(lua_State *state);
int VectorSub3(lua_State *state);
int VectorSub4(lua_State *state);
int VectorMul3(lua_State *state);
int VectorMul4(lua_State *state);
int VectorDiv3(lua_State *state);
int VectorDiv4(lua_State *state);
int VectorDot3(lua_State *state);
int VectorDot4(lua_State *state);
int VectorCross4(lua_State *state);
int VectorDistance3(lua_State *state);
int VectorLength3(lua_State *state);
int VectorLerp4(lua_State *state);
int VectorMin3(lua_State *state);
int VectorMax3(lua_State *state);
int VectorRotate(lua_State *state);
int VectorRotateY(lua_State *state);
int VectorEulerToQuat(lua_State *state);
int VectorLookatQuat(lua_State *state);
int Vec4(lua_State *state);
int Vector4IndexM(lua_State *state);
int Vector4NewIndexM(lua_State *state);
int VectorToString(lua_State *state);
int VectorViz(lua_State *state);
int VectorV3(lua_State *state);
int QuatToEuler(lua_State *state);
int Quat(lua_State *state);
int QuatMul(lua_State *state);
int QuatIndexM(lua_State *state);
int QuatNewIndexM(lua_State *state);
int QuatToString(lua_State *state);
} // namespace LuaBindings

extern const char
    D_151e501; /* derived name: the address a metatable is kept under in the registry */

/* FUN_00e80560: the script's vectors and rotations registered: the
 * metatable of the two-lane vectors kept in the registry under the address
 * 0x151e4ff (13 raw fields), the vectors' under 0x151e500 (34) and the
 * rotations' under 0x151e501 (6); the globals "Vector" and "Quaternion" are
 * new tables given the vectors' and the rotations' metatable. Every key,
 * function and name read from the base at its site. derived name */
void FUN_00e80560(lua_State *s) /* derived name */
{
    pushLightUserdata(s, const_cast<char *>(&D_151e4ff));
    FUN_00d91880(s, 0, 0);
    pushString(s, "Add");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorAdd2, "LuaBindings::VectorAdd2");
    hksi_lua_rawset(s, -3);
    pushString(s, "Sub");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorSub2, "LuaBindings::VectorSub2");
    hksi_lua_rawset(s, -3);
    pushString(s, "Mul");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorMul2, "LuaBindings::VectorMul2");
    hksi_lua_rawset(s, -3);
    pushString(s, "Div");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorDiv2, "LuaBindings::VectorDiv2");
    hksi_lua_rawset(s, -3);
    pushString(s, "Dot");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorDot2, "LuaBindings::VectorDot2");
    hksi_lua_rawset(s, -3);
    pushString(s, "Cross");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorCross2, "LuaBindings::VectorCross2");
    hksi_lua_rawset(s, -3);
    pushString(s, "Length");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorLength2, "LuaBindings::VectorLength2");
    hksi_lua_rawset(s, -3);
    pushString(s, "LengthXZ");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorLengthXZ, "LuaBindings::VectorLengthXZ");
    hksi_lua_rawset(s, -3);
    pushString(s, "Normalize");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorNormalize2, "LuaBindings::VectorNormalize2");
    hksi_lua_rawset(s, -3);
    pushString(s, "Lerp");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorLerp2, "LuaBindings::VectorLerp2");
    hksi_lua_rawset(s, -3);
    pushString(s, "__index");
    hksi_hks_pushnamedcclosure(s, FUN_00e7df10, "LuaBindings::VectorIndexM");
    hksi_lua_rawset(s, -3);
    pushString(s, "__newindex");
    hksi_hks_pushnamedcclosure(s, FUN_00e7e230, "LuaBindings::VectorNewIndexM");
    hksi_lua_rawset(s, -3);
    pushString(s, "__tostring");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorToString2, "LuaBindings::VectorToString2");
    hksi_lua_rawset(s, -3);
    hksi_lua_settable(s, LUA_REGISTRYINDEX);
    pushLightUserdata(s, const_cast<char *>(&D_151e500));
    FUN_00d91880(s, 0, 0);
    pushString(s, "Add3");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorAdd3, "LuaBindings::VectorAdd3");
    hksi_lua_rawset(s, -3);
    pushString(s, "Add4");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorAdd4, "LuaBindings::VectorAdd4");
    hksi_lua_rawset(s, -3);
    pushString(s, "Sub3");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorSub3, "LuaBindings::VectorSub3");
    hksi_lua_rawset(s, -3);
    pushString(s, "Sub4");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorSub4, "LuaBindings::VectorSub4");
    hksi_lua_rawset(s, -3);
    pushString(s, "Mul3");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorMul3, "LuaBindings::VectorMul3");
    hksi_lua_rawset(s, -3);
    pushString(s, "Mul4");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorMul4, "LuaBindings::VectorMul4");
    hksi_lua_rawset(s, -3);
    pushString(s, "Div3");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorDiv3, "LuaBindings::VectorDiv3");
    hksi_lua_rawset(s, -3);
    pushString(s, "Div4");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorDiv4, "LuaBindings::VectorDiv4");
    hksi_lua_rawset(s, -3);
    pushString(s, "Dot3");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorDot3, "LuaBindings::VectorDot3");
    hksi_lua_rawset(s, -3);
    pushString(s, "Dot4");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorDot4, "LuaBindings::VectorDot4");
    hksi_lua_rawset(s, -3);
    pushString(s, "Cross");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorCross4, "LuaBindings::VectorCross4");
    hksi_lua_rawset(s, -3);
    pushString(s, "Distance3");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorDistance3, "LuaBindings::VectorDistance3");
    hksi_lua_rawset(s, -3);
    pushString(s, "Length3");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorLength3, "LuaBindings::VectorLength3");
    hksi_lua_rawset(s, -3);
    pushString(s, "LengthXZ");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorLengthXZ, "LuaBindings::VectorLengthXZ");
    hksi_lua_rawset(s, -3);
    pushString(s, "Normalize3");
    hksi_hks_pushnamedcclosure(s, FUN_00e7ed70, "LuaBindings::VectorNormalize3");
    hksi_lua_rawset(s, -3);
    pushString(s, "Lerp3");
    hksi_hks_pushnamedcclosure(s, FUN_00e7eee0, "LuaBindings::VectorLerp3");
    hksi_lua_rawset(s, -3);
    pushString(s, "Lerp4");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorLerp4, "LuaBindings::VectorLerp4");
    hksi_lua_rawset(s, -3);
    pushString(s, "Min3");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorMin3, "LuaBindings::VectorMin3");
    hksi_lua_rawset(s, -3);
    pushString(s, "Max3");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorMax3, "LuaBindings::VectorMax3");
    hksi_lua_rawset(s, -3);
    pushString(s, "Rotate");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorRotate, "LuaBindings::VectorRotate");
    hksi_lua_rawset(s, -3);
    pushString(s, "RotateY");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorRotateY, "LuaBindings::VectorRotateY");
    hksi_lua_rawset(s, -3);
    pushString(s, "EulerToQuat");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorEulerToQuat, "LuaBindings::VectorEulerToQuat");
    hksi_lua_rawset(s, -3);
    pushString(s, "LookatQuat");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorLookatQuat, "LuaBindings::VectorLookatQuat");
    hksi_lua_rawset(s, -3);
    pushString(s, "__call");
    hksi_hks_pushnamedcclosure(s, LuaBindings::Vec4, "LuaBindings::Vec4");
    hksi_lua_rawset(s, -3);
    pushString(s, "__add");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorAdd3, "LuaBindings::VectorAdd3");
    hksi_lua_rawset(s, -3);
    pushString(s, "__sub");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorSub3, "LuaBindings::VectorSub3");
    hksi_lua_rawset(s, -3);
    pushString(s, "__mul");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorMul3, "LuaBindings::VectorMul3");
    hksi_lua_rawset(s, -3);
    pushString(s, "__div");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorDiv3, "LuaBindings::VectorDiv3");
    hksi_lua_rawset(s, -3);
    pushString(s, "__index");
    hksi_hks_pushnamedcclosure(s, LuaBindings::Vector4IndexM, "LuaBindings::Vector4IndexM");
    hksi_lua_rawset(s, -3);
    pushString(s, "__newindex");
    hksi_hks_pushnamedcclosure(s, LuaBindings::Vector4NewIndexM, "LuaBindings::Vector4NewIndexM");
    hksi_lua_rawset(s, -3);
    pushString(s, "__tostring");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorToString, "LuaBindings::VectorToString");
    hksi_lua_rawset(s, -3);
    pushString(s, "__viz");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorViz, "LuaBindings::VectorViz");
    hksi_lua_rawset(s, -3);
    pushString(s, "V");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorToString, "LuaBindings::VectorToString");
    hksi_lua_rawset(s, -3);
    pushString(s, "V3");
    hksi_hks_pushnamedcclosure(s, LuaBindings::VectorV3, "LuaBindings::VectorV3");
    hksi_lua_rawset(s, -3);
    hksi_lua_settable(s, LUA_REGISTRYINDEX);
    FUN_00d91880(s, 0, 0);
    pushLightUserdata(s, const_cast<char *>(&D_151e500));
    getRegistryValue(s);
    hksi_lua_setmetatable(s, -2);
    lua_setglobal(s, "Vector");
    pushLightUserdata(s, const_cast<char *>(&D_151e501));
    FUN_00d91880(s, 0, 0);
    pushString(s, "ToEuler");
    hksi_hks_pushnamedcclosure(s, LuaBindings::QuatToEuler, "LuaBindings::QuatToEuler");
    hksi_lua_rawset(s, -3);
    pushString(s, "__call");
    hksi_hks_pushnamedcclosure(s, LuaBindings::Quat, "LuaBindings::Quat");
    hksi_lua_rawset(s, -3);
    pushString(s, "__mul");
    hksi_hks_pushnamedcclosure(s, LuaBindings::QuatMul, "LuaBindings::QuatMul");
    hksi_lua_rawset(s, -3);
    pushString(s, "__index");
    hksi_hks_pushnamedcclosure(s, LuaBindings::QuatIndexM, "LuaBindings::QuatIndexM");
    hksi_lua_rawset(s, -3);
    pushString(s, "__newindex");
    hksi_hks_pushnamedcclosure(s, LuaBindings::QuatNewIndexM, "LuaBindings::QuatNewIndexM");
    hksi_lua_rawset(s, -3);
    pushString(s, "__tostring");
    hksi_hks_pushnamedcclosure(s, LuaBindings::QuatToString, "LuaBindings::QuatToString");
    hksi_lua_rawset(s, -3);
    hksi_lua_settable(s, LUA_REGISTRYINDEX);
    FUN_00d91880(s, 0, 0);
    pushLightUserdata(s, const_cast<char *>(&D_151e501));
    getRegistryValue(s);
    hksi_lua_setmetatable(s, -2);
    lua_setglobal(s, "Quaternion");
}
