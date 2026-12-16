/* src/include/tlg_game_mesh00912740.h: the navigation mesh FUN_00912740
 * searches (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_MESH00912740_H
#define TLG_GAME_MESH00912740_H

#include "tlg_types.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_request00912740.h"
#include "tlg_math.h"

/* derived names: a counted object of the navigation mesh's type (D_581fe00,
 * leaf_003e7120.cpp: "condor_nm" is found by name with it, FUN_002d4a60, and
 * a script's argument is checked against it, FUN_003e6e20), as FUN_003e4f00
 * reads it: its extent at +0x100 (w an int-sized lane copied whole) and its
 * centre at +0x120; FUN_00912740 calls the object at +0x240 through its
 * vtable */
struct Mesh00912740 : public Object016b9108 { /* derived name */
    u8 unknown24[0xcc];
    Float4A unknownf0; /* +0xf0: the point FUN_00467000 sets, the flags' bit 0 with it */
    Float4A extent;    /* +0x100 */
    u8 unknown110[0x10];
    Float4A center; /* +0x120 */
};

#endif
