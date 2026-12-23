/* src/include/tlg_game_jscomputecontext.h: the render's compute context
 * (render/ps4/JsComputeContext.cpp, as its reports name the file). The class
 * name is its constructor's report (FUN_012ffc30, "JsComputeContext"); the
 * methods are named by their own reports, the constants and parameters by the
 * reports' conditions. Its vtable is the row _ZTV16JsComputeContext
 * (0x16c3808, config/vtables.derived.base.txt), stored by FUN_012ffc30 and
 * the destructors. The slots written are declared virtual in their order
 * (each with its number from the address point 0x16c3818); the
 * destructor is the key function (leaf_013001f0.cpp). */
#ifndef TLG_GAME_JSCOMPUTECONTEXT_H
#define TLG_GAME_JSCOMPUTECONTEXT_H

#include "tlg_types.h"

#include "tlg_game_buffer013032d0.h"
#include "tlg_game_commandbuffer.h"
#include "tlg_game_jscontext.h"
#include "tlg_game_jsrender.h"
#include "tlg_game_object016c3be0.h"

/* The compute context's source file, as the reports name it (0x15cbea5). */
#define JS_COMPUTE_CONTEXT_CPP /* derived name */                                                  \
    "D:\\trico\\engine\\anzu\\engine_src\\render\\ps4\\JsComputeContext.cpp"

class Object016c3be0;

namespace sce
{
namespace Gnmx
{
/* The Gnmx library's compute queue, as Submit's check names it
 * (0x15cc1f1, "state == sce::Gnmx::ComputeQueue::kSubmitOK"): 0x58 bytes at
 * most in the context (+0x1c80 to +0x1cd8). The fields are traced where
 * FUN_0132a410 reads them: the queue's id at +0x8 (sceGnmDingDong's first
 * argument), the GPU's read offset in words through +0x10, the ring of
 * indirect-buffer packets at +0x18 and its size in words at +0x50. */
class ComputeQueue
{
  public:
    enum SubmissionStatus {                /* derived name; the enumerator is the string's */
                            kSubmitOK = 0, /* `test eax, eax` after the call (0x130305d) */
                            kSubmitFailQueueIsFull = 0x80000001, /* derived name */
    };

    /* derived names: the command buffers given by their addresses and their
     * sizes in bytes, `count` of them, submitted (FUN_0132a410) */
    SubmissionStatus FUN_0132a410(u32 count, void **addresses, u32 *sizes);

  private:
    /* derived name: the four-word INDIRECT_BUFFER packet (0xc0023f02) for
     * the buffer at `address` of `dwords` words, when there is room for it */
    void callBuffer(void *address, u32 dwords)
    {
        if (ring.remaining() < 4 && !ring.reserve(&ring, 4, ring.userData))
            return;
        u32 *packet = ring.cursor;
        const u32 low = static_cast<u32>(reinterpret_cast<u64>(address));
        const u32 high = static_cast<u32>(reinterpret_cast<u64>(address) >> 32);
        packet[0] = 0xc0023f02;
        packet[1] = low;
        packet[2] = high & 0xffff;
        packet[3] = (dwords & 0xfffff) | 0x1800000;
        ring.cursor += 4;
    }

    u8 unknown0[0x8]; /* not traced */
    u32 queue;        /* +0x8 (derived name) */
    u8 unknownc[0x4]; /* not traced */
    /* +0x10 (derived name): volatile: the GPU moves the word on as it reads the ring; its one read
     * keeps its place between the loads of the ring's end and its cursor (0x132a427..0x132a435) */
    const volatile u32 *readOffset;
    CommandBuffer01496a80 ring; /* +0x18 (derived name) */
    u8 unknown40[0x10];         /* not traced */
    u32 ringSize;               /* +0x50 (derived name): in words */
    u8 unknown54[0x4];          /* not traced */
};
} // namespace Gnmx
} // namespace sce

/* derived names: the dimensions AsyncMap tells apart; the check names the
 * first */
enum JsResourceDimension {
    JS_RESOURCE_DIMENSION_UNKNOWN = 0,
    JS_RESOURCE_DIMENSION_BUFFER = 1, /* derived name */
};

/* derived names: the compute shader FUN_013032d0 sets (the object at
 * 0x5adaa90's +0x120): two bits of its byte at +0x24 kept at the context's
 * +0x1a18; the rest not traced. Its resource offsets (the same object's
 * +0x130) are not traced. */
struct CsShader013032d0 {
    u8 unknown0[0x8];
    u32 registers[7]; /* +0x8: handed to sceGnmSetCsShaderWithModifier (FUN_0132f9a0) */
    u8 unknown24;     /* +0x24 */
};

/* derived names: a shader's resource offsets (the object at 0x5adaa90's +0x130), as
 * FUN_0132f9a0 reads them: the dwords of the member's table the shader takes, the user-data
 * registers of its tables (0xff where the shader has none) and where four of the tables
 * start in the copy, in dwords; then, per slot, where a read-only and a read-write
 * resource goes: 0xffff for a slot the shader does not take, else bits 0 to 13 a dword of
 * the member's table or, with bit 15 set, a user-data register (FUN_0132fee0,
 * FUN_01330010). The rest is not traced. */
struct ResourceOffsets013032d0 {
    u16 dwords; /* +0x0 */
    u8 unknown2[5];
    u8 register7; /* +0x7: the copy itself */
    u8 register8; /* +0x8: the copy from offset16 */
    u8 register9; /* +0x9: the copy from offset1a */
    u8 registerA; /* +0xa: the copy from offset1c */
    u8 registerB; /* +0xb: the copy from offset1e */
    u8 registerC; /* +0xc: the member's pointer at +0x78 */
    u8 registerD; /* +0xd: the member's word at +0x18a0 */
    u8 registerE; /* +0xe: the member's word at +0x18a4 */
    u8 unknownf[7];
    u16 offset16; /* +0x16 */
    u8 unknown18[2];
    u16 offset1a; /* +0x1a */
    u16 offset1c; /* +0x1c */
    u16 offset1e; /* +0x1e */
    u8 unknown20[2];
    u16 resources[128];  /* +0x22 */
    u16 rwResources[16]; /* +0x122: as many as the slots of slot 9's views */
};

/* derived names: the ring of four entries the reset steps to (its count at
 * +0x80, the index at +0x84; the current entry's pointers at +0x20 to
 * +0x30) and the command buffer at +0x90 it writes into (FUN_01302bb0) */
struct Member01302150 { /* derived name */
    /* +0x0: asked for a new block when the current one is too small for the dwords wanted
     * (FUN_0132f9a0): given the member, the dwords, where to put the block's dwords and
     * the pointer at +0x8; it answers the block or null */
    void *(*moreSpace)(Member01302150 *member, u32 dwords, u32 *got, void *userData);
    void *moreSpaceData; /* +0x8 */
    u8 unknown10[0x10];
    u32 *unknown20;    /* +0x20: the current block's next free dword (FUN_0132f9a0) */
    u32 *unknown28;    /* +0x28: the current block */
    u32 *unknown30;    /* +0x30: the current block's end */
    u32 *entries38[4]; /* +0x38 */
    u32 *entries58[4]; /* +0x58 */
    void *unknown78;   /* +0x78: the pointer the register C takes (FUN_0132f9a0) */
    int entryCount;    /* +0x80 */
    int entryIndex;    /* +0x84 */
    u8 unknown88; /* +0x88: bit 0: a seven-dword packet 0xc0051000 follows the shader's (FUN_0132f9a0) */
    u8 unknown89[7];
    CommandBuffer01496a80 *commands; /* +0x90 */
    u32 table98[(0x1898 - 0x98) /
                4]; /* +0x98: copied into the block for the shader set (FUN_0132f9a0) */
    const CsShader013032d0 *shader1898; /* +0x1898: the shader set (derived name) */
    u32 unknown18a0;                    /* +0x18a0: the register D's word */
    u32 unknown18a4;                    /* +0x18a4: the register E's word */
    /* +0x18a8: the shader's resource offsets, read by FUN_0132fee0 (derived name) */
    const ResourceOffsets013032d0 *offsets18a8;
    u8 shaderDirty18b0;              /* +0x18b0: bit 0: another shader was set (derived name) */
    u8 unknown18b1;                  /* +0x18b1: bit 0: a shader was set */
    u8 unknown18b2[0x1978 - 0x18b2]; /* not traced */

    /* derived name: the dwords wanted off the current block, from a new block when it is
     * too small; null when there is none (FUN_0132f9a0). The out value is declared at the
     * top: its lifetime then ends where every path meets and the two null answers reach
     * that point by themselves (`xor r14d, r14d` before each test, 0x132fab3, 0x132fad0). */
    void *takeSpace(u16 dwords)
    {
        u32 got;
        void *space = unknown20;
        if (dwords > static_cast<u32>(unknown30 - unknown20)) {
            got = 0;
            if (!moreSpace)
                return 0;
            void *block = moreSpace(this, dwords, &got, moreSpaceData);
            if (!block)
                return 0;
            unknown28 = static_cast<u32 *>(block);
            unknown20 = static_cast<u32 *>(block);
            unknown30 = static_cast<u32 *>(block) + got;
            space = block;
        }
        unknown20 += dwords;
        return space;
    }

    /* derived name: a shader and its resource offsets set, marked dirty when
     * it is another; of the mark only bit 0 is kept, the bit FUN_0132f9a0
     * tests (FUN_013032d0, 0x13033ad to 0x13033dd: `and dl, 1; or dl, cl`) */
    void setCsShader(const CsShader013032d0 *shader, const ResourceOffsets013032d0 *offsets)
    {
        unknown18b1 = true;
        shaderDirty18b0 = (shaderDirty18b0 & 1) | (shader1898 != shader);
        offsets18a8 = offsets;
        shader1898 = shader;
    }
};

/* derived names: a buffer of 32-bit words over `bytes` at `address`, and the
 * memory type of a buffer the GPU writes (buffer_descriptor.cpp) */
void initAsWords(Buffer013032d0 *buffer, const void *address, u32 bytes);
void setMemoryTypeGC(Buffer013032d0 *buffer);

/* derived names: the start slot and one buffer given to the member as read
 * (FUN_0132fee0) and as read-write (FUN_01330010) resources; the count is
 * not an argument (one at every call) */
void FUN_0132fee0(Member01302150 *member, int startSlot, const void *buffer);
void FUN_01330010(Member01302150 *member, int startSlot, const void *buffer);

class JsComputeContext : public JsContext
{
  public:
    /* slots 0 and 1 (0x13001f0, 0x13002e0; the deleting one inlines it) */
    virtual ~JsComputeContext();

    /* slot 3 (0x1302bb0): the command buffer started again from its start,
     * the state cleared and the default compute state written */
    virtual void Reset(); /* derived name */
    /* slot 4 (0x1303c60): the query's slot 3 called with the context */
    virtual void Begin(Object01499f30 *pAsync); /* derived name */
    /* slot 5 (0x16c3840) */
    virtual void CSSetConstantBuffers(u32 StartSlot, u32 NumBuffers,
                                      JsBuffer *const *ppConstantBuffers);
    /* slot 6 (0x16c3848) */
    virtual void CSSetSamplers(u32 StartSlot, u32 NumSamplers, JsSamplerState *const *ppSamplers);
    /* slot 7 (0x13007d0): only the shader is stored */
    virtual void setComputeShader(JsComputeShader *shader, void *const *instances,
                                  u32 instanceCount); /* derived names */
    /* slot 8 (0x16c3858) */
    virtual void CSSetShaderResources(u32 StartSlot, u32 NumViews,
                                      JsShaderResourceView *const *ppShaderResourceViews);
    /* slot 9 (0x16c3860) */
    virtual void CSSetUnorderedAccessViews(u32 StartSlot, u32 NumUAVs,
                                           JsUnorderedAccessView *const *ppUnorderedAccessViews,
                                           const u32 *pUAVInitialCounts);
    /* slot 10 (0x1301c00): a dispatch of the groups, then a label in the
     * command buffer the GPU signals after it and waits on (leaf_01301c00.cpp) */
    virtual void DispatchAndWait(u32 groupsX, u32 groupsY, u32 groupsZ); /* derived name */
    /* slot 11 (0x1302150): a dispatch of the groups, counted */
    virtual void Dispatch(u32 groupsX, u32 groupsY, u32 groupsZ); /* derived name */
    /* slot 12 (0x1303c80): the query's slot 4 */
    virtual void End(Object01499f30 *pAsync); /* derived name */
    /* slot 13 (0x1303ca0): the query's slot 5, -2 without one */
    virtual int GetData(Object01499f30 *pAsync, void *pData, u32 DataSize,
                        u32 GetDataFlags); /* derived name */
    /* slot 14 (0x1af750, folded with other empty functions) */
    virtual void setPredication(Object016c3b40 *pPredicate, bool PredicateValue); /* derived name */
    /* slot 15 (0x1301f00): a label of eight bytes set to 0x11, the
     * end-of-shader event that writes 0x10 to it, a wait for it and the
     * WRITE_DATA of 0x10 (as DispatchAndWait ends; leaf_01301f00.cpp) */
    virtual void waitForCompute(); /* derived name */
    /* slot 16 (0x1302210): FUN_01302220 with the buffer and the view, the
     * offset not read (JsDeviceContext's slot 16 is the same method) */
    virtual void CopyStructureCount(JsBuffer *pDstBuffer, u32 DstAlignedByteOffset,
                                    JsUnorderedAccessView *pSrcView); /* derived name */
    /* slot 17 (0x13026f0): FUN_01302700 (AsyncCopyResource) with its two resources */
    virtual void CopyResource(Object016c3be0 *pDstResource, Object016c3be0 *pSrcResource);
    /* slots 18 and 19 (0x13025c0, 0x13024a0): a subresource mapped as
     * AsyncMap maps it (leaf_013025c0.cpp, leaf_013024a0.cpp) */
    virtual int slot18(Object016c3be0 *resource, u32 subresource, u32 mapType, u32 mapFlags,
                       JsMappedSubresource *mapped); /* derived name */
    virtual int Map(Object016c3be0 *resource, u32 subresource, u32 mapType, u32 mapFlags, u32 size,
                    JsMappedSubresource *mapped);
    /* slot 20 (0x1303cc0): every shader resource unbound */
    virtual void clearShaderResources(); /* derived name */
    /* slot 21 (0x1303a20): a label in the command buffer (leaf_01303a20.cpp) */
    virtual u64 *writeEndOfPipeLabel(); /* derived name */
    /* slot 22 (0x1303b30): a seven-word packet (leaf_01303b30.cpp) */
    virtual void slot22(u64 value); /* derived name */
    /* slot 23 (0x1303bd0): the packet setting register 0x215 */
    virtual void setRegister215(u32 low, u32 middle, u32 high); /* derived name */
    /* slot 24 (0x42d0, folded: false) */
    virtual bool slot24(); /* derived name */
    /* slot 25 (0x13026e0): empty */
    virtual void slot25(Object016c3be0 *resource, u32 subresource); /* derived name */
    /* slot 26 (0x1303570), named by its checks; the box and the pitches are
     * not read */
    virtual void UpdateSubresource(Object016c3be0 *pDstResource, u32 DstSubresource,
                                   const void *pDstBox, const void *pSrcData, u32 SrcRowPitch,
                                   u32 SrcDepthPitch);
    /* slot 27 (0x1496920): room for data in the command buffer behind a NOP
     * packet, aligned to 1 << alignment bytes; null when there is none */
    virtual u64 allocateVolatile(u32 sizeInBytes, u32 alignment); /* derived name */
    /* slot 28 (0x1303ce0): a seven-word packet carrying the label's address */
    virtual void writeEvent(void *label); /* derived name */
    /* slot 29 (0x16c3900): occlusion queries are not supported here; the
     * check fails unconditionally (JsComputeContext.cpp:754) */
    virtual void BeginOcclusion(void *block);
    /* slot 30 (0x16c3908): likewise (JsComputeContext.cpp:761) */
    virtual void EndOcclusion(void *block);
    /* slots 31 and 32 (0x1af750, folded with other empty functions) */
    virtual void slot31(bool flag, void *block); /* derived name */
    virtual void slot32();                       /* derived name */
    /* slot 33 (0x1496a00): a push marker */
    virtual void PushMarker(const char *marker); /* derived name */
    /* slot 34 (0x1496a80): the marker closed */
    virtual void PopMarker(); /* derived name */
    /* slots 35 and 36 (0x1496ad0, 0x1496ae0) */
    virtual void setUnknown130d0(Target01499f10 *value); /* derived name: at +0x2318 here */
    virtual Target01499f10 *getUnknown130d0() const;     /* derived name */

    /* a GPU label yielded on until it reads 0x10 (called directly) */
    static void StallUntilSignaled(volatile u64 *handle);
    /* a resource's memory and pitches (called directly) */
    static void AsyncMap(Object016c3be0 *resource, JsMappedSubresource *mapped);
    /* the command buffer since the last submission submitted to the compute
     * queue, closed by a label the GPU sets to 1 after the work, waits on,
     * then writes 0x10 to (its report names it; called directly) */
    void Submit(volatile u64 *handle);
    /* the source's bytes copied into the destination by DMA packets of at
     * most 0x1ffffc bytes, a label set to 1 in the command buffer and
     * cleared by the GPU after them; both take the context's stamp
     * (leaf_01302700.cpp; also called directly). Its checks name it
     * AsyncCopyResource; FUN_01302700 until it is matched (docs/MATCH.md step 6) */
    void FUN_01302700(Object016c3be0 *pDstResource, Object016c3be0 *pSrcResource);
    /* the buffer stamped, then the view's count written to the buffer's
     * base address: the view's own initial count (0 for none) when it has
     * no slot, the slot's initial count when bound with one, else by a
     * copy packet from the counts at +0x22f8 with a label in the command
     * buffer set to 1 and cleared by the GPU after it (leaf_01302220.cpp;
     * CopyStructureCount's work); FUN_01302220 until it is named */
    void FUN_01302220(JsBuffer *pDstBuffer, JsUnorderedAccessView *pSrcView);
    /* the source's words copied to the destination by the compute shader the
     * object at 0x5adaa90 holds: the two buffers bound, an ACQUIRE_MEM, then
     * a dispatch of a group per 64 words (leaf_013032d0.cpp; called
     * directly) */
    void FUN_013032d0(void *destination, const void *source, u32 size); /* derived name */

  private:
    /* the graphics library's context inlines FUN_013032d0 expands, named by
     * their reports (gnmx/computecontext.h, 0x15cbfa7; leaf_013032d0.cpp) */
    inline void setCsShader(const CsShader013032d0 *shader, const ResourceOffsets013032d0 *offsets);
    inline void setBuffers(int startSlot, const Buffer013032d0 *buffer);
    inline void setRwBuffers(int startSlot, const Buffer013032d0 *buffer);
    inline void dispatch(u32 groupsX, u32 groupsY, u32 groupsZ); /* derived name */

    u64 unknown40; /* +0x40 */
    u32 unknown48; /* +0x48: 1 after the reset */
    u8 unknown4c[0x60 - 0x4c];
    CommandBuffer01496a80 commands; /* +0x60 (derived name) */
    u32 unknown88;                  /* +0x88: bit 0 in the dispatch's modifier */
    u8 unknown8c[0x98 - 0x8c];
    u32 commandDwords; /* +0x98: the words of the command buffer (derived name) */
    u8 unknown9c[4];
    Member01302150 memberA0; /* +0xa0: handed to FUN_0132f9a0 */
    u8 unknown1a18;          /* +0x1a18 */
    u8 unknown1a19[0x1bd8 - 0x1a19];
    u32 *unknown1bd8;      /* +0x1bd8 */
    u32 *commandLimit;     /* +0x1be0: the end the buffer is never set past (derived name) */
    u64 unknown1be8;       /* +0x1be8 */
    u64 unknown1bf0;       /* +0x1bf0 */
    void *unknown1bf8[16]; /* +0x1bf8 */
    u32 unknown1c78;       /* +0x1c78 */
    bool unknown1c7c;      /* +0x1c7c */
    u8 unknown1c7d[0x1c80 - 0x1c7d];
    sce::Gnmx::ComputeQueue computeQueue; /* +0x1c80 (derived name) */
    /* derived names: entries the destructor hands back, +0x1ce8 and
     * +0x1cf8 to the list at +0x100e8, the others to the one at +0x100b8 */
    void *entry1cd8;   /* +0x1cd8 */
    u32 *commandStart; /* +0x1ce0: the start of the last reset (derived name) */
    void *entry1ce8;   /* +0x1ce8 */
    u8 unknown1cf0[8];
    void *entry1cf8;              /* +0x1cf8 */
    void *entry1d00;              /* +0x1d00 */
    void *entry1d08;              /* +0x1d08 */
    JsComputeShader *unknown1d10; /* +0x1d10: stored by slot 7 */
    /* derived names, each array from the method that fills it */
    JsShaderResourceView
        *m_shaderResources[JS_COMMONSHADER_INPUT_RESOURCE_SLOT_COUNT];           /* +0x1d18 */
    JsUnorderedAccessView *m_unorderedAccessViews[JS_PS_CS_UAV_REGISTER_COUNT];  /* +0x2118 */
    u32 m_initialCounts[JS_PS_CS_UAV_REGISTER_COUNT];                            /* +0x2158 */
    JsSamplerState *m_samplers[JS_COMMONSHADER_SAMPLER_SLOT_COUNT];              /* +0x2178 */
    JsBuffer *m_constantBuffers[JS_COMMONSHADER_CONSTANT_BUFFER_API_SLOT_COUNT]; /* +0x21f8 */
    u8 unknown2270[0x2278 - 0x2270];
    u64 unknown2278[16]; /* +0x2278 */
    u32 counterBase;     /* +0x22f8: the address of the views' counts (derived name) */
    u32 unknown22fc;     /* +0x22fc: the stamp AsyncCopyResource gives both resources */
    u8 unknown2300[0x2310 - 0x2300];
    /* +0x2310: the constructor's flag; UpdateSubresource takes a constant
     * buffer's memory from the device's volatile memory when it is set, from
     * the command buffer when not (derived name) */
    bool useVolatileMemory;
    u8 unknown2311[0x2318 - 0x2311];
    Target01499f10 *unknown2318; /* +0x2318: stored by slot 35, returned by slot 36 */
};

#endif
