/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00faa6c0.h"
#include "tlg_types.h"

/* FUN_00fbb590 (func_00fba4b0.cpp) */
extern template void Array05943280<Plane00fbb4b0>::push(const Plane00fbb4b0 &);

/* derived name: fills the planes of the object over the argument (not
 * traced) */
void FUN_00fa6c50(Object00faa6c0 *self, Argument00faa6c0 *argument,
                  Array01343a80<Plane00fbb4b0> *planes, int unknown); /* derived name */

static const float EPSILON = 1e-5f; /* derived name */

/* derived name: slot 7 of the vtable at 0x16d4130 (FUN_013e28e0 calls it):
 * the state set from the info's word, the planes made into a local array
 * with room for eight, then, unless the info's size is under 1e-5, appended
 * to the argument's planes */
// NONMATCHING: in a mini (this unit, leaf_0139e0d0.cpp, leaf_00ebf3f0.cpp) 60/143, 514 bytes against 550,
// three compiles (round 1144B): the instruction stream is the base's but registers and one block's place: the
// build keeps 0x5943280 in r13 and the count in r12 (the base's FUN_00fa67e0 form exactly), the base keeps the
// count in r13 and the target in r12, forms 0x5943280 again at each use (three `lea`), and places the skip's
// block (`mov r14, [rbp-0x48]; jmp`) right after the size's compare (`jbe` to the append)
// Round 2178D (one compile, the append inside `if (size >= EPSILON)`: the same 514 bytes): the cause is read.
// The base loads the array's data once before the loop and hands it to the destructor (r14 beside the loop's
// rbx); the build reads it again after the pushes. Kept across them, it is one more value over the calls, the
// table's address finds no register and is made again at each use (the three `lea`). A call can leave the
// array alone only if its address did not escape in FUN_00fa6c50: that function DEFINED in the module, its
// planes argument inferred nocapture (cookbook 2291). It is not written (0x3a6b bytes); so this body and its
// copies (FUN_00faa8f0 over the second record; FUN_0123d200 and FUN_0123d430 over FUN_01239790) wait on it
void FUN_00faa6c0(Object00faa6c0 *self, Argument00faa6c0 *argument) /* derived name */
{
    const InfoRecord00faa6c0 &info = argument->info->records[0];
    const int state = self->state;
    if (info.unknown10) {
        if (state == 3 || state == 0)
            self->state = 1;
    } else if (state == 1 || state == 2) {
        self->state = 3;
    }
    Array01343a80<Plane00fbb4b0> planes(8);
    FUN_00fa6c50(self, argument, &planes, 0);
    if (info.unknown90 < EPSILON)
        return;
    Array01343a80<Plane00fbb4b0> &target = argument->planes[0];
    const unsigned count = planes.size();
    target.reserve(target.size() + count);
    for (const Plane00fbb4b0 *plane = planes.begin(), *end = plane + count; plane != end; ++plane)
        target.push(*plane);
}
