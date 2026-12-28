/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_entry00c59f20.h"

/* a child let go: no function of its own in the base, its body stands in the array's end in both callers (0xc56860, 0xc56690) */
Entry00c59f20::~Entry00c59f20() {}

/* FUN_00c59f20: a node's children copied into a locked array of their own:
 * each object's count raised as its reference is copied */
template Array01343a80<Entry00c59f20>::Array01343a80(
    const Array05943280<Ref00503fb0<Object016b9108>> &);
