/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b87c8.h"

/* derived name: makes a light's array of textures four empty references
 * (tlg_game_array.h's resize: the references dropped, the capacity made 4,
 * then four null ones). Called from FUN_00c7f410 and FUN_00c7fdf0 on the
 * array at +0x380 of their object. */
void FUN_00c81810(Array05943280<Ref00503fb0<Counted00c81810>> *array)
{
    array->resize(4);
}
