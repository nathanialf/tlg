/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_sce_gnm.h"
#include "tlg_types.h"

#include "tlg_game_gnm.h"
#include "tlg_game_jscomputecontext.h"

/* The graphics library's compute context header, as its reports name it
 * (0x15cbfa7). */
#define COMPUTE_CONTEXT_HEADER /* derived name */                                                  \
    "..\\..\\..\\external\\ps4\\include_common\\gnmx/computecontext.h"

/* The message of the context's checks (0x15cbfee). */
#define COMPUTE_CONTEXT_INIT_MESSAGE /* derived name */                                            \
    "In order to use this method, you must call void init(void* dcbBuffer, uint32_t "              \
    "dcbBufferSizeInBytes, void* resourceBufferInGarlic, uint32_t resourceBufferSizeInBytes, "     \
    "void* globalInternalResourceTableAddr)."

/* derived names: the object at 0x5adaa90 holds the copy's compute shader at
 * +0x120 and its resource offsets at +0x130; the rest not traced */
struct Object05adaa90 {
    u8 unknown0[0x120];
    const CsShader013032d0 *copyShader; /* +0x120 */
    u8 unknown128[8];
    u8 offsets130; /* +0x130: the offsets' first byte; its address is handed on */
};

extern Object05adaa90 *D_5adaa90;

void FUN_0132f9a0(Member01302150 *member); /* derived name */

/* derived names: a buffer of `count` 32-bit words at `address` (the first
 * descriptor words, the stride of four bytes, the count, the word format) */
static inline void initAsWords(Buffer013032d0 *buffer, const void *address, u32 count)
{
    const u64 bits = reinterpret_cast<u64>(address);
    buffer->regs[0] = static_cast<u32>(bits);
    buffer->regs[1] = static_cast<u32>(bits >> 32) & 0xfff;
    buffer->regs[3] = 0x20000000;
    buffer->regs[1] = (buffer->regs[1] & ~0x3fff0000u) | (4u << 16);
    buffer->regs[2] = count;
    buffer->regs[3] = (buffer->regs[3] & ~0x7ffffu) | 0x24004;
}

/* derived name: the memory type the copy's buffers take (word 1's bits 12 to
 * 14, word 3's bits 27 to 29) */
static inline void setMemoryTypeGC(Buffer013032d0 *buffer)
{
    buffer->regs[1] = (buffer->regs[1] & ~0x7000u) | 0x7000;
    buffer->regs[3] = (buffer->regs[3] & ~0x38000000u) | 0x18000000;
}

inline void JsComputeContext::setCsShader(const CsShader013032d0 *shader,
                                          const ResourceOffsets013032d0 *offsets)
{
    GNM_ASSERT_MSG(COMPUTE_CONTEXT_HEADER, 122, unknown1c7c, COMPUTE_CONTEXT_INIT_MESSAGE);
    memberA0.setCsShader(shader, offsets);
    unknown1a18 = shader->unknown24 & 3;
}

inline void JsComputeContext::setBuffers(int startSlot, const Buffer013032d0 *buffer)
{
    GNM_ASSERT_MSG(COMPUTE_CONTEXT_HEADER, 179, unknown1c7c, COMPUTE_CONTEXT_INIT_MESSAGE);
    FUN_0132fee0(&memberA0, startSlot, buffer);
}

inline void JsComputeContext::setRwBuffers(int startSlot, const Buffer013032d0 *buffer)
{
    GNM_ASSERT_MSG(COMPUTE_CONTEXT_HEADER, 194, unknown1c7c, COMPUTE_CONTEXT_INIT_MESSAGE);
    FUN_01330010(&memberA0, startSlot, buffer);
}

/* as Dispatch writes it (leaf_01302150.cpp), without its counts */
inline void JsComputeContext::dispatch(u32 groupsX, u32 groupsY, u32 groupsZ)
{
    u32 modifier = 0;
    if (unknown1c7c) {
        FUN_0132f9a0(&memberA0);
        modifier = unknown1a18 << 3;
    }
    if (commands.remaining() >= 9 || commands.reserve(&commands, 9, commands.userData)) {
        if (sceGnmDispatchDirect(commands.cursor, 9, groupsX, groupsY, groupsZ,
                                 (unknown88 & 1) | modifier) == 0)
            commands.cursor += 9;
    }
}

// NONMATCHING: 146/158 aligned single-unit (17 in order), 640 bytes against 659 (round 1126S, one compile).
// The base keeps 14 stores building the descriptors where this keeps one a word (DSE): word 1 hi,
// hi+0x40000, hi|0x47000 and word 3 0x20000000, 0x18024004 for each, i.e. something the optimiser could not
// see through sat after the first words
// and after the stride (word 3's format and memory type are one store); no pointer store and no copy lies between
// them in the base, so the lead is a split block (a check whose report folds away later; no buffer.h string is
// in the executable). Also the dirty flag: `mov dl, [+0x1950]; and dl, 1; or dl, cl` (the bool loaded without
// its range) where this has `or byte [+0x1950], cl`, and `this` in r12 for rbx.
void JsComputeContext::FUN_013032d0(void *destination, const void *source, u32 size)
{
    const u32 words = (size + 3) / 4;
    Buffer013032d0 written;
    initAsWords(&written, destination, words);
    setMemoryTypeGC(&written);
    Buffer013032d0 read;
    initAsWords(&read, source, words);
    setMemoryTypeGC(&read);

    const Object05adaa90 *owner = D_5adaa90;
    setCsShader(owner->copyShader,
                reinterpret_cast<const ResourceOffsets013032d0 *>(&owner->offsets130));
    setBuffers(0, &read);
    setRwBuffers(0, &written);

    if (commands.remaining() >= 7 || commands.reserve(&commands, 7, commands.userData)) {
        u32 *packet = commands.cursor;
        packet[0] = 0xc0055800;
        packet[1] = 0x8c40000;
        packet[2] = 0;
        packet[3] = 0;
        packet[4] = 0;
        packet[5] = 0;
        packet[6] = 0xa;
        commands.cursor += 7;
    }

    dispatch((words + 63) / 64, 1, 1);
}
