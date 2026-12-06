/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>
#include "tlg_game_scriptcode.h"

/* derived names: an empty record pushed on the stack at +0x17c0; when one
 * of the function's typed locals (the stack at +0x1d68) has a declared type
 * (not -1), every typed local is copied into the record's second stack, the
 * last first, and the record's int at +0xa8 set to 1 */
// NONMATCHING: 764 bytes for 792, 57/162 single-unit (round 965E, 1 compile): the record's push, both walks and
// the copies are the base's. Residual, registers and layout: the base reads the stack's current chunk with the
// record and the next free slot before it tests the slot (the null path keeps its `test r15, r15`: not
// threaded), so the function's state is dead there and three registers do (rbx the record, r14 the chunk,
// r15 the slot; `push rax`); this build threads the null slot to the end, sinks the chunk's read into the
// test and keeps the state live (r12 pushed). The forward walk's step blocks sit before its test in the base.
void FUN_00dad350(CodeGen016bb0c0 *self) /* derived name */
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    new (fs->pending.push()) Pending016bb0c0(self->state);
    if (!fs->slots.top)
        return;
    ChunkStack<Slot016bb0c0, 4>::Chunk *chunk = fs->slots.first;
    Slot016bb0c0 *slot = chunk->start;
    while (slot) {
        if (slot->type != -1)
            break;
        if (slot == chunk->start + 3) {
            chunk = chunk->next;
            slot = chunk ? chunk->start : 0;
        } else
            ++slot;
        if (slot == fs->slots.free) {
            slot = 0;
            chunk = 0;
        }
    }
    if (!slot)
        return;
    Pending016bb0c0 *pending = fs->pending.top;
    chunk = fs->slots.current;
    slot = 0;
    if (Slot016bb0c0 *free = fs->slots.free) {
        if (free == chunk->start) {
            chunk = chunk->prev;
            slot = chunk ? chunk->start + 3 : 0;
        } else
            slot = free - 1;
    }
    while (slot) {
        pending->second.push(*slot);
        if (slot == chunk->start) {
            chunk = chunk->prev;
            slot = chunk ? chunk->start + 3 : 0;
        } else
            --slot;
    }
    pending->unknowna8 = 1;
}
