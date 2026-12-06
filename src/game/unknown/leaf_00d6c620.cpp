/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the object the pointer at 0x5938c40 holds, as far as the
 * frame's time at +0x194 */
struct Object05938c40 { /* derived name */
    u8 unknown0[0x194];
    float frameTime; /* +0x194 */
};

extern Object05938c40 *D_5938c40;

/* derived names: a job of FUN_00d6c0a0's scheduler: the jobs it waits for
 * at +0x40 (copied there by FUN_00d6c0a0 from +0x28), a count at +0x78
 * raised once it is ordered, its state at +0x80 (0 not visited, 1 being
 * visited, 2 ordered) and the next job of its list at +0x90 */
class Job00d6c620 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x40 - 0x24];
    Array05943280<Ref00503fb0<Object016b9108>> waits; /* +0x40 */
    u8 unknown58[0x20];
    int ordered; /* +0x78 */
    u8 unknown7c[4];
    int state; /* +0x80 */
    u8 unknown84[0xc];
    Job00d6c620 *next; /* +0x90 */
};

/* derived names: a list of jobs by their next pointers */
struct JobList00d6c620 { /* derived name */
    Job00d6c620 *head;
    Job00d6c620 *tail;

    void append(Job00d6c620 *job)
    {
        if (tail)
            tail->next = job;
        else
            head = job;
        tail = job;
        job->next = 0;
    }
};

/* derived names: the scheduler: the jobs that wait for others at +0x58,
 * the jobs that wait for none at +0x68 */
struct Scheduler00d6c620 { /* derived name */
    u8 unknown0[0x58];
    JobList00d6c620 waiting; /* +0x58 */
    JobList00d6c620 free;    /* +0x68 */
};

/* derived name: the time left before a cycle of jobs is reported again */
static float D_5989d40;

/* derived name: a job put in order after the jobs it waits for (depth
 * first): each job visited once and appended to its list, its count
 * raised; 0 when a job is met again while it is being visited (a cycle)
 * and the report's time has run out (it starts again at 3 seconds) */
// NONMATCHING: one instruction's place (66/69, 294 bytes both): in the free list's join block the
// base sets the result (`mov eax, 1`) before the tail and next stores, this build after them.
int FUN_00d6c620(Scheduler00d6c620 *scheduler, Job00d6c620 *job) /* derived name */
{
    int result = 1;
    if (job->state == 0) {
        job->state = 1;
        const unsigned count = job->waits.size();
        if (count == 0) {
            scheduler->free.append(job);
        } else {
            for (unsigned i = 0; i < count; ++i) {
                if (!FUN_00d6c620(scheduler, static_cast<Job00d6c620 *>(job->waits.at(i).get()))) {
                    result = 0;
                    break;
                }
            }
            scheduler->waiting.append(job);
        }
        job->state = 2;
        __sync_fetch_and_add(&job->ordered, 1);
    } else if (job->state == 1) {
        D_5989d40 -= D_5938c40->frameTime;
        if (D_5989d40 < 0.0f) {
            D_5989d40 = 3.0f;
            result = 0;
        }
    }
    return result;
}
