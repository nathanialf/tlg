/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"
#include "tlg_hks.h"

/* derived names: slot 145 of the vtable at 0x16bb0c0 (its pointer at 0x16bb558):
 * with structures enabled, the structure of the name given looked up
 * in the state's table of structures and kept at +0x9310, an error when
 * there is none (the message is a fact) */
// The structure is the userdata's payload past its block, through the block's type (cookbook
// 11801's bitcast form): the select is tested (`cmove rbx, rax; test rbx, rbx`, the base's) where
// the field's address was taken as never null
void FUN_00db31d0(Object016bb0c0 *self, HksString *name) /* derived name */
{
    if (!self->structures)
        return;
    const HksObject value = findString(self->state->global->structureTypes, name);
    HksStructurePrototype *structure =
        (value.type & 0xf) == 7 ? reinterpret_cast<HksStructurePrototype *>(
                                      static_cast<HksUserdata *>(value.value.pointer) + 1)
                                : 0;
    if (!structure) {
        char message[0x400];
        FUN_00d95b60(message, sizeof(message), "Attempt to reference an undefined structure '%s'.",
                     name->data);
        self->lexer->error(message);
    }
    self->structure = structure;
}
