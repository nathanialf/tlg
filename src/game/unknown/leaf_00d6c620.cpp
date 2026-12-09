/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c8208.h"

/* derived names: the object the pointer at 0x5938c40 holds, as far as the
 * frame's time at +0x194 */
struct Object05938c40 { /* derived name */
    u8 unknown0[0x194];
    float frameTime; /* +0x194 */
};

extern Object05938c40 *D_5938c40;

/* derived name: the time left before a cycle of jobs is reported again */
static float D_5989d40;

/* derived name: a task put in order after the tasks it waits for (depth
 * first): each task visited once and appended to its list, its count
 * raised; 0 when a task is met again while it is being visited (a cycle)
 * and the report's time has run out (it starts again at 3 seconds). The
 * mode: 0 not visited, 1 being visited, 2 ordered */
// NONMATCHING: one instruction's place (66/69, 294 bytes both): in the free list's join block the
// base sets the result (`mov eax, 1`) before the tail and next stores, this build after them. Round 1640D,
// one compile: the result 0 at the top and set to 1 on each succeeding path (cookbook 36786's form) gives the
// same code, 66/69: the phi mem2reg builds is the same either way.
int Object016c8208::order(Object016c81c0 *task)
{
    int result = 1;
    const int mode = task->mode;
    if (mode == 0) {
        task->mode = 1;
        const unsigned count = task->array40.size();
        if (count == 0) {
            finished.append(task);
        } else {
            for (unsigned i = 0; i < count; ++i) {
                if (!order(static_cast<Object016c81c0 *>(task->array40.at(i).get()))) {
                    result = 0;
                    break;
                }
            }
            pending.append(task);
        }
        task->mode = 2;
        __sync_fetch_and_add(&task->waiter.count, 1);
    } else if (mode == 1) {
        D_5989d40 -= D_5938c40->frameTime;
        if (D_5989d40 < 0.0f) {
            D_5989d40 = 3.0f;
            result = 0;
        }
    }
    return result;
}
