/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <stddef.h>

#include "tlg_game_scriptcode.h"
#include "tlg_hks.h"
#include "tlg_hks_debugger.h"
#include "tlg_hks_memory.h"
#include "tlg_libc.h"
#include "tlg_types.h"

void *FUN_00d98ac0(lua_State *s, size_t size, unsigned type); /* derived name: leaf_00d98ac0.cpp */
void FUN_00dcb620(Writer00dcaee0 *writer, HksProto *proto);   /* derived name */

/* derived names: ends the function compiled on top (the first part of
 * Lua's close_func): its active locals end at the current instruction, a
 * return is coded (0x12020000), and what the function leaves at +0x8 is
 * made: an HksProto with its debug information in one block (the lines,
 * the local variables and the upvalues' names after it), the code, the
 * constants and the closed functions copied out of their stacks; then the
 * debugger and the profiler are told of it, as the loader does
 * (leaf_00d97940.cpp) */
// NONMATCHING: 115/444, 1915 bytes for 1937 (round 1766D, 3 compiles): every statement, store and
// loop is the base's (the five copies in the base's form: ChunkStack::copyTo); what remains is the
// allocation of the function and of what it leaves across the copies: the base keeps the function in
// rbx and saves it at once (`mov rbx, [r12+0x7dc8]; ...; mov [rbp-0x38], rbx` before the first
// allocation, read back into r13 after the code's copy) with the new object in r15; this build
// keeps the function in r15 and saves the new object (`mov [rbp-0x30], r14`). One difference of
// order under it: the base reads the debug block before the lines' count
// (`mov rcx, [r15+0x48]; mov eax, [r13+0xc30]; mov [rcx+8], eax` at 0xda4a67), the build the count
// first; at the local variables' count (0xda4cd9) both read the count first. Lead: a source form of
// that one statement that evaluates the block first.
void FUN_00da47f0(Object016bb0c0 *self) /* derived name */
{
    for (int i = self->functions.top->activeCount - 1; i >= 0; --i)
        localVariable(self->functions.top, i).endPc = self->functions.top->code.count;
    self->functions.top->activeCount = 0;
    code(self, 0x12020000);

    ScriptFunction016bb0c0 *fs = self->functions.top;
    HksProto *proto = static_cast<HksProto *>(FUN_00d98ac0(self->state, sizeof(HksProto), 5));
    fs->unknown8 = proto;
    memset(&proto->upvalueCount, 0, sizeof(HksProto) - offsetof(HksProto, upvalueCount));
    proto->debugInfo = static_cast<HksDebugInfo *>(FUN_013bd790(
        self->state,
        sizeof(HksDebugInfo) + fs->lines.count * sizeof(int) +
            fs->locals.count * sizeof(HksLocalVariable) + fs->upvalues.count * sizeof(HksString *),
        0x25));
    memset(proto->debugInfo, 0, sizeof(HksDebugInfo));

    proto->codeSize = fs->code.count;
    proto->code = static_cast<u32 *>(FUN_013bd790(self->state, proto->codeSize * sizeof(u32), 10));
    fs->code.copyTo(proto->code);

    proto->debugInfo->lineInfoCount = fs->lines.count;
    if (proto->debugInfo->lineInfoCount) {
        proto->debugInfo->lineInfo = reinterpret_cast<int *>(proto->debugInfo + 1);
        fs->lines.copyTo(proto->debugInfo->lineInfo);
    }

    size_t constantCount = fs->constants.count;
    proto->constantCount = constantCount;
    if (constantCount) {
        proto->constants = static_cast<HksObject *>(
            FUN_013bd790(self->state, constantCount * sizeof(HksObject), 6));
        fs->constants.copyTo(proto->constants);
    }

    size_t protoCount = fs->protos.count;
    if (protoCount) {
        proto->protos = static_cast<HksProto **>(
            FUN_013bd790(self->state, protoCount * sizeof(HksProto *), 11));
        fs->protos.copyTo(proto->protos);
    }
    proto->protoCount = protoCount;

    proto->debugInfo->localVariableCount = fs->locals.count;
    if (proto->debugInfo->localVariableCount) {
        proto->debugInfo->localVariables = reinterpret_cast<HksLocalVariable *>(
            reinterpret_cast<char *>(proto->debugInfo) + sizeof(HksDebugInfo) +
            proto->debugInfo->lineInfoCount * sizeof(int));
        fs->locals.copyTo(proto->debugInfo->localVariables);
    }

    proto->upvalueCount = fs->upvalues.count;
    proto->debugInfo->upvalueNameCount = fs->upvalues.count;
    if (proto->debugInfo->upvalueNameCount) {
        proto->debugInfo->upvalueNames = reinterpret_cast<HksString **>(
            reinterpret_cast<char *>(proto->debugInfo) + sizeof(HksDebugInfo) +
            proto->debugInfo->lineInfoCount * sizeof(int) +
            proto->debugInfo->localVariableCount * sizeof(HksLocalVariable));
        if (fs->upvalues.top) {
            ChunkStack<Upvalue016bb0c0, 8>::Chunk *chunk = fs->upvalues.first;
            Upvalue016bb0c0 *upvalue = chunk->start;
            u32 i = 0;
            while (upvalue) {
                proto->debugInfo->upvalueNames[i] = upvalue->name;
                if (upvalue == chunk->start + 7) {
                    chunk = chunk->next;
                    upvalue = chunk ? chunk->start : 0;
                } else
                    ++upvalue;
                ++i;
                if (upvalue == fs->upvalues.free) {
                    upvalue = 0;
                    chunk = 0;
                }
            }
        }
    }

    proto->numParams = fs->parameterCount;
    proto->flags = fs->vararg;
    proto->debugInfo->name = fs->name;
    proto->debugInfo->lineDefined = fs->lineDefined;
    proto->debugInfo->lastLineDefined = fs->unknownf64[0];
    proto->unknown12 = fs->maxStack;
    proto->debugInfo->source = self->lexer->slot5();

    lua_State *state = self->state;
    if (HksDebugger *debugger = state->global->debugger) {
        ++debugger->depth;
        static_cast<Stepper00d91040 *>(debugger->user)->slot13(debugger, state, proto);
        --debugger->depth;
    }
    if (Writer00dcaee0 *profiler = self->state->global->profiler)
        FUN_00dcb620(profiler, proto);
}
