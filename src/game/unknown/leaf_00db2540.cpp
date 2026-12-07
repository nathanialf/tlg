/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: the names of the three slots every structure starts with
 * (string objects of the VM, made at its start by FUN_00dd8ba0) */
extern HksString D_598c108; /* derived name: the slot of the words' types */
extern HksString D_598c098; /* derived name: the 'meta' slot */
extern HksString D_598c0d0; /* derived name: the 'proxytable' slot */

/* derived name: adds a slot to a structure: its name, the type it holds
 * and that type's structure, its place and its word in an instance (seven
 * words to a block of eight, after the block's word of types), as
 * FUN_00db2a80 adds a declared one */
static inline HksStructSlot *addSlot(HksStructurePrototype *structure, HksString *name, int type,
                                     u16 id)
{
    HksStructSlot *slot = &structure->slots[structure->slotCount];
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
void FUN_00db2540(Object016bb0c0 *self, HksString *name) /* derived name */
{
    if (!self->structures)
        return;
    if (FUN_00db26b0(name) != -1) {
        char message[0x400];
        FUN_00d95b60(message, sizeof(message), "Cannot use '%s' as a structure name.", name->data);
        self->lexer->error(message);
    }
    HksStructurePrototype *structure = &self->defining;
    structure->slotCount = 0;
    structure->meta = 0;
    structure->allowsBackingTable = 0;
    structure->unknown10 = 0;
    structure->id = 0x3ff;
    structure->name = name;

    HksStructSlot *types = &structure->slots[0];
    memset(types, 0, sizeof(*types));
    types->internal = 3;
    types->index = 0;
    types->name = &D_598c108;
    ++structure->slotCount;

    addSlot(structure, &D_598c098, 0, 0)->internal = 1;
    addSlot(structure, &D_598c0d0, 5, 0xffff)->internal = 2;
    structure->meta = 0;
    structure->allowsBackingTable = 0;
}

/* derived name: adds a declared slot as addSlot does, the count read once
 * before the slot is written (the place taken from it: `movzx eax, sil`
 * at 0xdb2bf2, no read after the type's byte) */
static inline void declareSlot(HksStructurePrototype *structure, HksString *name, int type, u16 id)
{
    const u64 count = structure->slotCount;
    HksStructSlot *slot = &structure->slots[count];
    slot->name = name;
    slot->structure = id;
    slot->type = type;
    const u8 position = count;
    slot->position = position;
    slot->index = (position / 7 * 8 | position % 7) + 1;
    ++structure->slotCount;
}

/* derived names: a declared slot's definition in the structure being
 * defined (the messages are facts), with structures enabled: a second slot
 * of the name and a 225th slot are errors; the slot takes the type named:
 * any for "object", a structure (the one of that name among the state's
 * structures or the one being defined itself), or a built-in type, of
 * which "struct" and "ui64" are refused */
// NONMATCHING: 56/178, 639 bytes against 693 single-unit (634 in a mini with
// leaf_00d95b60.cpp; 3 compiles): the built-in type
// is tested here -2, 12, -1, 11 (the base -2, -1, 12, 11, the default's
// `mov edx, eax` after the test of 12), and the two definitions share their
// tail from the place's byte on (the base reads the count once, before the
// slot's stores, in each); the write of the type before the test of 12 gave
// the same bytes as the test chain.
// (Round 1460S: a switch on -1 first, -2, then a default holding the 12 and 11 tests gives the same
// bytes: the 12 test is folded with -2's compare either way; the base keeps -2, -1 as one compare pair
// and 12, 11 as a chain after it.)
void FUN_00db2a80(Object016bb0c0 *self, HksString *name, HksString *typeName) /* derived name */
{
    if (!self->structures)
        return;
    HksStructurePrototype *structure = &self->defining;
    if (hasSlot(structure, name))
        self->lexer->error("Duplicate slot name.");
    if (structure->slotCount >= 224)
        self->lexer->error("Too many slots in the structure. Cannot add any more.");
    const int builtIn = FUN_00db26b0(typeName);
    int type;
    if (builtIn == -2) {
        type = 0;
    } else if (builtIn == -1) {
        HksObject value;
        findString(self->state->global->structureTypes, typeName, value);
        HksStructurePrototype *held;
        if ((value.type & 0xf) == 7) {
            held = &static_cast<StructureObject016bb0c0 *>(value.value.pointer)->structure;
        } else if (structure->name == typeName) {
            held = structure;
        } else {
            char message[0x400];
            FUN_00d95b60(message, sizeof(message),
                         "Undefined structure type '%s' in slot definition.", typeName->data);
            self->lexer->error(message);
            held = 0;
        }
        declareSlot(structure, name, 12, held->id);
        return;
    } else {
        type = builtIn;
        if (builtIn == 12)
            self->lexer->error("Cannot use 'struct' as a type name. Must be a structure name.");
        else if (builtIn == 11)
            self->lexer->error("Unable to store UI64 values in a structure.");
    }
    declareSlot(structure, name, type, 0xffff);
}
