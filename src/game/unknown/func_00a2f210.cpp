/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016bdb18.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00a2f210 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then, in this order, an empty counted
 * reference that other functions replace by compare-and-swap (0x1bd010,
 * 0x1fb830, 0x1341190); each reference registered with its destructor
 * (0x1346b00). */

/* derived name: the queue of messages FUN_00c63220 makes, kept by
 * FUN_001bd010 (0x1bdbda) and read by FUN_01341190 */
AtomicRef0045c470<Object016bdb18> D_5827650;
