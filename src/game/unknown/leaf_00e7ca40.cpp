/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* hksi_hks_pushnamedcclosure (the name from its assertion message,
 * vm-core.cpp line 1118), inlined, and a C function registered as a global
 * under its name (Lua's lua_register), as leaf_00c89b70.cpp has them: the
 * closure pushed, then stored in the globals' table under the name's string,
 * both popped */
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

static inline void lua_register(lua_State *s, const char *name, int (*function)(lua_State *state))
{
    hksi_hks_pushnamedcclosure(s, function, name);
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

/* derived names: the physics script functions, their bodies not written */
int FUN_00e79940(lua_State *state); /* "PhysicsOp" */
int FUN_00e7c590(lua_State *state); /* "CreatePhysicsShapeFromEntity" */
int FUN_00e7c8e0(lua_State *state); /* "SetPhysicsShapeConvexVertexList" */

/* FUN_00e7ca40 (called by FUN_00c83870): the physics script functions
 * registered as globals (the state's null test made once, before the
 * first). derived name */
void FUN_00e7ca40(lua_State *s)
{
    lua_register(s, "PhysicsOp", FUN_00e79940);
    lua_register(s, "CreatePhysicsShapeFromEntity", FUN_00e7c590);
    lua_register(s, "SetPhysicsShapeConvexVertexList", FUN_00e7c8e0);
}
