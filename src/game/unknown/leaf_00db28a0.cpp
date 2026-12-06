/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: the 'meta' slot's definition in the structure being
 * defined (the messages are facts), with structures enabled: a second one
 * is an error; the slot (the structure's second, FUN_00db2540) takes the
 * type named: any for "object", a table, or a structure, the one of that
 * name among the state's structures or the one being defined itself */
// NONMATCHING: 472 bytes for 472, 99/124 in a mini with leaf_00d95b60.cpp (round 938E, 4 compiles):
// one class, the two arguments' registers: the base keeps self in r15 and the type's name in r14, this
// build self in r14 and the name in r15; every other instruction is the base's. Landed on the way: the
// type an int set from the built-in type BEFORE the test against 5 (the base's `mov al, 5` ahead of
// `cmp ebx, 5` is GVN's constant on the equal edge of an int phi, narrowed later; the assignment before
// the test also keeps the test out of the switch on -2 and -1). Lead: what makes the name's range the
// first of the two that greedy assigns (r14 is taken before r15): FUN_00db2a80 (not written) has the
// same lookup with self in r14.
void FUN_00db28a0(CodeGen016bb0c0 *self, ScriptString016bb0c0 *typeName) /* derived name */
{
    if (!self->structures)
        return;
    if (self->defining.meta)
        self->lexer->error("Duplicate 'meta' slot definition.");
    const int builtIn = FUN_00db26b0(typeName);
    StructureSlot016bb0c0 *slot = self->defining.slots + 1;
    int type;
    if (builtIn == -2) {
        type = 0;
    } else if (builtIn == -1) {
        HksObject value;
        findString(self->state->allocator->structures, typeName, value);
        Structure016bb0c0 *structure;
        if ((value.type & 0xf) == 7) {
            structure = &static_cast<StructureObject016bb0c0 *>(value.value.pointer)->structure;
        } else if (self->defining.name == typeName) {
            structure = &self->defining;
        } else {
            char message[0x400];
            FUN_00d95b60(message, sizeof(message),
                         "Undefined structure type '%s' in slot definition.", typeName->chars);
            self->lexer->error(message);
            structure = 0;
        }
        self->defining.meta = 1;
        slot->type = 12;
        slot->structure = structure->id;
        return;
    } else {
        type = builtIn;
        if (builtIn != 5) {
            char message[0x400];
            FUN_00d95b60(message, sizeof(message),
                         "Invalid type name '%s' for meta slot. Must be a object/table/structure",
                         typeName->chars);
            self->lexer->error(message);
        }
    }
    self->defining.meta = 1;
    slot->type = type;
    slot->structure = 0;
}
