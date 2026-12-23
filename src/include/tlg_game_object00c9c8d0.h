/* src/include/tlg_game_object00c9c8d0.h: FUN_00c9c8d0, which sets a vector
 * of a material's customParamArray (game region; docs/TARGETS.md). Its
 * callers FUN_00301810, FUN_00364a10, FUN_0036ba10, FUN_008380b0 and
 * FUN_00b1fa70 read the array's count at +0x180 and its vectors before the
 * call; the condor's holds its object as a registered "MaterialDefinition"
 * (Object016a8b90, +0x68). */
#ifndef TLG_GAME_OBJECT00C9C8D0_H
#define TLG_GAME_OBJECT00C9C8D0_H

#include "tlg_game_object016b8b70.h"
#include "tlg_math.h"

/* sets the vector at an index, the array made long enough first
 * (leaf_00c9c8d0.cpp) */
void FUN_00c9c8d0(Object016b8b70 *self, int index, const Float4A &value); /* derived name */

#endif
