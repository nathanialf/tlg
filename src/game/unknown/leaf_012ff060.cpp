/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_devicememory.h"
#include "tlg_game_jsbuffer.h"

/* the buffer's destructor: its entry at +0x30 handed back to the heap it came
 * from (the Garlic one's member at +0x100b8 and count at +0x100a0, else the
 * Onion one's at +0x100e8 and +0x100b0) and cleared, then the base's
 * destructor, a tail call. The destructor is the class's key function, so
 * this file emits the vtable and the deleting destructor 0x12ff1a0. */
// NONMATCHING: 349 bytes against 316 in a mini with leaf_01306470.cpp, anzu_assert.cpp and the report's handler; the
// deleting destructor FUN_012ff1a0 holds this one as in the base (344 against 324). Left: the base hoists the
// device's and the entry's loads above the usage's test and tests the CPU's read access as a whole word (`mov eax,
// 0x20000; and eax, [rbx+0x18c]`): IsGarlic's answer is one `or` there, a branch each here. The flag read into a local
// before the usage's test gives the same bytes (InstCombine sinks the load back before the phi could fold).
JsBuffer::~JsBuffer()
{
    if (IsGarlic(m_desc))
        deallocateGarlic(entry30);
    else
        deallocateOnion(entry30);
    entry30 = 0;
}

/* JsBuffer.cpp:37 to 69: CreateBuffer's one call inlines it (0x12ff642 to
 * 0x12ffaea); defined `inline` in its caller's file, as the link's single
 * caller credit is not the module's (COOKBOOK 13701) */
inline void JsBuffer::Initialize(const JsBufferDesc *pDesc, const JsSubresourceData *pInitialData)
{
    m_desc = *pDesc;
    // clang-format off: the report spells the condition with these spaces
    if (!(m_desc.MiscFlags & JS_RESOURCE_MISC_NO_INITIAL_DATA))
        ANZU_ASSERT_MSG(JS_BUFFER_CPP, 37, (m_desc.Usage != JS_USAGE_IMMUTABLE ) || ( pInitialData != nullptr ),
                        "immutableバッファは初期化時に値の設定が必要");
    // clang-format on
    const u32 size = (pDesc->ByteWidth + 3) & ~3u;
    void *memory;
    if (IsGarlic(*pDesc)) {
        if (m_desc.MiscFlags & JS_RESOURCE_MISC_EXTERNAL_DMEM) {
            memory = const_cast<void *>(pInitialData->pSysMem);
            ANZU_ASSERT(JS_BUFFER_CPP, 50, size == pInitialData->SysMemSlicePitch);
        } else {
            memory = D_5adaaa8->AllocateGarlicMemory(size, 0x40, 3);
        }
    } else {
        ANZU_ASSERT(JS_BUFFER_CPP, 56, (m_desc.MiscFlags & JS_RESOURCE_MISC_EXTERNAL_DMEM) == 0);
        memory = D_5adaaa8->AllocateOnionMemory(size, 0x20, 3);
    }
    if (pInitialData && pInitialData->pSysMem &&
        !(m_desc.MiscFlags & JS_RESOURCE_MISC_EXTERNAL_DMEM))
        memcpy(memory, pInitialData->pSysMem, pDesc->ByteWidth);
    else if (m_desc.MiscFlags & JS_RESOURCE_MISC_CLEAR)
        memset(memory, 0, pDesc->ByteWidth);
    entry30 = memory;

    if (pDesc->BindFlags & JS_BIND_CONSTANT_BUFFER) {
        // clang-format off: the report spells the condition with these spaces
        ANZU_ASSERT(JS_BUFFER_CPP, 69, ( pDesc->BindFlags & ( JS_BIND_VERTEX_BUFFER | JS_BIND_INDEX_BUFFER | JS_BIND_SHADER_RESOURCE | JS_BIND_STREAM_OUTPUT | JS_BIND_RENDER_TARGET | JS_BIND_DEPTH_STENCIL | JS_BIND_UNORDERED_ACCESS | JS_BIND_PS4_DISPLAY_OUTPUT) ) == 0);
        // clang-format on
        const u64 address = reinterpret_cast<u64>(entry30);
        u32 elements = (pDesc->ByteWidth + 15) / 16;
        descriptor.regs[0] = static_cast<u32>(address);
        descriptor.regs[1] = (static_cast<u32>(address >> 32) & 0xfff) | 0x100000;
        descriptor.regs[3] = 0x20077fac;
        descriptor.regs[2] = elements;
    } else if (pDesc->MiscFlags & JS_RESOURCE_MISC_BUFFER_STRUCTURED) {
        const u64 address = reinterpret_cast<u64>(entry30);
        const u32 stride = pDesc->StructureByteStride;
        u32 elements = pDesc->ByteWidth / stride;
        descriptor.regs[0] = static_cast<u32>(address);
        descriptor.regs[1] =
            (static_cast<u32>(address >> 32) & 0xfff) | ((stride << 16) & 0x3fff0000);
        descriptor.regs[3] = 0x20027204;
        descriptor.regs[2] = elements;
    } else {
        const u64 address = reinterpret_cast<u64>(entry30);
        descriptor.regs[0] = static_cast<u32>(address);
        descriptor.regs[1] = static_cast<u32>(address >> 32) & 0xfff;
        descriptor.regs[3] = 0x2000c004;
        descriptor.regs[2] = pDesc->ByteWidth;
    }
    if (pDesc->BindFlags & JS_BIND_UNORDERED_ACCESS) {
        descriptor.regs[3] = (descriptor.regs[3] & ~0x38000000u) | 0x18000000;
        descriptor.regs[1] = (descriptor.regs[1] & ~0xf000u) | 0x7000;
    }
    if (pDesc->Usage == JS_USAGE_IMMUTABLE) {
        descriptor.regs[3] = (descriptor.regs[3] & ~0x38000000u) | 0x20000000;
        descriptor.regs[1] = descriptor.regs[1] & ~0xf000u;
    }
}

/* the device's CreateBuffer (JsBuffer.cpp:105): under the device's mutex,
 * a new buffer initialised from the description and handed out */
// NONMATCHING: 137/486, 2409 bytes against 2360, in a mini with src/game/anzu_assert.cpp, leaf_00b8a440.cpp and
// func_00b8a480.cpp (the report's handler inlined as the base's). Two of the differences are the module's: the
// constructor loads 0x5adaaa8 again for the buffer serial's `lock xadd` (the base keeps rsi from the count's `lock inc`,
// 0x12ff59f; JsDevice::CreateQuery's note: the global is extern here, MayAlias for BasicAA), and the immutable check
// passes its five arguments to AnzuAssertFailedMessage where the base passes only al = 0 (the link's IPSCCP and
// DeadArgumentElimination over a local function; the module keeps it external). The third is IsGarlic's branch: the
// base computes `MiscFlags & JS_RESOURCE_MISC_EXTERNAL_DMEM` once above both tests (`mov ecx, 0x80000; and ecx,
// [r14+0x190]`, 0x12ff734), then `cmp eax, 3; jl` to the Garlic arm and the CPU's read access as a whole word (`and
// eax, [r13+0xc]; je`); this build tests the flag in each arm and narrows the access test to `test byte [r13+0xe], 2`
// (the destructor's difference too). Lead: the base's IsGarlic answer was an `or i1` (SimplifyCFG's two-entry phi fold)
// whose arms' common load SimplifyCFG hoisted, the or split again by SelectionDAGBuilder; a hoisted local flag (tried)
// moves the load above the immutable check instead. The registers of the device and ppBuffer (r12/r15) follow.
void FUN_012ff2f0(JsDevice *device, const JsBufferDesc *pDesc,
                  const JsSubresourceData *pInitialData, JsUnknown **ppBuffer)
{
    ANZU_ASSERT(JS_BUFFER_CPP, 105, pDesc != nullptr);
    ANZU_ASSERT(JS_BUFFER_CPP, 106, pDesc->ByteWidth > 0);
    device->m_mutex.Lock();
    JsBuffer *buffer = new JsBuffer;
    buffer->Initialize(pDesc, pInitialData);
    *ppBuffer = buffer;
    device->m_mutex.Unlock();
}
