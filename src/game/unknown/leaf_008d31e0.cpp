/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b02e0.h"

/* derived names: slot 6 of Object016b02e0 (vtable 0x16b02e0, its address at
 * 0x16b0320), the task's run: the log at +0x1d0 emptied, its block kept
 * (each reference released, then the count cleared, 0x8d32d8); done (1) when
 * the argument is set; else, resumed with 4, each object of the array at
 * +0x168, from the last, gets 1 at +0x48 under the array's lock, and the
 * run is done; any other resume is not done (0) */
// NONMATCHING: 87/138 single unit (580 bytes for 579; round 1854S): every instruction in the base's order but the
// registers: the result is in ecx here and moved to eax at the end (the base builds it in eax: `mov eax, 1` after the
// unlock's exchange, 0x8d33f9), and this object is in r12 (the base r13). Made here: ISel shares the constant 1 of the
// unlock's expected value with the result's phi, and PHI elimination copies it right after that def (above the
// exchange's eax), so the result cannot take eax; in the base the result's 1 is made after the exchange (a block of
// its own before the return, then tail-duplicated?). Lead: what keeps the `return 1` block apart in the base.
int Object016b02e0::run(int argument, int resume)
{
    entries1d0.removeAll();
    if (argument)
        return 1;
    if (resume != 4)
        return 0;
    items168.lock.lock();
    for (int i = items168.size(); i > 0; --i)
        items168.at(i - 1).get()->unknown48 = 1;
    items168.lock.unlock();
    return 1;
}
