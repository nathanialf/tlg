/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_queue0581bdd0.h"

/* derived name: the oldest request of the queue at 0x581bdd0 taken under
 * the lock and, outside it, its object handed to FUN_0082b220 when its word
 * is set, else to FUN_0082bb10 */
void FUN_0133fb30() /* derived name */
{
    D_581bdd0.lock.lock();
    bool empty = true;
    Request0581bdd0 request;
    if (D_581bdd0.readCount != D_581bdd0.writeCount) {
        request = D_581bdd0.requests[D_581bdd0.readCount & 127];
        ++D_581bdd0.readCount;
        empty = false;
    }
    D_581bdd0.lock.unlock();
    if (!empty) {
        if (request.kind)
            FUN_0082b220(request.object);
        else
            FUN_0082bb10(request.object);
    }
}
