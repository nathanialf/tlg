/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_tree01373fe0.h"

/* FUN_01373fe0: the insertion of a set of u16 (the element at +0x1a of its
 * 0x20-byte node, compared zero-extended by the caller: 0x8f1f50). Called at
 * 0x8f1f6e. */
template void insertAt<u16>(TreeIterator01373fe0<u16> &, Tree01373fe0<u16> &, bool,
                            TreeNode01373fe0<u16> *, const u16 &);
