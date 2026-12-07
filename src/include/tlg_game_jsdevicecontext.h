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

#include "tlg_game_commandbuffer.h"
#include "tlg_game_jsrender.h"
#include "tlg_game_object0130acb0.h"

/* The inline header's path as JsDeviceContext.cpp includes it (0x15cc949);
 * other units include it by other paths (0xdf4890's "dev/../ps4/"). */
#define JS_DEVICE_CONTEXT_INLINE_H /* derived name */                                              \
    "D:\\trico\\engine\\anzu\\engine_src\\render\\ps4/JsDeviceContextInline.h"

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
struct Member01313f00; /* derived name: below */

/* derived name: the member's compute state written before a dispatch
 * (slots 10 and 11) */
void FUN_0132eb10(Member01313f00 *member);

/* derived names: what FUN_0131cdb0 reads of the compute shader's resource
 * usage at +0x30 (a mask of 16 bits at +0xb0); the rest not traced */
struct Usage0131cdb0 {
    u8 unknown0[0xb0];
    u32 unknownb0; /* +0xb0 */
};

/* derived names: the shader code the compute shader holds at +0x120: a word
 * with its size in bits 0 to 22, a flag in bit 23 and the count of its user
 * data slots in bits 24 to 31 (the byte at +0x3 also handed to FUN_0132c860
 * as the kind), the registers handed to the library at +0x8 (the first word
 * kept by the member, FUN_0132bd70), a byte at +0x24 whose low two bits the
 * member keeps, and the user data slots at +0x28, whose address is also the
 * code's handed to FUN_0132c860 (also the object at 0x5adaa90's, 0x131d55e) */
struct CsShader0132bd70 {
    u32 header;
    u8 unknown4[4];
    u32 registers[7]; /* +0x8 */
    u8 unknown24;     /* +0x24 */
    u8 unknown25[3];
    u8 code28; /* +0x28: the code's first byte; its address is handed on */

    /* the user data slots, header >> 24 of them */
    const u32 *userData() const
    {
        return reinterpret_cast<const u32 *>(&code28);
    }
};

/* derived names: a shader stage's state in the member at +0x4aa8, 0x1828
 * bytes apart: the compute stage's at the context's +0x6d50, then +0x8578,
 * +0x9da0, +0xb5c8 and the export stage's at +0xcdf0 (FUN_013143e0 hands
 * each to FUN_0132c860 with the shader set for its stage); the contents not
 * traced */
struct Member0132c860 {
    u8 unknown0[0x1828];
};

/* derived name: the export shader as FUN_0132bee0 reads it: a word with its
 * size in bits 0 to 22, a flag in bit 23 and the count of its user data
 * slots in bits 24 to 31, the registers handed to the library at +0x8 (the
 * first word kept by the member) and the user data slots at +0x20, one word
 * each (a type in bits 0 to 7, a size in bits 8 to 15, a register in bits
 * 16 to 23) */
struct EsShader0132bee0 { /* derived name */
    u32 header;
    u8 unknown4[4];
    u32 registers[6]; /* +0x8 */

    /* the user data slots after the shader (+0x20), header >> 24 of them */
    const u32 *userData() const
    {
        return reinterpret_cast<const u32 *>(this + 1);
    }
};

/* derived names: the member at +0x4aa8, its command buffer first, the
 * export stage's slots at +0x1588, the stages' states at +0x22a8, the
 * shaders last set at +0xe400 (the vertex shader's, FUN_0132b850), +0xe408
 * (the pixel shader's, FUN_0132bad0), +0xe410 (the compute shader's,
 * FUN_0132bd70) and +0xe428 (the export shader's, FUN_0132bee0), and each
 * setter's bit in the bytes at +0xe564 to +0xe567 (compute 0x1, pixel 0x2,
 * vertex 0x4, export 0x10); the rest not traced */
struct Member01313f00 {
    CommandBuffer01496a80 *commands;
    u8 unknown8[0x448 - 0x8];
    Member0132c860 *csState; /* +0x448: the state given with the compute shader */
    const u32 *csUserData;   /* +0x450 */
    u8 unknown458[0x460 - 0x458];
    u32 csRegister;      /* +0x460: the shader's first register word */
    u32 csSize;          /* +0x464: bits 0 to 22 of its header */
    u16 csUserDataCount; /* +0x468 */
    u16 csUserDataEnd;   /* +0x46a: the register after its last slot, 0 for none */
    u8 unknown46c[0x1588 - 0x46c];
    Member0132c860 *esState; /* +0x1588: the state given with the export shader */
    const u32 *esUserData;   /* +0x1590 */
    u8 unknown1598[0x15a0 - 0x1598];
    u32 esRegister;      /* +0x15a0: the shader's first register word */
    u32 esSize;          /* +0x15a4: bits 0 to 22 of its header */
    u16 esUserDataCount; /* +0x15a8 */
    u16 esUserDataEnd;   /* +0x15aa: the register after its last slot, 0 for none */
    u8 unknown15ac[0x22a8 - 0x15ac];
    Member0132c860 stages[5]; /* +0x22a8: the hull and local stages' not traced */
    u8 unknown9b70[0xe410 - 0x9b70];
    const CsShader0132bd70 *csShader; /* +0xe410 */
    u8 unknowne418[0xe428 - 0xe418];
    const EsShader0132bee0 *esShader; /* +0xe428 */
    u8 unknowne430[0xe55d - 0xe430];
    u8 flagse55d;     /* +0xe55d (the context's +0x13005): bit 0 tested by slots 10 and 11 */
    bool unknowne55e; /* +0xe55e */
    u8 unknowne55f[0xe564 - 0xe55f];
    u8 slotsDirty;   /* +0xe564: the export shader's header bit 23 in bit 4 */
    u8 slotsSet;     /* +0xe565 */
    u8 shadersDirty; /* +0xe566 */
    u8 shadersSet;   /* +0xe567: cleared for a null shader */
    u8 unknowne568[0xe581 - 0xe568];
    /* +0xe581 (the context's +0x13029): the compute shader's two bits at
     * +0x24, 0 for none (FUN_0132bd70); bit 3 of the dispatch's modifier */
    u8 csBits;
};

void FUN_0132c860(Member0132c860 *member, const u8 *code, u32 kind); /* derived name */
void FUN_0132bd70(Member01313f00 *member, const CsShader0132bd70 *shader,
                  Member0132c860 *state); /* derived name */

/* derived name: a compute shader's code set: given to the state first when
 * it is not the one the member last set (PrepareDispatch, and 0x131d4b0 with the code at 0x5adaa90's
 * +0x120 and other members) */
inline void setShader0132bd70(Member01313f00 *member, const CsShader0132bd70 *shader,
                              Member0132c860 *state)
{
    if (shader && member->csShader != shader)
        FUN_0132c860(state, &shader->code28, shader->header >> 24);
    FUN_0132bd70(member, shader, state);
}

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

class JsDeviceContext : public Object0130acb0
{
  public:
    /* slots 0 and 1 (0x130dea0, 0x130e020) */
    virtual ~JsDeviceContext();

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
    void DispatchIndirect(JsBuffer *pBufferForArgs,
                          u32 AlignedByteOffsetForArgs); /* derived name */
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
    /* slot 26 (0x13121f0), named by its checks; the box is not read */
    void UpdateSubresource(Object016c3be0 *pDstResource, u32 DstSubresource, const void *pDstBox,
                           const void *pSrcData);
    /* slot 18 (0x131b190): slot 19 (FUN_0131a010) with 0 inserted */
    void slot18(void *a, void *b, void *c, void *d, void *f); /* derived name */
    /* slot 20 (0x1499e00): every shader resource unbound */
    void clearShaderResources(); /* derived name */
    /* slot 21 (0x131b1c0): a label of the volatile memory set to 0x11, the
     * end-of-pipe event that writes 0x10 to it */
    u64 *writeEndOfPipeLabel(); /* derived name */
    /* slot 23 (0x131b330): the packet setting register 0x215 */
    void setRegister215(u32 low, u32 middle, u32 high); /* derived name */
    /* slot 25 (0x131b1b0): empty */
    void slot25(); /* derived name */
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

    void setTopology(u32 value)
    {
        if (topology == value)
            return;
        topology = value;
        changed447c |= 1;
    }

    void setUnknown980(void *value)
    {
        unknown980[0] = value;
    }

    /* derived names: the first four pointers at +0x980 set and all of them
     * cleared (FUN_00bb24d0's draw: four stores, then a memset of 0x400) */
    void setUnknown980(void *first, void *second, void *third, void *fourth)
    {
        unknown980[0] = first;
        unknown980[1] = second;
        unknown980[2] = third;
        unknown980[3] = fourth;
    }

    void clearUnknown980()
    {
        memset(unknown980, 0, sizeof(unknown980));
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
        unknown980[0] = first;
        unknown980[1] = second;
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

  private:
    u8 unknown30[4];
    int dispatches; /* +0x34: raised by slots 10 and 11 (derived name) */
    u8 unknown38[4];
    u32 groups; /* +0x3c: the groups dispatched added (derived name) */
    u8 unknown40[0x68 - 0x40];
    void *shader68; /* +0x68 (derived name) */
    void *shader70; /* +0x70 (derived name) */
    u8 unknown78[0x170 - 0x78];
    u32 unknown170; /* +0x170 */
    u8 unknown174[0x1f0 - 0x174];
    u32 unknown1f0; /* +0x1f0 */
    u8 unknown1f4[0x278 - 0x1f4];
    u32 mode; /* +0x278: 0x8000 picks the register 0x528 (slot 28) */
    u8 unknown27c[0x500 - 0x27c];
    /* derived names, each array from the method that fills it */
    JsBuffer *m_constantBuffers[JS_COMMONSHADER_CONSTANT_BUFFER_API_SLOT_COUNT]; /* +0x500 */
    u8 unknown578[0x980 - 0x578];
    void *unknown980[0x80]; /* +0x980 */
    u8 unknownd80[0x1980 - 0xd80];
    JsShaderResourceView
        *m_shaderResources[JS_COMMONSHADER_INPUT_RESOURCE_SLOT_COUNT]; /* +0x1980 */
    u8 unknown1d80[0x2000 - 0x1d80];
    JsSamplerState *m_samplers[JS_COMMONSHADER_SAMPLER_SLOT_COUNT]; /* +0x2000 */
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
    u8 unknown46a1[0x46c8 - 0x46a1];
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
    u8 unknown13030[0x13090 - 0x13030];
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

#endif
