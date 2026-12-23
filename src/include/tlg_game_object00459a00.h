/* src/include/tlg_game_object00459a00.h: what the soldier's component does
 * with its mesh and its two records at +0x430 and +0x438 (FUN_0044f9e0's
 * helpers; game region; docs/TARGETS.md). Every name here is derived.
 * leaf_00acdb40.cpp (Source00acdb40, Target00acdb40) and leaf_004590c0.cpp
 * (Target004590c0, Object004590c0) still hold views of their own of the same
 * records. */
#ifndef TLG_GAME_OBJECT00459A00_H
#define TLG_GAME_OBJECT00459A00_H

#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_request00912740.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived name: whether the mesh finds a point (func_0045f8f0.cpp) */
bool FUN_00441580(SimpleSoldierAi2Ext *self, const Float4A &point);

/* derived name: whether the mesh's path reaches a point (func_0045f8f0.cpp) */
bool FUN_004417e0(SimpleSoldierAi2Ext *self, const Float4A &from, const Float4Data &to);

/* derived name: the angle in degrees between two directions laid flat (func_0045f8f0.cpp) */
float FUN_00441a50(const Float4A &a, const Float4A &b);

/* derived name: the angle in degrees between the soldier's direction and another laid flat
 * (func_0045f8f0.cpp) */
float FUN_00441cd0(SimpleSoldierAi2Ext *self, const Float4A &direction);

/* derived name: the end of the mesh's path toward a point (leaf_00459b30.cpp) */
bool FUN_00459b30(SimpleSoldierAi2Ext *self, Vec4 *end, const Float4A &to, const Float4A &from);

/* derived name: the target set from the object where it stands
 * (func_0045f8f0.cpp) */
void FUN_0044e520(SimpleSoldierAi2Ext *self);

#endif
