/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: the names of the three slots every structure starts with
 * (string objects of the VM, made at its start by FUN_00dd8ba0) */
extern ScriptString016bb0c0 D_598c108; /* derived name: the slot of the words' types */
extern ScriptString016bb0c0 D_598c098; /* derived name: the 'meta' slot */
extern ScriptString016bb0c0 D_598c0d0; /* derived name: the 'proxytable' slot */

/* derived name: adds a slot to a structure: its name, the type it holds
 * and that type's structure, its place and its word in an instance (seven
 * words to a block of eight, after the block's word of types), as
 * FUN_00db2a80 adds a declared one */
static inline StructureSlot016bb0c0 *addSlot(Structure016bb0c0 *structure,
                                             ScriptString016bb0c0 *name, int type, u16 id)
{
    StructureSlot016bb0c0 *slot = &structure->slots[structure->slotCount];
    slot->name = name;
    slot->structure = id;
    slot->type = type;
    const u8 position = structure->slotCount;
    slot->position = position;
    slot->index = (position / 7 * 8 | position % 7) + 1;
    ++structure->slotCount;
    return slot;
}

/* derived names: the start of a structure's definition (the message is a
 * fact), with structures enabled: a built-in type's name is refused; the
 * structure being defined is emptied and named, and given its three own
 * slots: the words' types, the 'meta' slot and the 'proxytable' slot (a
 * table); FUN_00db28a0 and FUN_00db2870 then take the last two's
 * definitions and FUN_00db2a80 the declared slots */
void FUN_00db2540(CodeGen016bb0c0 *self, ScriptString016bb0c0 *name) /* derived name */
{
    if (!self->structures)
        return;
    if (FUN_00db26b0(name) != -1) {
        char message[0x400];
        FUN_00d95b60(message, sizeof(message), "Cannot use '%s' as a structure name.", name->chars);
        self->lexer->error(message);
    }
    Structure016bb0c0 *structure = &self->defining;
    structure->slotCount = 0;
    structure->meta = 0;
    structure->open = 0;
    structure->unknown10 = 0;
    structure->id = 0x3ff;
    structure->name = name;

    StructureSlot016bb0c0 *types = &structure->slots[0];
    memset(types, 0, sizeof(*types));
    types->internal = 3;
    types->index = 0;
    types->name = &D_598c108;
    ++structure->slotCount;

    addSlot(structure, &D_598c098, 0, 0)->internal = 1;
    addSlot(structure, &D_598c0d0, 5, 0xffff)->internal = 2;
    structure->meta = 0;
    structure->open = 0;
}
