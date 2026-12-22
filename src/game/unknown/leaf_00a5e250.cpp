/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013b3a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b2298.h"
#include "tlg_game_object016b6b30.h"
#include "tlg_game_object016c81c0.h"

/* derived names: the class whose vtable is at 0x16b2298
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00a5d530
 * and its complete destructor FUN_00a5e250), over Object016c81c0, with the
 * spells' object at +0x98 (the class at 0x16b6b30, whose destructor is
 * 0xb60680). The destructor stops the member (FUN_00b611a0), takes the five
 * Spell_ script C functions' names back from the script registry at +0x40
 * of the object the pointer at 0x5938c40 holds (FUN_00c89a10,
 * as leaf_00a64370.cpp, the registry read once and not tested), clears the
 * pointer at 0x5827ee0 and empties the reference at 0x5827ee8
 * (leaf_00a5ebe0.cpp sets it); then the member and the base are torn down.
 * FUN_00a5e380, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. */
/* the script C functions registered (leaf_00a5ebc0.cpp, leaf_00a5ebe0.cpp,
 * leaf_00a5ed70.cpp, leaf_00a5edb0.cpp) */
int FUN_00a5e3a0(lua_State *state); /* derived name */
int FUN_00a5ebc0(lua_State *state); /* derived name */
int FUN_00a5ebe0(lua_State *state); /* derived name */
int FUN_00a5ed70(lua_State *state); /* derived name */
int FUN_00a5edb0(lua_State *state); /* derived name */

extern Object016b6b30 *D_5827ee0;                   /* derived name */
extern AtomicRef0045c470<Object016b9108> D_5827ee8; /* derived name */

/* 0xa5d530: the base and the spells made, the five script functions
 * registered, the pointer to the spells set and the table's reference
 * emptied */
Object016b2298::Object016b2298(const Name &name) : Object016c81c0(name, 0xffffffff, 0, 0)
{
    Object016b89c8 *functions = D_5938c40->functions;
    FUN_00c87e30(functions, "Spell_Start", FUN_00a5e3a0, "Spell_Start()");
    FUN_00c87e30(functions, "Spell_End", FUN_00a5ebc0, "Spell_End()");
    FUN_00c87e30(functions, "Spell_SetupParameterTable", FUN_00a5ebe0,
                 "Spell_SetupParameterTable(name)");
    FUN_00c87e30(functions, "Spell_GetParam", FUN_00a5ed70, "Bool,Number Spell_GetParam()");
    FUN_00c87e30(functions, "Spell_IsFinish", FUN_00a5edb0, "Bool Spell_IsFinish()");
    D_5827ee0 = &spells;
    D_5827ee8.clear();
}

Object016b2298::~Object016b2298()
{
    spells.FUN_00b611a0();
    Object016b89c8 *registry = D_5938c40->functions;
    FUN_00c89a10(registry, "Spell_Start");
    FUN_00c89a10(registry, "Spell_End");
    FUN_00c89a10(registry, "Spell_SetupParameterTable");
    FUN_00c89a10(registry, "Spell_GetParam");
    FUN_00c89a10(registry, "Spell_IsFinish");
    D_5827ee0 = 0;
    D_5827ee8.clear();
}
