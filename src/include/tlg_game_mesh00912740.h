/* src/include/tlg_game_mesh00912740.h: the navigation mesh FUN_00912740
 * searches (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_MESH00912740_H
#define TLG_GAME_MESH00912740_H

#include "tlg_types.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_request00912740.h"
#include "tlg_math.h"

/* derived names: a counted object of the navigation mesh's type (D_581fe00,
 * leaf_003e7120.cpp: "condor_nm" is found by name with it, FUN_002d4a60, and
 * a script's argument is checked against it, FUN_003e6e20). The type is
 * registered as "Navmesh", 0x4e0 bytes, its parent "Entity" (FUN_00909420):
 * a node. FUN_00467000 sets its position (+0xf0, the flags' bit 0 with it),
 * FUN_003e4f00 reads its scale (+0x100) as the extent and the vector at
 * +0x120 as the centre; FUN_00912740 calls the object at +0x240 through its
 * vtable */
struct Mesh00912740 : public Object016b85e0 { /* derived name */
};

#endif
