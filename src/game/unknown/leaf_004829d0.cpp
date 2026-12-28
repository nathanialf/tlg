/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a9f10.h"
#include "tlg_game_soldiers00481ec0.h"

void FUN_004a5210(Object016a9f10 *task); /* derived name; not written */

/* derived name: a job of FUN_004a5210 made for a soldier and the time */
static inline void post(SimpleSoldierAi2Ext *soldier, float time)
{
    Job00d680b0 *job = FUN_00d680b0(JobDescriptor00d680b0(FUN_004a5210));
    Object016a9f10 *task = new (job->space()) Object016a9f10(soldier, time);
    job->attach(task);
    job->release();
}

/* derived name: one job with no soldier, then one for each soldier of the
 * holder, whose number is read once (0x482a93). Called by FUN_00228980
 * (0x22899b) with the time of its own task */
// NONMATCHING: 441 bytes for 446, 104 of 109 aligned with leaf_00d6b750.cpp in the mini, every block in the base's
// order. Left: the unread -1 of FUN_00d6b750, dropped by the link, twice (0x482a86, 0x482b50), and the job function's
// address, formed ahead of the zero vector where the base forms it behind it (0x4829f8, 0x482ace; FUN_004a5210 has
// no body yet)
void FUN_004829d0(Object00481ec0 *holder, float time) /* derived name */
{
    post(0, time);
    const int count = holder->soldiers.size();
    for (int i = 0; i < count; ++i)
        post(holder->soldiers.at(i).get(), time);
}
