/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_chunkstack.h"
#include "tlg_game_compiler00da5b20.h"
#include "tlg_hks.h"
#include "tlg_hks_memory.h"

/* derived name: an instruction given another opcode, the opcode's field
 * six bits wide (the low bit of the new opcode dropped) where the old
 * opcode's operands take 26 bits (mode 2 or 4 with no flag at +0x4), else
 * seven */
static inline u32 setOpcode(u32 i, u32 op)
{
    const OpInfo00da77f0 &info = D_598aa20[i >> 25];
    if (info.unknown4 == 0 && (info.mode == 4 || info.mode == 2))
        return (i & 0x3ffffff) | (op >> 1) << 26;
    return (i & 0x1ffffff) | op << 25;
}

/* derived name: an RK operand of nine bits names a constant (Lua's ISK) */
static inline bool isConstant(u32 rk)
{
    return rk >= 0x100;
}

/* derived names: a function's code specialised after it is compiled, then
 * the functions defined in it: (1) the instructions that read a key (opcode
 * 12, and 20 or 21) are given their string-constant forms when the key is a
 * string constant (opcodes 0 and 15), else their general ones (10 and 16);
 * opcodes 30 and 37 become 2 and 22; (2) the instructions a jump lands on
 * are marked (an array of ints, one per instruction, from the VM's memory,
 * tag 0x22): after a test or a skip both next ones, after a jump the next
 * one and its target; (3) an instruction no jump lands on, whose
 * predecessor (past any opcode 76) leaves its result where the instruction
 * reads it, is given the entry's fused form when the operands agree (its A
 * or its B the predecessor's A) */
// NONMATCHING: 1173 bytes as the base, 12/314 single-unit and in a mini (round 1399E, 2 compiles, written only; 1431E): every
// pass, block and constant is the base's. Left: the count's test (n > 0) is threaded once at the entry in
// the base, the n <= 0 path an allocation straight into the free; here the marks' clearing and loops test
// it again after the allocation; the second pass walks the code by index (`[r15 + r14*4]`, the jump's
// offset read from memory again: GVN merges a source re-read, measured) where this build walks pointers;
// then register assignment (the state in r15, the count in r14).
void FUN_00df0950(lua_State *s, HksProto *proto) /* derived name */
{
    const int n = proto->codeSize;
    u32 *code = const_cast<u32 *>(proto->code);
    const HksObject *k = proto->constants;
    for (int pc = 0; pc < n; ++pc) {
        u32 i = code[pc];
        if ((i & 0xfe000000) == 0x18000000) {
            const u32 c = i >> 8 & 0x1ff;
            if (isConstant(c) && (k[c & 0xff].type & 0xf) == 4)
                i = (i & 0x1fe00ff) | (c & 0xff) << 8;
            else
                i = setOpcode(i, 10);
            code[pc] = i;
        }
        if ((i & 0xfc000000) == 0x28000000) {
            const u32 b = i >> 17 & 0x1ff;
            if (isConstant(b) && (k[b & 0xff].type & 0xf) == 4)
                i = (i & 0x1ffff) | (b & 0xff) << 17 | 15 << 25;
            else
                i = setOpcode(i, 16);
            code[pc] = i;
        }
        if ((i & 0xfe000000) == 0x3c000000) {
            i = setOpcode(i, 2);
            code[pc] = i;
        }
        if ((i & 0xfe000000) == 0x4a000000) {
            i = setOpcode(i, 22);
            code[pc] = i;
        }
    }

    const size_t size = n * sizeof(int);
    int *targets = static_cast<int *>(FUN_013bd790(s, size, 0x22));
    for (int pc = 0; pc < n; ++pc)
        targets[pc] = 0;
    for (int pc = 0; pc < n; ++pc) {
        const u32 i = code[pc];
        switch (i >> 25) {
        case 13:
            if (!(i >> 8 & 0xff))
                break;
        case 1:
        case 4:
        case 5:
        case 14:
        case 56:
        case 57:
        case 58:
        case 59:
        case 61:
            targets[pc + 1] = 1;
            targets[pc + 2] = 1;
            break;
        case 28:
        case 62:
        case 63:
            targets[pc + 1] = 1;
            targets[pc + 1 + static_cast<int>((i >> 8 & 0x1ffff) - 0xffff)] = 1;
            break;
        }
    }

    for (int pc = 0; pc < n; ++pc) {
        if (pc <= 0 || targets[pc])
            continue;
        int p = pc;
        u32 previous;
        do
            previous = code[--p];
        while (p > 0 && previous >> 25 == 76);
        if (!D_598aa20[previous >> 25].unknown20)
            continue;
        const u32 i = code[pc];
        const u32 fused = D_598aa20[i >> 25].unknown28;
        if (fused == 92)
            continue;
        switch (D_598aa20[fused].unknown24) {
        case 2:
            if (static_cast<u8>(i >> 17) != static_cast<u8>(previous))
                continue;
            break;
        case 1:
            if (static_cast<u8>(i) != static_cast<u8>(previous))
                continue;
            break;
        default:
            continue;
        }
        code[pc] = setOpcode(i, D_598aa20[fused].opcode);
    }

    freeBlock(s, targets, size, 0x22);

    for (int j = 0; j < proto->protoCount; ++j)
        FUN_00df0950(s, proto->protos[j]);
}
