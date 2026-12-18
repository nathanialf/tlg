/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_creation.h"

/* derived names: the queue at 0x581bdd0: 128 requests of 16 bytes, the
 * read count at 0x581c5d0 and the write count at 0x581c5d4 after them (the
 * queue empty when they are equal, each read on its own), its spin lock at
 * 0x581c5d8. FUN_0133fb30 takes the oldest
 * request under the lock and, outside it, hands its object to FUN_0082b220
 * when its word is set, else to FUN_0082bb10. The requests' objects and
 * what the two callees do are not traced. */
struct Request0581bdd0 { /* derived name */
    void *object;        /* +0x0 */
    int kind;            /* +0x8 */
};

extern Request0581bdd0 D_581bdd0[128]; /* derived name */
/* the counts are volatile: every function reads them afresh each time, under
 * the queue's spin lock D_581c5d8 (`lock cmpxchg` at 0x133fb57, 0x133fc4c,
 * 0x82ead0, 0x1f5070): the write count read twice in a row by the writer
 * (0x82eadf, 0x82eaf0), the read count stepped in memory and both read
 * again on each pass of the drain (0x1f5090 to 0x1f50a2) and read three
 * times here (0x133fc0f, 0x133fc21, `inc` at 0x133fc3f) */
extern volatile unsigned D_581c5d0; /* derived name: the read count */
extern volatile unsigned D_581c5d4; /* derived name: the write count */
extern Lock059458a4 D_581c5d8;      /* derived name */

void FUN_0082b220(void *object); /* derived name */
void FUN_0082bb10(void *object); /* derived name */

void FUN_0133fb30() /* derived name */
{
    D_581c5d8.lock();
    bool empty = true;
    Request0581bdd0 request;
    if (D_581c5d0 != D_581c5d4) {
        request = D_581bdd0[D_581c5d0 & 127];
        ++D_581c5d0;
        empty = false;
    }
    D_581c5d8.unlock();
    if (!empty) {
        if (request.kind)
            FUN_0082b220(request.object);
        else
            FUN_0082bb10(request.object);
    }
}
