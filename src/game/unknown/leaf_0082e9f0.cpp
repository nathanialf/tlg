/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node0082f070.h"
#include "tlg_game_queue0581bdd0.h"

/* derived names: a node's request: when it is queued, put in the queue at
 * 0x581bdd0 under its lock with its word (nothing when 128 wait, the counts'
 * difference compared signed, `jg` at 0x82eaee), for FUN_0133fb30 to hand
 * on; otherwise handed on at once, to FUN_0082b220 when the word is set and
 * to FUN_0082bb10 when it is not (tail calls) */
// NONMATCHING: 112/117, 418 bytes as the base (round 2022S, one compile): only the queue's address
// (`lea rcx, [D_581bdd0]`) is scheduled before the write count's increment in the base (0x82eaf6),
// after its store here, with ecx / edx exchanged for the count (pre-RA scheduler order)
void FUN_0082e9f0(Node0082f070 *node, int kind, int queued)
{
    if (queued) {
        D_581c5d8.lock();
        if (int(D_581c5d4 - D_581c5d0) < 128) {
            Request0581bdd0 &request = D_581bdd0[D_581c5d4++ & 127];
            request.object = node;
            request.kind = kind;
        }
        D_581c5d8.unlock();
    } else if (kind) {
        FUN_0082b220(node);
    } else {
        FUN_0082bb10(node);
    }
}
