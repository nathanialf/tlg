/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c8208.h"

/* slot 17 (0xd6c750): every task at +0x28 put in order (order(), its mode
 * cleared first and, unless `resume` is set, its answer at +0x24 too); then
 * the ready tasks run one by one, each made the thread's current one, run
 * through slot 6 unless it has answered already (the answers anded into
 * the result), its mode set to 4 and its count taken down, and kept on the
 * run list unless bit 1 or 2 of +0x84 is set; collectFinished() between
 * while tasks wait, reapJobs() until the run list is empty; then the
 * leaving tasks taken out */
// NONMATCHING: 41/115, 430 bytes for 478 (round 1625D, 3 compiles in a mini with leaf_00d6ae00.cpp and
// leaf_00d6b600.cpp): every block and instruction is the base's; left is the layout of the run loop: the
// base puts the run list's shared tail (`last = task; next = 0`) above the body, the ready test (+0x68)
// below it and duplicates it after collectFinished() (the waiting test, +0x58, loaded in the block before
// its test: an inner loop headed by that test); here collectFinished() sits above the ready test and the
// waiting test folds into `cmp qword [r13+0x58], 0`. `for (;;) { while (ready) run; if (!waiting) break;
// collect; }`, `while (ready || waiting) { if (!ready) collect; else run; }` and an inner `while (waiting) {
// collect; if (ready) break; }` compile to the same code: the CFG is canonical, the lead is in what the
// loop's blocks hold (the pop's or the append's form), not in the loop's spelling. Round 1632D: `do {
// collect; } while (!ready && waiting)` after the first waiting test apart is the same code again. What
// the base shows: the waiting test's load in each block before the test (`mov rax, [r13+0x58]` at
// 0xd6c8bd and 0xd6c8ec, the test at 0xd6c8d0 on their phi), as a load made partially redundant
// (one predecessor holding the value) gives; here one block loads and compares (`cmp [r13+0x58], 0`).
int Object016c8208::runTasks(int argument, int resume) /* derived name */
{
    const unsigned count = references28.size();
    for (unsigned i = 0; i < count; ++i) {
        Object016c81c0 *task = static_cast<Object016c81c0 *>(references28.at(i).get());
        task->mode = 0;
        if (!resume)
            task->done = 0;
        order(task);
    }
    int result = 1;
    for (;;) {
        while (finished.first) {
            Object016c81c0 *task = finished.takeFirst();
            task->enter();
            if (!task->done) {
                const int done = task->run(argument, resume) != 0;
                result &= done;
                task->done = done;
            }
            D_16dc0b8 = 0;
            task->mode = 4;
            FUN_013bb3f0(&task->waiter);
            if (!(task->flags84 & 6))
                jobs.append(task);
        }
        if (!pending.first)
            break;
        collectFinished();
    }
    while (jobs.first)
        reapJobs();
    removeLeaving();
    return result;
}
