/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_nametable.h"
#include "tlg_game_record00c71690.h"

/* FUN_00c7abc0: the places of a name put in the writer's table (FUN_00c74fd0
 * and FUN_00c781c0 call it) */
template void NameTable<Entry00c7abc0, 128>::set<Place00c781c0 *>(const Name &name, unsigned hash,
                                                                  Place00c781c0 *value);
