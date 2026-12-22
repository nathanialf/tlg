/* src/include/tlg_game_object016c3be0.h: the class whose vtable is at
 * 0x16c3be0, over Object0130acb0, whose entries go back to the object at
 * 0x5adaaa8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C3BE0_H
#define TLG_GAME_OBJECT016C3BE0_H

#include "tlg_types.h"
#include "tlg_game_gnm.h"
#include "tlg_game_object05adaaa8.h"
#include "tlg_game_object0130acb0.h"

void FUN_0131e2d0(Gomalloc012fe750 *target, void *entry); /* derived name */

/* an entry handed back to the object 0x5adaaa8 points at, nothing done for
 * none: FUN_0131e2d0 with its member at +0x100b8, then its count at
 * +0x100a0 incremented (as leaf_0131e770.cpp's) */
inline void returnEntry(void *entry) /* derived name */
{
    if (entry) {
        JsDevice *owner = D_5adaaa8;
        FUN_0131e2d0(owner->unknown100b8, entry);
        __sync_fetch_and_add(&owner->m_garlicDeallocateCount, 1);
    }
}

/* derived name: the same for the list at +0x100e8, its count at +0x100b0
 * (as leaf_013224a0.cpp's; JsDeviceContext's destructor) */
inline void returnEntryE8(void *entry) /* derived name */
{
    if (entry) {
        JsDevice *owner = D_5adaaa8;
        FUN_0131e2d0(owner->unknown100e8, entry);
        __sync_fetch_and_add(&owner->m_onionDeallocateCount, 1);
    }
}

/* derived names: the class whose vtable is at 0x16c3be0
 * (config/vtables.derived.base.txt; built by FUN_012ff2f0 and others). Its
 * complete destructor (0x131fdb0, the row named Object0131fdb0's) hands
 * back the four entries at +0x30, +0x40, +0x48 and +0x58 unless its state
 * at +0x124 is 1 or 3 (`or eax, 2; cmp eax, 3; je`), then runs the base's.
 * The classes over it (leaf_01324580.cpp) hand them back themselves. The
 * other fields are not traced. */
struct Object01499f70;

class Object016c3be0 : public Object0130acb0 /* derived name */
{
  public:
    /* derived name: the constructor CreateBuffer inlines (0x12ff5c8 to
     * 0x12ff638): the base's (the kind passed on), the dimension 0, the
     * entries and the words from +0x12c to +0x148 cleared (two pairs of
     * overlapping stores), the scale 1.0, then the device's buffer serial
     * taken (`lock xadd`) */
    explicit Object016c3be0(u32 kind) : Object0130acb0(kind)
    {
        state124 = 0;
        unknown14c = 0;
        clearWord150 = 0;
        unknown154 = 0;
        entry30 = nullptr;
        unknown38 = 0;
        entry40 = nullptr;
        entry48 = nullptr;
        unknown50 = 0;
        entry58 = nullptr;
        unknown12c = 0;
        unknown130 = 0;
        unknown134 = 0;
        entry138 = nullptr;
        unknown140 = 0;
        unknown148 = false;
        unknown158 = 1.0f;
        unknown170 = 0;
        serial = __sync_fetch_and_add(&D_5adaaa8->bufferSerial, 1);
    }

    virtual ~Object016c3be0();

    /* the resource's render target for a mip level and a run of slices, by
     * value (0x131fea0; FUN_0131f630 calls it out of line at all six sites,
     * the one with level 0 too; leaf_0131fea0.cpp until its home is known) */
    RenderTarget0149a070 FUN_0131fea0(u32 mipSlice, u32 firstSlice, u32 sliceCount) const;

  protected:
    /* the context's slot 16 reads the descriptor; AsyncMap reads the
     * descriptors and the dimension */
    friend class JsDeviceContext;
    friend class JsComputeContext;
    /* a render target view reads the target, the clear word and the
     * serial (tlg_game_object01499f70.h) */
    friend void FUN_0131f630(Object01499f70 *view);
    friend long FUN_01499f70(Object01499f70 *self);

    void *entry30; /* +0x30: the memory of a texture (AsyncMap adds the surface's offset) */
    u64 unknown38; /* +0x38 */
    void *entry40; /* +0x40 */
    void *entry48; /* +0x48 */
    u64 unknown50; /* +0x50 */
    void *entry58; /* +0x58 */
    /* +0x60: the buffer's descriptor; its first word the base address's low
     * 32 bits, bits 0 to 11 of the second the high ones, the stride in bits
     * 16 to 29, then the element count (JsDeviceContext's slot 16,
     * AsyncMap, FUN_01314290) */
    u32 descriptor[4]; /* derived name */

    /* the base address the descriptor holds (derived name; FUN_01302220
     * reads it again at each use, 0x130227b, 0x1302292 and 0x130236d) */
    u64 baseAddress() const
    {
        return (static_cast<u64>(descriptor[1]) & 0xfff) << 32 | descriptor[0];
    }

    /* +0x70: a texture's descriptor, passed to the surface queries
     * FUN_001ae8e0 and FUN_001ada10 by AsyncMap and to the address getters
     * FUN_012fcd90 and FUN_012fceb0 by FUN_0131fea0 */
    Texture01499fa0 textureRegs70;
    u8 unknown90[0x20];
    /* +0xb0: a texture's render target, read whole by FUN_0131fea0 and
     * copied by FUN_0131f630 for a multisampled view */
    RenderTarget0149a070 target;
    u8 unknownf0[0x124 - 0xf0];
    /* +0x124: the resource's dimension (AsyncMap's check names the
     * unknown one: `dim != JS_RESOURCE_DIMENSION_UNKNOWN`) */
    int state124;
    u8 unknown128[0x4];
    u32 unknown12c; /* +0x12c */
    u32 unknown130; /* +0x130 */
    u32 unknown134; /* +0x134 */
    /* +0x138: an entry Object016c3c30's destructor hands back */
    void *entry138;
    u64 unknown140;  /* +0x140 */
    bool unknown148; /* +0x148 */
    u32 unknown14c;  /* +0x14c */
    /* +0x150: the word a render target view puts in both clear words
     * (FUN_0131f630, `mov eax, [rsi+0x150]` at 0x131f655) */
    u32 clearWord150;
    u32 unknown154;   /* +0x154 */
    float unknown158; /* +0x158: 1.0 when made */
    u8 unknown15c[0x4];
    /* +0x160: the device's serial when the memory was last replaced (the
     * buffer's UpdateSubresource); a view over the resource is made again
     * when its own differs (FUN_01499f70, read for any dimension) */
    long serial;
    u8 unknown168[0x8];
    u64 unknown170; /* +0x170 */
};

#endif
