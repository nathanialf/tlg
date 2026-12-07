/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"
#include "tlg_hks.h"

/* derived names: slot 88 of the vtable at 0x16bb0c0, a function's body
 * begun (Lua's body with open_func): the function's name made from the
 * names of its statement (joined by '.' and ':', at most 511 characters)
 * and the names' stack emptied, the function made in the next room of the
 * functions' stack (FUN_00da3370) and pushed, its line kept, a table
 * pushed on its script state and its object kept; a method declares the
 * local "self" first */
// NONMATCHING: 1454 = 1454, 152/324 single-unit: the names' walk is dac4d0's class (the base compares a
// second copy of the next entry with the next free one, `mov rax, rbx` and `xor eax, eax` on the null chunk,
// and keeps the first chunk, the room and the state on the stack), the clamp's cmov the other way round
// (`cmovb` into the room left); the rest is registers
void FUN_00dab390(Object016bb0c0 *self, int method, int line) /* derived name */
{
    char buffer[0x200];
    size_t length = 0;
    ScriptFunction016bb0c0 *room = self->functions.free;
    HksState00dd1740 *state = self->state;
    if (self->entries.top) {
        ChunkStack<Entry016bb0c0, 4>::Chunk *chunk = self->entries.first;
        Entry016bb0c0 *entry = chunk->start;
        while (entry) {
            if (entry->unknown8 == 1)
                buffer[length++] = '.';
            else if (entry->unknown8 == 2)
                buffer[length++] = ':';
            const ScriptString016bb0c0 *string = static_cast<ScriptString016bb0c0 *>(entry->value);
            size_t available = sizeof(buffer) - length;
            size_t count = string->length & 0x3fffffffffffffff;
            count = count < available ? count : available;
            memcpy(buffer + length, string->chars, count);
            length += count;
            if (entry == chunk->start + 3) {
                chunk = chunk->next;
                entry = chunk ? chunk->start : 0;
            } else
                ++entry;
            if (entry == self->entries.free) {
                entry = 0;
                chunk = 0;
            }
        }
    }
    self->entries.clear();
    buffer[length < sizeof(buffer) - 1 ? length : sizeof(buffer) - 1] = 0;
    Name016bb0c0 *name = 0;
    if (length)
        name = FUN_00dd0a60(&self->state->allocator->names, self->state, buffer, length);
    FUN_00da3370(room, state, self, name);
    self->functions.push();
    self->functions.top->lineDefined = line;
    ScriptFunction016bb0c0 *fs = self->functions.top;
    hksi_lua_checkstack(fs->state, 1);
    FUN_00d91880(fs->state, 0, 16);
    fs->unknown10 = topPointer(fs->state);
    if (method) {
        declareLocal(self, "self", 4, 0, -1);
        activateLocals(self, 1);
    }
}
