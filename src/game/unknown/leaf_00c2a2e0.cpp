/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00c29c00.h"

/* DecalGroup's decals replaced (tlg_game_object00c29c00.h; its one caller is
 * the script function "AddDecal", FUN_00c87990) */
// NONMATCHING: 106/108, 419 bytes for 419 (round 2164C, 2 compiles): one instruction's place: the two
// bounds' 32-byte constant is loaded before the lock address's reload in the base (0xc2a410, 0xc2a418),
// right after it here. The second count is read before the bounds' store (0xc2a420), as written.
void Object00c29c00::FUN_00c2a2e0(const Array01343a80<Ref00503fb0<Object016b9108>> &decals)
{
    Decal.lock.lock();
    const unsigned count = decals.size();
    FUN_00c2a490(&Decal);
    for (unsigned i = 0; i < count; ++i)
        Decal.add(decals.at(i));
    Decal.lock.unlock();
    const unsigned held = Decal.size();
    boundsMin = Float4A(1.0e9f, 1.0e9f, 1.0e9f, 1.0f);
    boundsMax = Float4A(-1.0e9f, -1.0e9f, -1.0e9f, 1.0f);
    for (unsigned i = 0; i < held; ++i)
        FUN_00c29e60(Decal.at(i).get());
}
