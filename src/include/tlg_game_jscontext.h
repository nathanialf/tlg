/* src/include/tlg_game_jscontext.h: the interface the render's two contexts
 * share, JsDeviceContext (render/ps4/JsDeviceContext.cpp,
 * tlg_game_jsdevicecontext.h) and JsComputeContext
 * (render/ps4/JsComputeContext.cpp, tlg_game_jscomputecontext.h). Their
 * vtables (0x16c39b8 and 0x16c3808, config/vtables.derived.base.txt) have
 * the same 37 slots: Object0130acb0's three, then the 34 here. No type
 * information or string names the class and no constructor of it is left
 * in the executable.
 *
 * A slot's name is the one a check's __FUNCTION__ gives where there is one
 * (CSSetConstantBuffers, CSSetSamplers, CSSetShaderResources,
 * CSSetUnorderedAccessViews, BeginOcclusion and EndOcclusion from
 * JsComputeContext.cpp; Map and UpdateSubresource from JsDeviceContext.cpp;
 * CopyResource from the device's reports); the others are derived. The
 * device's slots 5, 6 and 8 run the checks of JsDeviceContextInline.h's
 * SetConstantBuffers, SetSamplers and SetShaderResources for a stage (their
 * __FUNCTION__, 0x15cd69f, 0x15cd544, 0x15cd492), the compute stage's: the
 * slot is the CS method, the inline the stage's (the compute override's own
 * checks name the slot, 0x15cbef6, 0x15cbf0b, 0x15cbf19). */
#ifndef TLG_GAME_JSCONTEXT_H
#define TLG_GAME_JSCONTEXT_H

#include "tlg_types.h"

#include "tlg_game_jsrender.h"
#include "tlg_game_object0130acb0.h"

class Object016c3be0;
class Object01499f30;
class Object016c3b40;
struct JsComputeShader;
struct Target01499f10;

/* derived names: a mapped resource's memory and pitches (16 bytes; Map and
 * AsyncMap fill it) */
struct JsMappedSubresource {
    void *pData;
    u32 RowPitch;
    u32 DepthPitch;
};

class JsContext : public Object0130acb0 /* derived name */
{
  public:
    explicit JsContext(u32 kind) : Object0130acb0(kind) {}

    /* slot 3: the device's is empty (0x1af750), the compute context's starts
     * its command buffer again (0x1302bb0) */
    virtual void Reset() = 0; /* derived name */
    /* slots 4, 12 and 13: the query's own slots 3, 4 and 5 called with the
     * context (Object01499f30, tlg_game_object01499f30.h), a null query
     * skipped (-2 from slot 13): D3D11's Begin, End and GetData */
    virtual void Begin(Object01499f30 *pAsync) = 0; /* derived name */
    virtual void CSSetConstantBuffers(u32 StartSlot, u32 NumBuffers,
                                      JsBuffer *const *ppConstantBuffers) = 0;
    virtual void CSSetSamplers(u32 StartSlot, u32 NumSamplers,
                               JsSamplerState *const *ppSamplers) = 0;
    /* slot 7: the compute shader stored (the device's m_pCurrentComputeShader,
     * 0x15ccfd6); FUN_00bd7a00 passes two zeros after it (`xor edx, edx;
     * xor ecx, ecx`), CSSetShader's shape; neither context reads them */
    virtual void setComputeShader(JsComputeShader *shader, void *const *instances,
                                  u32 instanceCount) = 0; /* derived names */
    virtual void CSSetShaderResources(u32 StartSlot, u32 NumViews,
                                      JsShaderResourceView *const *ppShaderResourceViews) = 0;
    virtual void CSSetUnorderedAccessViews(u32 StartSlot, u32 NumUAVs,
                                           JsUnorderedAccessView *const *ppUnorderedAccessViews,
                                           const u32 *pUAVInitialCounts) = 0;
    virtual void DispatchAndWait(u32 groupsX, u32 groupsY, u32 groupsZ) = 0; /* derived name */
    virtual void Dispatch(u32 groupsX, u32 groupsY, u32 groupsZ) = 0;        /* derived name */
    virtual void End(Object01499f30 *pAsync) = 0;                            /* derived name */
    virtual int GetData(Object01499f30 *pAsync, void *pData, u32 DataSize,
                        u32 GetDataFlags) = 0; /* derived name */
    /* slot 14: the predicate (a query of the kind 5) set (the device's,
     * 0x1499d90); the compute context's is empty (0x1af750) */
    virtual void setPredication(Object016c3b40 *pPredicate,
                                bool PredicateValue) = 0; /* derived name */
    virtual void waitForCompute() = 0;                    /* derived name */
    virtual void CopyStructureCount(JsBuffer *pDstBuffer, u32 DstAlignedByteOffset,
                                    JsUnorderedAccessView *pSrcView) = 0; /* derived name */
    virtual void CopyResource(Object016c3be0 *pDstResource, Object016c3be0 *pSrcResource) = 0;
    /* slot 18: slot 19 without the size (the device's inserts 0) */
    virtual int slot18(Object016c3be0 *resource, u32 subresource, u32 mapType, u32 mapFlags,
                       JsMappedSubresource *mapped) = 0; /* derived name */
    /* slot 19: FUN_00b89d00 passes the type 4, its flag, the bytes it
     * writes and where the mapping goes; the compute context does not read
     * the size */
    virtual int Map(Object016c3be0 *resource, u32 subresource, u32 mapType, u32 mapFlags, u32 size,
                    JsMappedSubresource *mapped) = 0;
    virtual void clearShaderResources() = 0;                        /* derived name */
    virtual u64 *writeEndOfPipeLabel() = 0;                         /* derived name */
    virtual void slot22(u64 value) = 0;                             /* derived name */
    virtual void setRegister215(u32 low, u32 middle, u32 high) = 0; /* derived name */
    /* slot 24: true for the device (0x40b0), false for the compute context
     * (0x42d0), both folded */
    virtual bool slot24() = 0; /* derived name */
    /* slot 25: the mapped subresource let go (FUN_00b89d00 after its copy);
     * empty in both */
    virtual void slot25(Object016c3be0 *resource, u32 subresource) = 0; /* derived name */
    virtual void UpdateSubresource(Object016c3be0 *pDstResource, u32 DstSubresource,
                                   const void *pDstBox, const void *pSrcData, u32 SrcRowPitch,
                                   u32 SrcDepthPitch) = 0;
    /* slot 27: room for data, aligned by the second argument (the device's
     * from its volatile memory, the compute context's from its command
     * buffer); its address */
    virtual u64 allocateVolatile(u32 size, u32 alignment) = 0; /* derived name */
    /* slots 28 to 32 take a query's block (Object01499f30's +0x40): 28 an
     * end-of-pipe write of the time to it (the kind 2), 29 and 30 the
     * occlusion counters' address (the kinds 1 and 5), 31 the predicate
     * (slot 14 and Object016c3b40's slot 6), 32 the predicate let go */
    virtual void writeEvent(void *label) = 0; /* derived name */
    virtual void BeginOcclusion(void *block) = 0;
    virtual void EndOcclusion(void *block) = 0;
    virtual void slot31(bool flag, void *block) = 0;         /* derived name */
    virtual void slot32() = 0;                               /* derived name */
    virtual void PushMarker(const char *marker) = 0;         /* derived name */
    virtual void PopMarker() = 0;                            /* derived name */
    virtual void setUnknown130d0(Target01499f10 *value) = 0; /* derived name */
    virtual Target01499f10 *getUnknown130d0() const = 0;     /* derived name */

  protected:
    u32 unknown30;
    int dispatches; /* +0x34: raised by slots 10 and 11 in both (derived name) */
    u32 unknown38;
    u32 groups; /* +0x3c: the groups dispatched added, in both (derived name) */
};

#endif
