/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: codes the checks of a function's typed parameters at its
 * start: for each parameter with a declared type (not -1 or 0), opcode 0x53
 * with the structure's id for a structure (type 12), else opcode 0x52 with
 * the type, A the parameter's register; then, with the flag at +0x34 set,
 * the instruction 0x12020000 */
// NONMATCHING: 330 bytes for 340 single-unit; the two checks' arms are the base's. Left: the walk's step (the
// class of FUN_00dac4d0, FUN_00da7bc0, FUN_00dab390, FUN_00da4250, FUN_00db4280). MECHANISM (round 1776S,
// machine dumps of this unit): the base's join after the chunk's step (0xdac26c) has THREE phis with a zero on
// the null-chunk edge: the slot (r13), the chunk (r12) and a second copy of the slot that is the value
// compared with the next free one (rax); instruction selection makes one zero and a COPY for each further
// phi, and machine sinking splits a critical edge at the second cheap instruction it meets for it
// (MachineSink.cpp isWorthBreakingCriticalEdge), so three phis give the base's block of three zeros
// (0xdac1be) and two phis (this build: slot and chunk) give none. The third phi survives the duplicate-phi
// merge only when it differs from the slot's in the IR: its type. DIAGNOSTIC (not kept: a local declared for
// its type): with `void *next` assigned beside the slot on each of the three paths and compared with the
// next free one, and the slot declared before the chunk (the phis' order: `xor r13d` before `xor r12d`, the
// slot's cmove first), the function is EQUAL (100 instructions, 340 bytes; the unit as compiled is
// s1776/leaf_00dac170.cpp.c4diag). What is not known is the developers' form of it: the walk keeps the next
// element in two variables of different pointer types (an iterator whose element and chunk are untyped
// beside the stack's typed pointers, or a step that returns the element in another type than the iterator
// holds): a ruling on the stack's model, then one compile for each of the family. Tried before it (2
// compiles): the walk as members of the stack over a reference to a typed element-and-chunk pair (this
// same code), and the step out of line in its own unit inlined by the link (310 bytes, no cmov: further).
// Round 1778S, the ruled test (taken back, it failed: fewer than three walk functions equal): an Iterator of
// ChunkStack (members stack, element as void *, chunk; begin(), next() returning T * and storing the element,
// end() as stack->free compared at the site, clear(), prev(), last(); ~ChunkStack's walk written with it):
// this function and FUN_00dac4d0 (in its mini) EQUAL; FUN_00db4280 one instruction (the copy block of its two
// step paths shared and falling through, so not tail-duplicated); FUN_00da7bc0 958/964 B, FUN_00dad350
// 780/792 B, FUN_00db4b00 2959 B equal size, 637/654 (the two walks' phi orders are those of iterators
// whose allocas stand in the reverse order: inlined callees' allocas), FUN_00dab390, FUN_00db47a0,
// FUN_00da4250 not equal. Header and units as compiled: s1778/iter78/ in the round's scratch
void FUN_00dac170(Object016bb0c0 *self) /* derived name */
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    if (fs->parameterTypes.top) {
        ChunkStack<Slot016bb0c0, 16>::Chunk *chunk = fs->parameterTypes.first;
        Slot016bb0c0 *slot = chunk->start;
        int reg = 0;
        while (slot) {
            switch (slot->type) {
            case -1:
            case 0:
                break;
            case 12:
                codeABx(self, 0x53, reg, slot->structure->id);
                break;
            default:
                codeABx(self, 0x52, reg, slot->type);
                break;
            }
            if (slot == chunk->start + 15) {
                chunk = chunk->next;
                slot = chunk ? chunk->start : 0;
            } else {
                ++slot;
            }
            ++reg;
            if (slot == fs->parameterTypes.free) {
                slot = 0;
                chunk = 0;
            }
        }
    }
    if (self->unknown34)
        code(self, 0x12020000);
}
