/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: an object counted by the references an array holds (the
 * count at +0x8, tlg_game_node.h's Ref00503fb0); FUN_00c81810 makes the
 * array four empty references (tlg_game_array.h's resize: the references
 * dropped, the capacity made 4, then four null ones). Called from
 * FUN_00c7f410 and FUN_00c7fdf0 on the array at +0x380 of their object. The
 * referenced class is not traced. */
struct Counted00c81810 : Counted00c14bc0 { /* derived name */
};

void FUN_00c81810(Array05943280<Ref00503fb0<Counted00c81810>> *array) /* derived name */
{
    array->resize(4);
}
