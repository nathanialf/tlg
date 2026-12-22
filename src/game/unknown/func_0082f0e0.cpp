/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node0082f070.h"
#include "tlg_game_queue0581bdd0.h"
#include "tlg_game_vector.h"

/* derived names: FUN_0082f0e0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then, in this order, the array of
 * references to the nodes that wait, with its lock (registered with
 * 0x136fe60, which jumps to the shared array's destructor), the array of
 * node pointers FUN_0082bb10 takes a node out of (0x82bb7c), with its lock
 * (registered with 0x1370420), the queue of requests
 * (tlg_game_queue0581bdd0.h) and the name the string at 0x15979ed gives
 * ("BelongTo"), registered with Name's destructor (0x1331800). */
RefArray0134f620<Node0082f070> D_581bda0;
Array01343a80<Node0082f070 *> D_581bdb8;
Queue0581bdd0 D_581bdd0;

extern const char D_15979ed[9];

Name D_581c5e0(D_15979ed, false); /* derived name: read at 0x82b412 */
