/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_cameraparams00642070.h"

/* FUN_00642070: the reference of a camera parameter set by its name: the
 * entry's when the hash and the name are there, else an entry taken from the
 * free list (or a new block of them) with the hash, the name and a copy of
 * the reference, put at the head of its bucket and counted */
template void
CameraParams00642070::setCopy<Ref00503fb0<Object016b9108>>(const Name &name, unsigned hash,
                                                           Ref00503fb0<Object016b9108> value);
