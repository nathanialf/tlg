/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_memory.h"

/* derived names: a collected object's head as the collector frees it: the
 * kind of block it is in bits 2 to 9 (the kind the profiler is told: 0 a
 * table, 5 a script function's code, 14 a thread) and its size in bytes
 * from bit 10 */
static inline unsigned objectKind(u64 head)
{
    return static_cast<u32>(head) >> 2 & 0xff;
}

/* derived names: a script function's code as its free reads it: the flags
 * byte at +0x15 (bit 3: the instructions are not its own), the count of
 * its instructions at +0x18; the other counts are tlg_hks.h's HksProto's */
struct HksProto00dc7100 { /* derived name */
    u8 unknown0[0x15];
    u8 flags; /* +0x15 */
    u8 unknown16[0x2];
    unsigned codeSize; /* +0x18 */
    u8 unknown1c[0x4];
    u32 *code; /* +0x20 */
    unsigned constantCount;
    HksObject *constants; /* +0x30 */
    unsigned protoCount;
    HksProto **protos; /* +0x40 */
    /* +0x48: its debug information, one block with the lines (4 bytes
     * each, their count at +0x8), the upvalues' names and the local
     * variables after the 0x48 bytes of its head */
    HksDebugInfo *debugInfo;
};

struct HksDebugInfo00dc7100 { /* derived name */
    u8 unknown0[0x8];
    unsigned lineCount; /* +0x8 */
    u8 unknownc[0xc];
    unsigned upvalueNameCount; /* +0x18 */
    u8 unknown1c[0x1c];
    unsigned localVariableCount; /* +0x38 */
    u8 unknown3c[0xc];
};

/* derived name: the debugger's handler as the collector calls it: told of
 * a script function's code before it is freed (slot 14) */
class HksDebugHandler00dc7100
{ /* derived name */
  public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void protoFreed(HksDebugger *debugger, lua_State *s,
                            HksProto00dc7100 *proto) = 0; /* derived name */
};

/* FUN_00dc7100: a collected object given back to the memory manager, with
 * the blocks it owns: a thread's stack and call records, a script
 * function's instructions, constants, inner functions and debug
 * information (the debugger told first), a table's hash and array parts;
 * then the object's own block. derived name */
void FUN_00dc7100(HksMemory00dc6090 *memory, HksGcObject *object)
{
    const u64 head = object->flags;
    const unsigned kind = objectKind(head);
    switch (kind) {
    case 0: {
        HksTable *table = reinterpret_cast<HksTable *>(object);
        if (table->nodes) {
            const unsigned nodeCount = table->mask + 1;
            const size_t size = nodeCount * (sizeof(HksNode *) + sizeof(HksNode));
            freeBlock(memory, reinterpret_cast<HksNode **>(table->nodes) - nodeCount, size, 1);
        }
        if (table->array)
            freeBlock(memory, table->array, table->arraySize * sizeof(HksObject), 2);
        break;
    }
    case 14: {
        lua_State *thread = reinterpret_cast<lua_State *>(object);
        if (thread->stack) {
            const unsigned stackSize =
                static_cast<unsigned>((thread->last - thread->stack + 5) * sizeof(HksObject));
            freeBlock(memory, thread->stack, stackSize, 15);
        }
        if (thread->callInfos)
            freeBlock(memory, thread->callInfos,
                      reinterpret_cast<u8 *>(thread->callInfoLimit) -
                          reinterpret_cast<u8 *>(thread->callInfos),
                      16);
        break;
    }
    case 5: {
        HksProto00dc7100 *proto = reinterpret_cast<HksProto00dc7100 *>(object);
        if (lua_State *s = memory->state)
            if (HksDebugger *debugger = s->global->debugger) {
                ++debugger->depth;
                static_cast<HksDebugHandler00dc7100 *>(debugger->user)
                    ->protoFreed(debugger, s, proto);
                --debugger->depth;
            }
        if (proto->code && !(proto->flags & 8))
            freeBlock(memory, proto->code, proto->codeSize * sizeof(u32), 10);
        if (proto->constants)
            freeBlock(memory, proto->constants, proto->constantCount * sizeof(HksObject), 6);
        if (proto->protos)
            freeBlock(memory, proto->protos, proto->protoCount * sizeof(HksProto *), 11);
        if (HksDebugInfo00dc7100 *debugInfo =
                reinterpret_cast<HksDebugInfo00dc7100 *>(proto->debugInfo))
            freeBlock(memory, debugInfo,
                      sizeof(HksDebugInfo00dc7100) + debugInfo->lineCount * sizeof(int) +
                          debugInfo->localVariableCount * sizeof(HksLocalVariable) +
                          debugInfo->upvalueNameCount * sizeof(HksString *),
                      7);
        break;
    }
    }
    freeBlock(memory, object, head >> 10, kind);
}
