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
            static_cast<unsigned>(proto->debugInfo->localVariableCount) * sizeof(HksLocalVariable));
        ChunkStack<Upvalue016bb0c0, 8>::CountingIterator upvalue(&fs->upvalues);
        while (upvalue.get()) {
            proto->debugInfo->upvalueNames[upvalue.index] = upvalue.get()->name;
            if (upvalue.next() == upvalue.end())
                upvalue.clear();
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
