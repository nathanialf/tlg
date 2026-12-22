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

// NONMATCHING: 649 bytes against 659 (round 2162F, a mini with buffer_descriptor.cpp, command_buffer.cpp,
// leaf_012fd390.cpp and leaf_00d6fa40.cpp): all 14 stores of the two descriptors are the base's. Left there:
// the count in ecx for r14d, and the registers that follow. The base's count is one value with its reload
// (0x13034b5): where the packet's room is refused (`je`, 0x130348d) it is taken as known, so the calls before
// it do not write the descriptor, i.e. the link had FUN_01330010's body (its buffer read only, not captured).
// With a body of one buffer and no loop in the mini both setters go in line (968 bytes); the base's keep a loop
// tested at the top over a count of one, the graphics library's question for the whole region (round 2160F).
void JsComputeContext::FUN_013032d0(void *destination, const void *source, u32 size)
{
    Buffer013032d0 written;
    initAsWords(&written, destination, size + 3);
    setMemoryTypeGC(&written);
    Buffer013032d0 read;
    initAsWords(&read, source, size + 3);
    setMemoryTypeGC(&read);

    const Object05adaa90 *owner = D_5adaa90;
    setCsShader(owner->copyShader,
                reinterpret_cast<const ResourceOffsets013032d0 *>(&owner->offsets130));
    setBuffers(0, &read);
    setRwBuffers(0, &written);

    commands.acquireMemZeroed(0x8c40000);

    dispatch((written.regs[2] + 63) / 64, 1, 1);
}
