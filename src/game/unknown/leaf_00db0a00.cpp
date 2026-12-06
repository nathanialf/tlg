/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_compiler00da5b20.h"
#include "tlg_game_scriptcode.h"

/* derived names: Lua's luaK_setreturns by the kinds of FUN_00da77f0: a
 * call (kind 14) made to keep the count of results asked for (its C's low
 * byte), a vararg (kind 15) made to give that count of values (its B, the
 * width of B by the opcode's mode) into the next free register, which it
 * takes; the instruction read and written back through its index each time */
// NONMATCHING: 698 vs 702 bytes, 22/174: the call's C and the vararg's A are read and written through
// two lookups of the instruction; here JumpThreading threads the read's fast path (the chunk in use) into
// the write's, the base keeps the read's merge (the chunk, its start and the element after the merge) and
// tests again. Lead: ChunkStack::at with one return (the chunk chosen, then its element) makes that block
// too costly to duplicate (JumpThreading's threshold of 6); a shared-header change, measured region-wide
void FUN_00db0a00(CodeGen016bb0c0 *self, Expression016bb0c0 *e, int results) /* derived name */
{
    if (e->kind == 14) {
        SCRIPT_CODE(self->functions.top, e) =
            (SCRIPT_CODE(self->functions.top, e) & 0xffff00ff) | (((results + 1) << 8) & 0xff00);
    } else if (e->kind == 15) {
        int b = results + 1;
        u32 i = SCRIPT_CODE(self->functions.top, e);
        switch (D_598aa20[i >> 25].mode) {
        case 2:
        case 4:
            i = (i & 0xfc01ffff) | ((b << 17) & 0x3fe0000);
            break;
        default:
            i = (i & 0xfe01ffff) | ((b << 17) & 0x1fe0000);
            break;
        }
        SCRIPT_CODE(self->functions.top, e) = i;
        SCRIPT_CODE(self->functions.top, e) = (SCRIPT_CODE(self->functions.top, e) & 0xffffff00) |
                                              (self->functions.top->freeRegister & 0xff);
        reserveRegisters(self, 1);
    }
}
