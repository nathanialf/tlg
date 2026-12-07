/* src/include/tlg_game_jsdevicecontext.h: the render's device context
 * (render/ps4/JsDeviceContext.cpp). The class name is its constructor's report
 * (FUN_0130c660, "JsDeviceContext"); the methods written here are the
 * vtable's slots 5 to 9 (the row _ZTV15JsDeviceContext, 0x16c39b8,
 * config/vtables.derived.base.txt; stored by FUN_0130c660 and the
 * destructor 0x130dea0), defined in JsDeviceContextInline.h as their reports
 * name it. The destructor (leaf_0130dea0.cpp) runs Object0130acb0's.
 * DrawContext01314290 (tlg_game_drawcontext.h) holds the draws whose reports
 * name JsDeviceContext.cpp; whether it is this class is not traced. */
#ifndef TLG_GAME_JSDEVICECONTEXT_H
#define TLG_GAME_JSDEVICECONTEXT_H

#include "tlg_libc.h"
#include "tlg_types.h"

#include "tlg_game_assert.h"
#include "tlg_game_commandbuffer.h"
#include "tlg_game_jsrender.h"
#include "tlg_game_member01313f00.h"
#include "tlg_game_object0130acb0.h"
#include "tlg_game_shared.h"

/* The inline header's path as JsDeviceContext.cpp includes it (0x15cc949),
 * its checks' __FILE__; a unit that includes it by another path defines
 * its own first (0xdf4890's "dev/../ps4/", leaf_00df4890.cpp). */
#ifndef JS_DEVICE_CONTEXT_INLINE_H
#define JS_DEVICE_CONTEXT_INLINE_H /* derived name */                                              \
    "D:\\trico\\engine\\anzu\\engine_src\\render\\ps4/JsDeviceContextInline.h"
#endif

/* derived name: the direct memory the destructor releases (0x20000 bytes
 * from this offset), then sets to 0 */
extern long D_5adaae0;

/* derived names: the targets slots 4, 12 and 13 forward to (their own
 * slots 3, 4 and 5), the pointers slots 7 and 35 store */
class Object016c3be0;
class Target01319850;
class Target01319870;
class Target01319890;
struct Target01499350;
struct Target01499f10;

class JsDeviceContext;

/* derived name: the member's compute state written before a dispatch
 * (slots 10 and 11) */
void FUN_0132eb10(Member01313f00 *member);

/* derived names: the compute shader slot 7 stores at +0x4670 (the check of
 * PrepareDispatch names the member m_pCurrentComputeShader, 0x15ccfd6):
 * the shader resource slots it reads in a 128-bit mask at +0xf0, the
 * unordered access slots in a 32-bit mask at +0x100, its code at +0x120;
 * the rest not traced */
struct Target01499350 {
    u8 unknown0[0x2c];
    u32 unknown2c;       /* +0x2c: the context's +0x47ac, stored before a dispatch */
    Usage0131cdb0 usage; /* +0x30 */
    u8 unknowne4[0xf0 - 0xe4];
    unsigned __int128 resourceSlots; /* +0xf0 */
    u32 uavSlots;                    /* +0x100 */
    u8 unknown104[0x120 - 0x104];
    const CsShader0132bd70 *shader; /* +0x120 */
};

/* derived names: a viewport as the context keeps it (+0x44ec, 24 bytes
 * each, sixteen up to the changed byte at +0x466c): FUN_00bb4080 sets
 * one of (0, 0, width, height, 0, 1) */
struct JsViewport { /* derived name */
    float x;
    float y;
    float width;
    float height;
    float minDepth;
    float maxDepth;
};

/* derived names: the shader stages the context keeps bindings for, six,
 * compute the last: slots 5, 6 and 8 fill stage 5's (+0x500, +0x2000,
 * +0x1980), the draws bind their textures in stage 1 (+0x980, FUN_00e5ab20)
 * and FUN_00bb42e0 one constant buffer in stages 0 and 1 (+0x290, +0x310);
 * which stages 0 to 4 are is not traced */
enum {
    JS_SHADER_STAGE_CS = 5,
    JS_SHADER_STAGE_COUNT = 6,
};

/* derived name: the constant buffers a stage keeps, one more than the API
 * binds (each stage 0x80 bytes: FUN_00bb42e0's +0x290 and +0x310 are slot 2
 * of stages 0 and 1, slot 5's +0x500 slot 0 of stage 5) */
enum { JS_CONSTANT_BUFFER_STAGE_SLOT_COUNT = 16 };

/* derived names: the interface the render's contexts share, slots 3 to 36
 * of their vtables (JsDeviceContext's 0x16c39b8 and JsComputeContext's
 * 0x16c3808 have the same 37 slots: slot 23 sets the register 0x215 in both,
 * 16 is CopyStructureCount, 26 UpdateSubresource, 33 and 34 the markers, 35
 * and 36 a pointer's setter and getter). No type information names it and
 * no constructor of it is left in the executable. Its slots are called
 * through it where the caller holds the base: FUN_00b89d00 maps (19) and
 * unmaps (25) a resource, the constant buffers of FUN_00bb42e0,
 * FUN_00df3670, FUN_00df21c0 and FUN_00df4890 update theirs (26). The
 * parameters are the device context's. */
class JsContext : public Object0130acb0 /* derived name */
{
  public:
    virtual void slot3() = 0;                       /* derived name */
    virtual void Begin(Target01319850 *target) = 0; /* derived name */
    virtual void SetConstantBuffers(u32 StartSlot, u32 NumBuffers,
                                    JsBuffer *const *ppConstantBuffers) = 0;
    virtual void SetSamplers(u32 StartSlot, u32 NumSamplers, JsSamplerState *const *ppSamplers) = 0;
    virtual void setUnknown4670(Target01499350 *value) = 0; /* derived name */
    virtual void SetShaderResources(u32 StartSlot, u32 NumViews,
                                    JsShaderResourceView *const *ppShaderResourceViews) = 0;
    virtual void CSSetUnorderedAccessViews(u32 StartSlot, u32 NumUAVs,
                                           JsUnorderedAccessView *const *ppUnorderedAccessViews,
                                           const u32 *pUAVInitialCounts) = 0;
    virtual void dispatchAndWait(u32 groupsX, u32 groupsY, u32 groupsZ) = 0; /* derived name */
    virtual void dispatch(u32 groupsX, u32 groupsY, u32 groupsZ) = 0;        /* derived name */
    virtual void End(Target01319870 *target) = 0;                            /* derived name */
    virtual int GetData(Target01319890 *target, void *first, void *second,
                        void *third) = 0;               /* derived name */
    virtual void slot14(void *target, bool enable) = 0; /* derived name */
    virtual void waitForCompute() = 0;                  /* derived name */
    virtual void CopyStructureCount(JsBuffer *pDstBuffer, u32 DstAlignedByteOffset,
                                    JsUnorderedAccessView *pSrcView) = 0; /* derived name */
    virtual void CopyResource(Object016c3be0 *pDstResource, Object016c3be0 *pSrcResource) = 0;
    virtual void slot18(void *a, void *b, void *c, void *d, void *f) = 0; /* derived name */
    /* a subresource mapped: FUN_00b89d00 passes the type 4, its flag, the
     * bytes it writes and where the mapping goes */
    virtual int slot19(Object016c3be0 *resource, u32 subresource, u32 mapType, u32 mapFlags,
                       u32 size, void *mapped) = 0;                 /* derived name */
    virtual void clearShaderResources() = 0;                        /* derived name */
    virtual u64 *writeEndOfPipeLabel() = 0;                         /* derived name */
    virtual void slot22(u64 value) = 0;                             /* derived name */
    virtual void setRegister215(u32 low, u32 middle, u32 high) = 0; /* derived name */
    virtual bool slot24() = 0;                                      /* derived name */
    /* the mapped subresource let go (FUN_00b89d00 after its copy) */
    virtual void slot25(Object016c3be0 *resource, u32 subresource) = 0; /* derived name */
    virtual void UpdateSubresource(Object016c3be0 *pDstResource, u32 DstSubresource,
                                   const void *pDstBox, const void *pSrcData, u32 SrcRowPitch,
                                   u32 SrcDepthPitch) = 0;
    virtual u64 allocateVolatile(u32 size, unsigned alignment) = 0; /* derived name */
    virtual void writeEvent(u64 address) = 0;                       /* derived name */
    virtual void slot29(u64 *counters) = 0;                         /* derived name */
    virtual void slot30(u64 *counters) = 0;                         /* derived name */
    virtual void slot31(u32 first, u64 second) = 0;                 /* derived name */
    virtual void slot32() = 0;                                      /* derived name */
    virtual void PushMarker(const char *marker) = 0;                /* derived name */
    virtual void PopMarker() = 0;                                   /* derived name */
    virtual void setUnknown130d0(Target01499f10 *value) = 0;        /* derived name */
    virtual Target01499f10 *getUnknown130d0() const = 0;            /* derived name */
};

/* final: its slots are called directly (FUN_0131b190 at 0x131b19f, FUN_00df3550 at 0xdf35c5) */
class JsDeviceContext final : public JsContext
{
  public:
    /* slots 0 and 1 (0x130dea0, 0x130e020) */
    virtual ~JsDeviceContext();

    /* slot 3 (0x1af750, folded with other empty functions) */
    void slot3(); /* derived name */
    /* slot 4 (0x1319850): the target's slot 3 called with the context, a
     * null target skipped (leaf_01319850.cpp) */
    void Begin(Target01319850 *target); /* derived name */
    /* slot 5 (0x16c39f0) */
    void SetConstantBuffers(u32 StartSlot, u32 NumBuffers, JsBuffer *const *ppConstantBuffers);
    /* slot 6 (0x16c39f8) */
    void SetSamplers(u32 StartSlot, u32 NumSamplers, JsSamplerState *const *ppSamplers);
    /* slot 7 (0x1499350) */
    void setUnknown4670(Target01499350 *value); /* derived name */
    /* slot 8 (0x16c3a08) */
    void SetShaderResources(u32 StartSlot, u32 NumViews,
                            JsShaderResourceView *const *ppShaderResourceViews);
    /* slot 9 (0x16c3a10) */
    void CSSetUnorderedAccessViews(u32 StartSlot, u32 NumUAVs,
                                   JsUnorderedAccessView *const *ppUnorderedAccessViews,
                                   const u32 *pUAVInitialCounts);
    /* slot 10 (0x1313790): slot 11's dispatch, then slot 15's wait for it
     * (leaf_01314030.cpp) */
    void dispatchAndWait(u32 groupsX, u32 groupsY, u32 groupsZ); /* derived name */
    /* slot 11 (0x1313f00): the dispatch of the groups across, nothing for
     * none (leaf_01313f00.cpp) */
    void dispatch(u32 groupsX, u32 groupsY, u32 groupsZ); /* derived name */
    /* not virtual (0x1313d40, called by FUN_00b9ced0): slot 11's dispatch
     * with its groups read from the buffer at the offset: the buffer's
     * memory set as the arguments' base address first (leaf_01313d40.cpp) */
    void DispatchIndirect(JsBuffer *pBufferForArgs, u32 offset); /* derived name */
    /* not virtual (0x1313b00, named by its check): the compute state
     * written before a dispatch (slots 10 and 11, DispatchIndirect;
     * leaf_01313b00.cpp) */
    void PrepareDispatch();
    /* derived names: a bound view's resource made ready (0x1496c10), the
     * state registers cleared (0x1498620), the constant buffers of a usage
     * bound (0x131cdb0) */
    void FUN_01496c10(Object016c3be0 *resource);
    void FUN_01498620(u32 flags);
    void FUN_0131cdb0(u32 first, u32 kind, Usage0131cdb0 *usage);
    /* slot 12 (0x1319870): the target's slot 4 (leaf_01319870.cpp) */
    void End(Target01319870 *target); /* derived name */
    /* slot 13 (0x1319890): the target's slot 5, -2 without one */
    int GetData(Target01319890 *target, void *first, void *second, void *third); /* derived name */
    /* slot 14 (0x1499d90, the row Object01499d90::setTarget: it calls
     * slots 29 and 30 of its object virtually) */
    void slot14(void *target, bool enable); /* derived name */
    /* slot 15 (0x1314030): an end-of-shader label waited for, then an
     * ACQUIRE_MEM packet (leaf_01314030.cpp) */
    void waitForCompute(); /* derived name */
    /* slot 16 (0x1319760): the view's count written to the buffer's base
     * address, by the CPU when the view has an initial count, else by a
     * copy packet from the counts; the buffer stamped. The offset is not
     * read. */
    void CopyStructureCount(JsBuffer *pDstBuffer, u32 DstAlignedByteOffset,
                            JsUnorderedAccessView *pSrcView); /* derived name */
    /* slot 17 (0x1312690): every subresource of the source copied into the
     * destination's of the same index, after the checks its reports name */
    void CopyResource(Object016c3be0 *pDstResource, Object016c3be0 *pSrcResource);
    /* slot 26 (0x13121f0), named by its checks; the box and the pitches
     * are not read (the virtual calls pass six: FUN_00df3670 at 0xdf3724) */
    void UpdateSubresource(Object016c3be0 *pDstResource, u32 DstSubresource, const void *pDstBox,
                           const void *pSrcData, u32 SrcRowPitch, u32 SrcDepthPitch);
    /* slot 18 (0x131b190): slot 19 (FUN_0131a010) with 0 inserted */
    void slot18(void *a, void *b, void *c, void *d, void *f); /* derived name */
    /* slot 19 (0x131a010, FUN_0131a010 where it is called directly) */
    int slot19(Object016c3be0 *resource, u32 subresource, u32 mapType, u32 mapFlags, u32 size,
               void *mapped); /* derived name */
    /* slot 20 (0x1499e00): every shader resource unbound */
    void clearShaderResources(); /* derived name */
    /* slot 21 (0x131b1c0): a label of the volatile memory set to 0x11, the
     * end-of-pipe event that writes 0x10 to it */
    u64 *writeEndOfPipeLabel(); /* derived name */
    /* slot 22 (0x131b280): a seven-word packet with the value's two halves */
    void slot22(u64 value); /* derived name */
    /* slot 23 (0x131b330): the packet setting register 0x215 */
    void setRegister215(u32 low, u32 middle, u32 high); /* derived name */
    /* slot 24 (0x40b0, folded: true) */
    bool slot24(); /* derived name */
    /* slot 25 (0x131b1b0): empty; FUN_00b89d00 passes the mapped resource
     * and its subresource */
    void slot25(Object016c3be0 *resource, u32 subresource); /* derived name */
    /* slot 27 (0x1499360): the device's volatile memory allocated from, the
     * alignment from the table at 0x1525560 */
    u64 allocateVolatile(u32 size, unsigned alignment); /* derived name */
    /* slot 28 (0x131b3d0): the end-of-pipe event for the register 0x528
     * or 0x514 by the mode at +0x278 */
    void writeEvent(u64 address); /* derived name */
    /* slots 29 and 30 (0x131b4c0, 0x131b630): the counter address written
     * for the first and the second of the two counters, then the register
     * 1 */
    void slot29(u64 *counters); /* derived name */
    void slot30(u64 *counters); /* derived name */
    /* slot 31 (0x131b7a0): a three-word packet */
    void slot31(u32 first, u64 second); /* derived name */
    /* slot 32 (0x131b840): a three-dword type-3 packet, bit 0 of +0x47e8
     * cleared */
    void slot32(); /* derived name */
    /* slot 33 (0x1499e20): a push marker */
    void PushMarker(const char *marker); /* derived name */
    /* slot 34 (0x1499eb0): the marker closed */
    void PopMarker(); /* derived name */
    /* slots 35 and 36 (0x1499f10, 0x1499f20) */
    void setUnknown130d0(Target01499f10 *value); /* derived name */
    Target01499f10 *getUnknown130d0() const;     /* derived name */

    /* derived names: the state FUN_00e5ab20 sets before its draw, each
     * setter inlined there: a blend state with its factor and sample mask
     * (marked changed by the byte at +0x470c), the shaders at +0x68 and
     * +0x70 (the second with the words at +0x170 and +0x1f0), the topology
     * (bit 0 of +0x447c marks it changed), the pointer at +0x980, and two
     * counted references (bits 0 and 1 of +0x46a0 mark them changed) */
    void setBlendState(JsUnknown *state, const float factor[4], u32 sampleMask)
    {
        blendState = state;
        blendFactor[0] = factor[0];
        blendFactor[1] = factor[1];
        blendFactor[2] = factor[2];
        blendFactor[3] = factor[3];
        this->sampleMask = sampleMask;
        blendStateChanged = true;
    }

    void setShader68(void *shader)
    {
        shader68 = shader;
    }

    void setShader70(void *shader, u32 first, u32 second)
    {
        shader70 = shader;
        unknown170 = first;
        unknown1f0 = second;
    }

    /* derived name: the shaders at +0x70 and +0x78 with their words
     * (+0x170, +0x174), the words at +0x1f0 and +0x1f4 cleared
     * (FUN_00df4890) */
    void setShaders70(void *first, void *second, u32 firstWord, u32 secondWord)
    {
        shader70 = first;
        shader78 = second;
        unknown170 = firstWord;
        unknown174 = secondWord;
        unknown1f0 = 0;
        unknown1f4 = 0;
    }

    /* a stage's shader resources from a slot on: slot 8's checks for any
     * stage (FUN_00df4890 binds stage 0's from slot 80 with them, the
     * checks' function name the same, 0x15cd492) */
    void SetShaderResources(u32 stage, u32 StartSlot, u32 NumViews,
                            JsShaderResourceView *const *ppShaderResourceViews)
    {
        ANZU_ASSERT(JS_DEVICE_CONTEXT_INLINE_H, 658,
                    StartSlot < JS_COMMONSHADER_INPUT_RESOURCE_SLOT_COUNT);
        ANZU_ASSERT(JS_DEVICE_CONTEXT_INLINE_H, 659,
                    StartSlot + NumViews <= JS_COMMONSHADER_INPUT_RESOURCE_SLOT_COUNT);
        ANZU_ASSERT(JS_DEVICE_CONTEXT_INLINE_H, 660, ppShaderResourceViews != nullptr);
        ANZU_ASSERT(JS_DEVICE_CONTEXT_INLINE_H, 661, NumViews > 0);
        memcpy(&m_shaderResources[stage][StartSlot], ppShaderResourceViews,
               NumViews * sizeof(JsShaderResourceView *));
    }

    void setTopology(u32 value)
    {
        if (topology == value)
            return;
        topology = value;
        changed447c |= 1;
    }

    void setUnknown980(void *value)
    {
        m_shaderResources[1][0] = static_cast<JsShaderResourceView *>(value);
    }

    /* derived names: the first four pointers at +0x980 set and all of them
     * cleared (FUN_00bb24d0's draw: four stores, then a memset of 0x400) */
    void setUnknown980(void *first, void *second, void *third, void *fourth)
    {
        m_shaderResources[1][0] = static_cast<JsShaderResourceView *>(first);
        m_shaderResources[1][1] = static_cast<JsShaderResourceView *>(second);
        m_shaderResources[1][2] = static_cast<JsShaderResourceView *>(third);
        m_shaderResources[1][3] = static_cast<JsShaderResourceView *>(fourth);
    }

    void clearUnknown980()
    {
        memset(m_shaderResources[1], 0, sizeof(m_shaderResources[1]));
    }

    void setUnknown4698(JsUnknown *value)
    {
        if (unknown4698 == value)
            return;
        if (unknown4698)
            unknown4698->Release();
        unknown4698 = value;
        if (value)
            value->AddRef();
        changed46a0 |= 1;
    }

    /* derived names: the render targets (eight at +0x4488, the ones past
     * the count cleared) and the depth target, each marked changed by its
     * byte (FUN_00bb0f30 with one view, FUN_00bb4080 with none) */
    void setRenderTargets(u32 count, void *const *targets, void *depth)
    {
        renderTargetCount = count;
        for (u32 i = 0; i < 8; ++i)
            renderTargets[i] = i < count ? targets[i] : 0;
        renderTargetsChanged = true;
        depthTarget = depth;
        depthTargetChanged = true;
    }

    /* derived name: the viewports copied, marked changed by +0x466c */
    void setViewports(u32 count, const JsViewport *viewports)
    {
        viewportCount = count;
        for (u32 i = 0; i < count; ++i)
            this->viewports[i] = viewports[i];
        viewportsChanged = true;
    }

    /* derived name: the state at +0x46c8, marked changed by +0x46d8 when
     * it is another one (FUN_00bb0f30, FUN_00bb4080) */
    void setState46c8(void *state)
    {
        if (state46c8 == state)
            return;
        state46c8 = state;
        state46c8Changed = true;
    }

    /* derived name: the state at +0x46e0 with its word, marked changed by
     * +0x46ec (FUN_00bb0f30 with 0x80, FUN_00bb4080 with 0) */
    void setState46e0(void *state, u32 value)
    {
        state46e0 = state;
        value46e8 = value;
        state46e0Changed = true;
    }

    /* derived name: the first two pointers at +0x980 (FUN_00bb0f30) */
    void setUnknown980(void *first, void *second)
    {
        m_shaderResources[1][0] = static_cast<JsShaderResourceView *>(first);
        m_shaderResources[1][1] = static_cast<JsShaderResourceView *>(second);
    }

    void setUnknown4690(JsUnknown *value)
    {
        if (unknown4690 == value)
            return;
        if (unknown4690)
            unknown4690->Release();
        unknown4690 = value;
        if (value)
            value->AddRef();
        changed46a0 |= 2;
    }

    /* derived name: one constant buffer of a stage bound (FUN_00bb42e0:
     * slot 2 of stages 0 and 1) */
    void setConstantBuffer(u32 stage, u32 slot, JsBuffer *buffer)
    {
        m_constantBuffers[stage][slot] = buffer;
    }

    /* derived name: bits 16 to 21 of the word at +0x46a8, marked changed
     * (FUN_00bc2620: 8 around its draw, then 0) */
    void setUnknown46a8(u32 value)
    {
        unknown46a8 = (unknown46a8 & ~0x3f0000u) | value << 16;
        changed46a4 = true;
    }

  private:
    u8 unknown30[4];
    int dispatches; /* +0x34: raised by slots 10 and 11 (derived name) */
    u8 unknown38[4];
    u32 groups; /* +0x3c: the groups dispatched added (derived name) */
    u8 unknown40[0x68 - 0x40];
    void *shader68; /* +0x68 (derived name) */
    void *shader70; /* +0x70 (derived name) */
    void *shader78; /* +0x78 (derived name) */
    u8 unknown80[0x170 - 0x80];
    u32 unknown170; /* +0x170 */
    u32 unknown174; /* +0x174 */
    u8 unknown178[0x1f0 - 0x178];
    u32 unknown1f0; /* +0x1f0 */
    u32 unknown1f4; /* +0x1f4 */
    u8 unknown1f8[0x278 - 0x1f8];
    u32 mode; /* +0x278: 0x8000 picks the register 0x528 (slot 28) */
    u8 unknown27c[0x280 - 0x27c];
    /* derived names, the arrays from the methods that fill stage 5's: each
     * stage's bindings, a stage after another (the layout checked in
     * leaf_0130dea0.cpp) */
    JsBuffer
        *m_constantBuffers[JS_SHADER_STAGE_COUNT][JS_CONSTANT_BUFFER_STAGE_SLOT_COUNT]; /* +0x280 */
    JsShaderResourceView *m_shaderResources[JS_SHADER_STAGE_COUNT]
                                           [JS_COMMONSHADER_INPUT_RESOURCE_SLOT_COUNT]; /* +0x580 */
    JsSamplerState
        *m_samplers[JS_SHADER_STAGE_COUNT][JS_COMMONSHADER_SAMPLER_SLOT_COUNT]; /* +0x1d80 */
    u8 unknown2080[0x14];
    u32 m_dirtySamplers; /* +0x2094: a bit for each sampler slot changed */
    JsUnorderedAccessView *m_unorderedAccessViews[JS_PS_CS_UAV_REGISTER_COUNT]; /* +0x2098 */
    u32 m_initialCounts[JS_PS_CS_UAV_REGISTER_COUNT];                           /* +0x20d8 */
    u8 unknown20f8[0x447c - 0x20f8];
    u8 changed447c; /* +0x447c (derived name) */
    u8 unknown447d[3];
    u32 topology; /* +0x4480 (derived name) */
    /* derived names: the targets of setRenderTargets and the viewports of
     * setViewports */
    u32 renderTargetCount;     /* +0x4484 */
    void *renderTargets[8];    /* +0x4488 */
    bool renderTargetsChanged; /* +0x44c8 */
    u8 padding44c9[7];
    void *depthTarget;       /* +0x44d0 */
    bool depthTargetChanged; /* +0x44d8 */
    u8 unknown44d9[0x44e8 - 0x44d9];
    u32 viewportCount;        /* +0x44e8 */
    JsViewport viewports[16]; /* +0x44ec */
    bool viewportsChanged;    /* +0x466c */
    u8 padding466d[3];
    Target01499350 *m_pCurrentComputeShader; /* +0x4670: stored by slot 7 */
    u8 unknown4678[0x4690 - 0x4678];
    /* derived names: references the destructor drops (+0x4698 first) */
    JsUnknown *unknown4690; /* +0x4690 */
    JsUnknown *unknown4698; /* +0x4698 */
    u8 changed46a0;         /* +0x46a0 (derived name) */
    u8 unknown46a1[3];
    /* derived names: the word at +0x46a8 whose bits 16 to 21
     * setUnknown46a8 sets, marked changed by +0x46a4 */
    bool changed46a4; /* +0x46a4 */
    u8 padding46a5[3];
    u32 unknown46a8; /* +0x46a8 */
    u8 unknown46ac[0x46c8 - 0x46ac];
    void *state46c8; /* +0x46c8 (derived name) */
    u8 unknown46d0[0x8];
    bool state46c8Changed; /* +0x46d8 (derived name) */
    u8 padding46d9[7];
    void *state46e0;       /* +0x46e0 (derived name) */
    u32 value46e8;         /* +0x46e8 (derived name) */
    bool state46e0Changed; /* +0x46ec (derived name) */
    u8 padding46ed[3];
    JsUnknown *blendState;  /* +0x46f0 (derived name) */
    float blendFactor[4];   /* +0x46f8 (derived name) */
    u32 sampleMask;         /* +0x4708 (derived name) */
    bool blendStateChanged; /* +0x470c (derived name) */
    u8 unknown470d[0x47ac - 0x470d];
    u32 unknown47ac; /* +0x47ac: stored into the buffer by slot 16 */
    u8 unknown47b0[0x47c0 - 0x47b0];
    CommandBuffer01496a80 commands; /* +0x47c0 (derived name) */
    u32 unknown47e8;                /* +0x47e8: bit 0 cleared by slot 32, read by slots 10 and 11 */
    u8 unknown47ec[0x4aa8 - 0x47ec];
    Member01313f00 member4aa8; /* +0x4aa8 (derived name) */
    u8 unknown13038[0x13090 - 0x13038];
    /* derived names: entries the destructor hands back to the object
     * 0x5adaaa8 points at, +0x13098 and +0x130a0 to its list at +0x100b8,
     * the others to the one at +0x100e8 */
    void *entry13090; /* +0x13090 */
    void *entry13098; /* +0x13098 */
    void *entry130a0; /* +0x130a0 */
    void *entry130a8; /* +0x130a8 */
    void *entry130b0; /* +0x130b0 */
    /* +0x130b8: where the views' counts are, each a word at its slot
     * (slot 16) */
    u32 counterBase; /* derived name */
    u8 unknown130bc[0x130d0 - 0x130bc];
    Target01499f10 *unknown130d0; /* +0x130d0: stored by slot 35, returned by slot 36 */
};

static_assert(sizeof(JsDeviceContext) == 0x130d8, "JsDeviceContext: +0x130d0 last");

/* derived names: a constant buffer kept with a copy of its constants, the
 * copy sent through a context before the buffer is bound: the renderer's
 * at +0x4560 (FUN_00bb42e0), the compute interface's at +0x620
 * (FUN_00df3670). The context is taken as the base, so the update is a
 * virtual call of slot 26 where the caller's own calls on the device
 * context are direct. The buffer is a JsBuffer (tlg_game_jsbuffer.h),
 * held by one reference (the compute interface's destructor drops it). */
template <class T> struct JsConstants {
    T data;
    SharedRef00901550<JsUnknown> buffer;

    JsBuffer *getBuffer() const
    {
        return static_cast<JsBuffer *>(buffer.get());
    }

    void update(JsContext *context)
    {
        context->UpdateSubresource(getBuffer(), 0, nullptr, &data, 0, 0);
    }
};

#endif
