/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"
#include "tlg_hks.h"

/* derived names: slot 145 of the vtable at 0x16bb0c0 (its pointer at 0x16bb558):
 * with structures enabled, the structure of the name given looked up
 * in the state's table of structures and kept at +0x9310, an error when
 * there is none (the message is a fact) */
// NONMATCHING: 73/81 in the module: the nil value's two addresses are formed value word first in
// the base (`lea rcx, D+8; lea r8, D` at 0xdb3204) and its two loads take edx and rax (the build: D
// first, eax and rcx), d96dd0's class. Round 615B, link-stage IR cut and compiled alone: the two
// pointer phis in the order type, value and the two loads in the order value, type give the base's
// bytes; SROA promotes the type's slice first (phis at the block's front, so value, type) and
// InstCombine's FoldPHIArgLoadIntoPHI keeps it; findString returning the value, or the struct
// without its explicit padding, does not change it. The structure is the userdata's payload past
// its block, through the block's type (cookbook 11801's bitcast form): the select is tested
// (`cmove rbx, rax; test rbx, rbx`, the base's) where the field's address was taken as never null
void FUN_00db31d0(CodeGen016bb0c0 *self, ScriptString016bb0c0 *name) /* derived name */
{
    if (!self->structures)
        return;
    HksObject value;
    findString(self->state->allocator->structures, name, value);
    Structure016bb0c0 *structure = (value.type & 0xf) == 7
                                       ? reinterpret_cast<Structure016bb0c0 *>(
                                             static_cast<HksUserdata *>(value.value.pointer) + 1)
                                       : 0;
    if (!structure) {
        char message[0x400];
        FUN_00d95b60(message, sizeof(message), "Attempt to reference an undefined structure '%s'.",
                     name->chars);
        self->lexer->error(message);
    }
    self->structure = structure;
}
