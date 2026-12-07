/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* derived name: hksi_lua_pushfstring (FUN_00d96630) */
const char *FUN_00d96630(lua_State *s, const char *format, ...);

/* derived names: the loader of a precompiled chunk as FUN_00d9bbd0 reads
 * it: its state, the chunk's name at +0x70 (as leaf_00d97940.cpp's stream)
 * and at +0x8c the stack index of the table that maps the chunk's
 * structure prototypes' ids to this VM's */
struct Loader00d9bbd0 { /* derived name */
    lua_State *state;
    u8 unknown8[0x68];
    const char *name; /* +0x70 */
    u8 unknown78[0x14];
    int prototypeMap; /* +0x8c */
};

/* derived name: Lua's lua_topointer at an index, null when the index
 * reaches nothing */
static inline void *toPointerAt(lua_State *s, int index)
{
    HksObject *value;
    if (indexToHksObjectSafe(s, index, &value))
        return 0;
    switch (value->type & 0xf) {
    case 5:
    case 8:
    case 9:
    case 10:
    case 12:
        return value->value.pointer;
    case 2:
        return value->value.pointer;
    case 7:
        return static_cast<HksUserdata *>(value->value.pointer) + 1;
    default:
        return 0;
    }
}

/* derived name: an instruction's structure prototype id (bits 8 to 24)
 * mapped through the table: the id it has here put in bits 8 to 23, bit
 * 24 cleared; false when the table has none for it */
static inline bool remapPrototype(HksTable *map, u32 *instruction)
{
    HksObject key;
    key.type = 2;
    key.value.pointer = reinterpret_cast<void *>(static_cast<u64>(*instruction >> 8 & 0x1ffff));
    const HksObject id = FUN_00d9bf30(map, &key);
    if ((id.type & 0xf) != 2)
        return false;
    *instruction = (*instruction & 0xfe0000ff) |
                   (static_cast<u32>(reinterpret_cast<u64>(id.value.pointer)) << 8 & 0xffff00);
    return true;
}

/* derived names: a loaded function's instructions that name a structure
 * prototype (the opcodes 0x53 and 0x59 in their own operand, 0x4b and 0x50,
 * and 0x51 of the kind 0xc, in the next instruction's) given the ids of this
 * VM, then its functions' the same; false, with the error pushed, when an id
 * is not in the table or the operand's instruction is past the end */
// NONMATCHING: 878 bytes for 850 (round 1453E, 3 compiles in all). The base's jump table over 0x50 to
// 0x59 (0x50 to the next instruction's operand, 0x51 the kind test, 0x53 and 0x59 the own operand, the
// rest past) is this build's too, 0x4b tested before it. Left: register allocation from the prologue
// (the base keeps the loader in a stack slot at rbp-0x48 and the code's base in r12, this build the
// loader in r14 and the table in the slot).
int FUN_00d9bbd0(Loader00d9bbd0 *loader, HksProto *proto)
{
    HksTable *map = static_cast<HksTable *>(toPointerAt(loader->state, loader->prototypeMap));
    int ok = 1;
    for (u32 *pc = proto->code; pc < proto->code + proto->codeSize; ++pc) {
        bool remapped = true;
        switch (*pc >> 25) {
        case 0x53:
        case 0x59:
            remapped = remapPrototype(map, pc);
            break;
        case 0x51:
            if ((*pc & 0x1e00000) != 0x1800000)
                break;
            /* fall through */
        case 0x4b:
        case 0x50:
            if (!(pc + 1 < proto->code + proto->codeSize)) {
                FUN_013aacc0(loader->state, "Malformed bytecode stream", 25);
                ok = 0;
                goto protos;
            }
            remapped = remapPrototype(map, pc + 1);
            break;
        }
        if (!remapped) {
            FUN_00d96630(loader->state, "%s: %s in precompiled chunk", loader->name,
                         "Malformed opcode stream: not all referenced prototypes serialized.");
            ok = 0;
            break;
        }
    }
protos:
    for (unsigned i = 0; i < unsigned(proto->protoCount); ++i)
        ok = ok && FUN_00d9bbd0(loader, proto->protos[i]);
    return ok;
}
