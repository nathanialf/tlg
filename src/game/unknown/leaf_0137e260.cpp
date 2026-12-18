/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_multibase.h"

/* The destructor of ParticleRenderable, the class whose vtable is at
 * 0x16b0fb0 (tlg_game_multibase.h's Object016b0fb0, 0x2b0 bytes: the size
 * FUN_00958460 allocates): slot 0 (0x137e260) stores no vptr, its own body
 * empty and its fields its bases': the base at 0x16c7b78's destructor
 * (0x137e6e0) is called, then Held016b0fb0's counted reference at +0x2a8
 * released, the first base's fields needing nothing; slot 1 (0x137e300) the
 * deleting destructor. */
Object016b0fb0::~Object016b0fb0() {}
