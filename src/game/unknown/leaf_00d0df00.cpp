/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d2178.h"

/* The class has no virtual of its own, so its vtable and its implicit
 * destructor come out here with the constructor: FUN_013b4d70 the body, the
 * members released last first; FUN_013b4d40 (slot 0) a jump to it and
 * FUN_013b4d50 (slot 1) the deleting one. */

/* FUN_00d0df00: the constructor: the scene node's (0xc55320), the members
 * in order (each array reads the thread's heap for its owner's index, the
 * reference at +0x4b0 cleared with the first table's bytes in one call),
 * then the eight floats at +0x470 and bit 4 of the node's flags; equal in a mini with
 * leaf_0139e0d0.cpp and float4_points.cpp (the thread's heap index and the
 * unit vectors in line), the tables' bucket count and entry size two dword
 * stores each (NameTable's pool member, tlg_game_nametable.h) */
Object016d2178::Object016d2178(const Name &name)
    : Object016b85e0(name), active(0), unknown2d8(0), unknown2e0(0), unknown378(0)
{
    unknown470[0] = 0.0f;
    unknown470[1] = 0.0f;
    unknown470[2] = 0.0f;
    unknown47c = FLOAT4_X;
    unknown48c = 1.0f;
    flags |= 0x10;
}
