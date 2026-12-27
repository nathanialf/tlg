/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>
#include "tlg_game_scriptcode.h"

/* derived names: an empty record pushed on the stack at +0x17c0; when one
 * of the function's typed locals (the stack at +0x1d68) has a declared type
 * (not -1), every typed local is copied into the record's second stack, the
 * last first, and the record's int at +0xa8 set to 1 */
// NONMATCHING: 784 bytes for 792, 80/162 (round 2788E): the record's push, the forward walk and the slot's
// copy (20 bytes, 0xdad594) are the base's. What remains is the backward walk's entry: the base makes the first
// place whole (`xor r15d, r15d` ahead of the test of the next free element) and tests it once at 0xdad57e, the
// null not threaded; this build threads the null to the end, so the chunk is read behind the test and a fourth
// register (r12) is pushed. last() defined out of line gives the same code (round 2766E).
// previous() in line in the unit and stepping the element ahead of its test gives the first test as the base
// (round 2790E), not the loop's own steps, and changes FUN_00daca10 and FUN_00db1c80
void FUN_00dad350(Object016bb0c0 *self) /* derived name */
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    new (fs->pending.push()) Pending016bb0c0(self->state);
    ChunkStack<Slot016bb0c0, 4>::Iterator slot = fs->slots.begin();
    while (slot.get()) {
        if (slot.get()->type != -1)
            break;
        if (slot.next() == slot.end())
            slot.clear();
    }
    if (!slot.get())
        return;
    Pending016bb0c0 *pending = fs->pending.top;
    for (ChunkStack<Slot016bb0c0, 4>::BackIterator it = fs->slots.last(); it.get();
         it = fs->slots.previous(it))
        pending->second.push(*it.get());
    pending->unknowna8 = 1;
}
