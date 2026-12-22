/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <utility>

#include "tlg_game_array.h"
#include "tlg_game_tree01373fe0.h"

/* derived names: an element of the map of FUN_004f7900: a signed 16-bit key
 * (`movsx esi, word [rcx+0x20]` at 0x4fc9c6) and a growable array whose
 * elements are not traced (its block given back at 0x500650) */
typedef std::pair<const s16, Array05943280<int>> Entry005003c0; /* derived name */

/* FUN_005003c0: the insertion of that map's node (0x40 bytes), made by the
 * caller. Called at 0x4fca39, 0x4fcad3 and 0x4fcb0e. */
template void insertNodeAt<Entry005003c0>(TreeIterator01373fe0<Entry005003c0> &,
                                          Tree01373fe0<Entry005003c0> &, bool,
                                          TreeNode01373fe0<Entry005003c0> *,
                                          TreeNode01373fe0<Entry005003c0> *);
