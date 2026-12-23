/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_assert.h"
#include "tlg_game_devicememory.h"
#include "tlg_game_object05adaaa8.h"

/* The render device's source file, as the report names it (0x15cc515). */
#define JS_DEVICE_CPP /* derived name */                                                           \
    "D:\\trico\\engine\\anzu\\engine_src\\render\\ps4\\JsDevice.cpp"

namespace sce
{
namespace Gnm
{
/* the name the check spells (0x15cc795), the value it compares with */
static const u32 kGdsAccessibleMemorySizeInBytes = 0xbf00;
} // namespace Gnm
} // namespace sce

/* the label is passed on (AllocateGarlicMemory: `mov ecx, [rbp-0x234]`;
 * AllocateOnionMemory leaves its own in ecx) */
void *FUN_0131e0c0(Gomalloc012fe750 *heap, u64 size, u64 alignment, u32 label); /* derived name */
void FUN_00f1a460(const char *format, ...);                                     /* derived name */
void FUN_012fdf60(Gomalloc012fe750 *heap, int value);                           /* derived name */

/* AllocateGarlicMemory (the report's name for the function, 0x15cc76c;
 * FUN_01305e90): a block of the garlic heap at +0x100b8, tried 200 times; between two tries the device's
 * mutex, which the caller holds, is let go for 50 ms with the flag at
 * +0x10234 set (the first failure reported, "wait for 10 secs"). The
 * allocations counted atomically at +0x10098 either way; when the heap has
 * none at the end, both heaps are dumped as AllocateOnionMemory does and
 * the check fails. */
void *JsDevice::AllocateGarlicMemory(u32 size, u32 alignment, u32 label)
{
    void *p = nullptr;
    for (int retry = 0; retry < 200; ++retry) {
        p = FUN_0131e0c0(unknown100b8, size, alignment, label);
        if (p != nullptr) {
            __sync_fetch_and_add(&m_garlicAllocateCount, 1);
            return p;
        }
        garlicWaiting = true;
        m_mutex.Unlock();
        if (retry == 0)
            FUN_00f1a460("vram allocation failed! wait for 10 secs...\n");
        sceKernelUsleep(50000);
        m_mutex.Lock();
        garlicWaiting = false;
    }
    __sync_fetch_and_add(&m_garlicAllocateCount, 1);
    puts("########## garlic ##########");
    FUN_012fdf60(unknown100b8, 1);
    puts("########## onion ##########");
    FUN_012fdf60(unknown100e8, 1);
    ANZU_ASSERT(JS_DEVICE_CPP, 646, p != nullptr);
    return p;
}

/* AllocateOnionMemory (the report's name for the function): a block of the
 * onion heap at +0x100e8, the allocations counted atomically at +0x100a8;
 * when the heap has none, both heaps are dumped (FUN_012fdf60 with 1, the
 * garlic one at +0x100b8 first, each after its banner) and the check
 * fails. */
void *JsDevice::AllocateOnionMemory(u32 size, u32 alignment, u32 label)
{
    void *p = FUN_0131e0c0(unknown100e8, size, alignment, label);
    __sync_fetch_and_add(&m_onionAllocateCount, 1);
    if (p == nullptr) {
        puts("########## garlic ##########");
        FUN_012fdf60(unknown100b8, 1);
        puts("########## onion ##########");
        FUN_012fdf60(unknown100e8, 1);
    }
    ANZU_ASSERT(JS_DEVICE_CPP, 697, p != nullptr);
    return p;
}

/* AllocateGdsMemory (the report's name, 0x15cc7d1): inlined at both of its
 * calls (0x130ce66, 0x130cf99) */
u32 JsDevice::AllocateGdsMemory(u32 size, u32 alignment)
{
    const u32 offset = (m_currentGdsTop + alignment - 1) & ~(alignment - 1);
    m_currentGdsTop += size;
    ANZU_ASSERT(JS_DEVICE_CPP, 784, m_currentGdsTop < sce::Gnm::kGdsAccessibleMemorySizeInBytes);
    return offset;
}

void deallocateGarlic(void *address)
{
    JsDevice *owner = D_5adaaa8;
    if (address) {
        FUN_0131e2d0(owner->unknown100b8, address);
        __sync_fetch_and_add(&owner->m_garlicDeallocateCount, 1);
    }
}

void deallocateOnion(void *address)
{
    JsDevice *owner = D_5adaaa8;
    if (address) {
        FUN_0131e2d0(owner->unknown100e8, address);
        __sync_fetch_and_add(&owner->m_onionDeallocateCount, 1);
    }
}
