/* src/game/anzu/engine_src/render/ps4/JsVertexShader.cpp: the vertex
 * shader of the render device (D:\trico\engine\anzu\engine_src\render\ps4\
 * JsVertexShader.cpp, as its reports name it). The class name is the
 * file's; the function names are the reports' (__FUNCTION__). */
#include "tlg_types.h"

#include "tlg_game_assert.h"
#include "tlg_game_gnm.h"
#include "tlg_game_object05adaaa8.h"
#include "tlg_game_object0130acb0.h"
#include "tlg_game_program01304b00.h"

#define JS_VERTEX_SHADER_CPP /* derived name */                                                    \
    "D:\\trico\\engine\\anzu\\engine_src\\render\\ps4\\JsVertexShader.cpp"

/* The graphics library's headers, as the reports of the inline
 * patchShaderGpuAddress name them (0x15ced40, 0x15cf02b). */
#define GNMX_SHADERBINARY_H /* derived name */                                                     \
    "..\\..\\..\\external\\ps4\\include_common\\gnmx/shaderbinary.h"
#define GNM_SHADER_H /* derived name */                                                            \
    "C:\\Program Files (x86)\\SCE\\ORBIS SDKs\\3.500\\target\\include_common\\gnm/shader.h"

/* derived name: the shader binary's parse into the program (a malloc'd
 * copy of the binary at +0x98, the SDK record read from it) */
void FUN_01321570(const void *binary, size_t size, Program01304b00 *program);

/* The library's shader header: m_common and m_shaderIsUsingSrt are the
 * names the checks spell, the rest derived. The size of the code, the SRT
 * flag and the count of input usage slots in the first word, the embedded
 * constants (16-byte units) after it. */
struct ShaderCommonData { /* derived name */
    u32 m_shaderSize : 23;
    u32 m_shaderIsUsingSrt : 1;
    u32 m_numInputUsageSlots : 8;
    u16 m_embeddedConstantBufferSizeInDQW;
    u16 m_scratchSizeInDWPerThread;

    /* derived name: the code's size with its embedded constants */
    u32 computeShaderCodeSize() const
    {
        return m_shaderSize + (m_embeddedConstantBufferSizeInDQW << 4);
    }
};

/* derived name: an input usage slot (4 bytes each, after the shader's
 * header); kind 10 carries the shader resource table's size in dwords less
 * one */
struct InputUsageSlot {
    u8 m_usageType;
    u8 m_apiSlot;
    u8 m_startRegister;
    u8 m_srtSizeInDWordMinusOne;
};

static const u8 kShaderInputUsageImmShaderResourceTable = 10; /* derived name */

/* derived name: the shader resource table's size in dwords, from the slot
 * of kind 10, 0 for none */
static inline u32 srtSizeInDWord(const InputUsageSlot *slots, u32 count)
{
    for (u32 i = 0; i < count; ++i) {
        if (slots[i].m_usageType == kShaderInputUsageImmShaderResourceTable) {
            return slots[i].m_srtSizeInDWordMinusOne + 1;
        }
    }
    return 0;
}

/* derived names: the stages' program registers (gnm/shader.h): before the
 * patch the low word holds the code's offset from the header, the high one
 * -1; the patch stores the code's address in 256-byte units */
struct VsStageRegisters { /* derived name */
    u32 m_spiShaderPgmLoVs;
    u32 m_spiShaderPgmHiVs;
    u32 m_spiShaderPgmRsrc1Vs;
    u32 m_spiShaderPgmRsrc2Vs;
    u32 m_spiVsOutConfig;
    u32 m_spiShaderPosFormat;
    u32 m_paClVsOutCntl;

    void patchShaderGpuAddress(void *gpuAddress)
    {
        GNM_ASSERT_MSG(GNM_SHADER_H, 229, gpuAddress, "gpuAddress must not be NULL.");
        GNM_ASSERT_MSG(GNM_SHADER_H, 230, !(reinterpret_cast<u64>(gpuAddress) & 0xff),
                       "Shader's gpu address (0x%p) needs to be 256 bytes aligned", gpuAddress);
        m_spiShaderPgmLoVs = static_cast<u32>(reinterpret_cast<u64>(gpuAddress) >> 8);
        m_spiShaderPgmHiVs = static_cast<u32>(reinterpret_cast<u64>(gpuAddress) >> 40);
    }
};

struct LsStageRegisters { /* derived name */
    u32 m_spiShaderPgmLoLs;
    u32 m_spiShaderPgmHiLs;
    u32 m_spiShaderPgmRsrc1Ls;
    u32 m_spiShaderPgmRsrc2Ls;

    void patchShaderGpuAddress(void *gpuAddress)
    {
        GNM_ASSERT_MSG(GNM_SHADER_H, 481, gpuAddress, "gpuAddress must not be NULL.");
        GNM_ASSERT_MSG(GNM_SHADER_H, 482, !(reinterpret_cast<u64>(gpuAddress) & 0xff),
                       "Shader's gpu address (0x%p) needs to be 256 bytes aligned", gpuAddress);
        m_spiShaderPgmLoLs = static_cast<u32>(reinterpret_cast<u64>(gpuAddress) >> 8);
        m_spiShaderPgmHiLs = static_cast<u32>(reinterpret_cast<u64>(gpuAddress) >> 40);
    }
};

struct EsStageRegisters { /* derived name */
    u32 m_spiShaderPgmLoEs;
    u32 m_spiShaderPgmHiEs;
    u32 m_spiShaderPgmRsrc1Es;
    u32 m_spiShaderPgmRsrc2Es;

    void patchShaderGpuAddress(void *gpuAddress)
    {
        GNM_ASSERT_MSG(GNM_SHADER_H, 634, gpuAddress, "gpuAddress must not be NULL.");
        GNM_ASSERT_MSG(GNM_SHADER_H, 635, !(reinterpret_cast<u64>(gpuAddress) & 0xff),
                       "Shader's gpu address (0x%p) needs to be 256 bytes aligned", gpuAddress);
        m_spiShaderPgmLoEs = static_cast<u32>(reinterpret_cast<u64>(gpuAddress) >> 8);
        m_spiShaderPgmHiEs = static_cast<u32>(reinterpret_cast<u64>(gpuAddress) >> 40);
    }
};

/* derived names: the stages' shaders (gnmx/shaderbinary.h): the header,
 * the registers and the counts, then the input usage slots, the input
 * semantics (4 bytes each) and, for a vertex shader, the export semantics
 * (2 bytes each); the code is where the low register points */
struct VsShader { /* derived name */
    ShaderCommonData m_common;
    VsStageRegisters m_vsStageRegisters;
    u8 m_numInputSemantics;
    u8 m_numExportSemantics;
    u8 m_gsModeOrNumInputSemanticsCs;
    u8 m_fetchControl;

    const InputUsageSlot *getInputUsageSlotTable() const
    {
        return reinterpret_cast<const InputUsageSlot *>(this + 1);
    }

    const void *getCode() const
    {
        return reinterpret_cast<const u8 *>(this) + (m_vsStageRegisters.m_spiShaderPgmLoVs & ~3u);
    }

    u32 computeSize() const
    {
        const u32 size = sizeof(VsShader) + 4 * m_common.m_numInputUsageSlots +
                         4 * m_numInputSemantics + 2 * m_numExportSemantics;
        return (size + 3) & ~3u;
    }

    void patchShaderGpuAddress(void *gpuAddress)
    {
        GNM_ASSERT_MSG(GNMX_SHADERBINARY_H, 178,
                       m_vsStageRegisters.m_spiShaderPgmHiVs == 0xffffffff,
                       "VsShader gpu address has already been patched.");
        m_vsStageRegisters.patchShaderGpuAddress(gpuAddress);
    }
};

struct EsShader { /* derived name */
    ShaderCommonData m_common;
    EsStageRegisters m_esStageRegisters;
    u8 m_numInputSemantics;
    u8 m_fetchControl;
    u8 m_reserved[2];
    u32 m_memExportVertexSizeInDWord;

    const InputUsageSlot *getInputUsageSlotTable() const
    {
        return reinterpret_cast<const InputUsageSlot *>(this + 1);
    }

    const void *getCode() const
    {
        return reinterpret_cast<const u8 *>(this) + (m_esStageRegisters.m_spiShaderPgmLoEs & ~3u);
    }

    u32 computeSize() const
    {
        return sizeof(EsShader) + 4 * m_common.m_numInputUsageSlots + 4 * m_numInputSemantics;
    }

    void patchShaderGpuAddress(void *gpuAddress)
    {
        GNM_ASSERT_MSG(GNMX_SHADERBINARY_H, 582,
                       m_esStageRegisters.m_spiShaderPgmHiEs == 0xffffffff,
                       "EsShader gpu address has already been patched.");
        m_esStageRegisters.patchShaderGpuAddress(gpuAddress);
    }
};

struct LsShader { /* derived name */
    ShaderCommonData m_common;
    LsStageRegisters m_lsStageRegisters;
    u8 m_numInputSemantics;
    u8 m_fetchControl;
    u8 m_reserved[2];
    u32 m_lsStride;

    const InputUsageSlot *getInputUsageSlotTable() const
    {
        return reinterpret_cast<const InputUsageSlot *>(this + 1);
    }

    const void *getCode() const
    {
        return reinterpret_cast<const u8 *>(this) + (m_lsStageRegisters.m_spiShaderPgmLoLs & ~3u);
    }

    u32 computeSize() const
    {
        return sizeof(LsShader) + 4 * m_common.m_numInputUsageSlots + 4 * m_numInputSemantics;
    }

    void patchShaderGpuAddress(void *gpuAddress)
    {
        GNM_ASSERT_MSG(GNMX_SHADERBINARY_H, 407,
                       m_lsStageRegisters.m_spiShaderPgmHiLs == 0xffffffff,
                       "LsShader gpu address has already been patched.");
        m_lsStageRegisters.patchShaderGpuAddress(gpuAddress);
    }
};

/* derived name: the shader in a binary, after the file's header */
static const size_t kShaderOffset = 0x34;

/* The vertex shader: a program for each hardware stage a vertex shader may
 * run on (vertex, export and local), each made from a shader binary by
 * CreateVsVs, CreateVsEs and CreateVsLs (all called from 0x1325f10). */
class JsVertexShader : public Object0130acb0 /* derived name */
{
  public:
    virtual ~JsVertexShader();

    void CreateVsVs(const void *binary, size_t size);
    void CreateVsEs(const void *binary, size_t size);
    void CreateVsLs(const void *binary, size_t size);

  private:
    Program01304b00 m_gnmShaderVsVs; /* +0x30 */
    Program01304b00 m_gnmShaderVsEs; /* +0x130 */
    Program01304b00 m_gnmShaderVsLs; /* +0x230 */
};

/* Each: the binary parsed into the stage's program, its code copied into
 * video memory and its header (with the slots and semantics) into the
 * onion heap, the copy's registers patched with the code's address, then
 * the program's code, header, fetch control and SRT size; the program's
 * SRT flag must be the shader's. */
// NONMATCHING: 127/171 in a mini with anzu_assert.cpp, leaf_00b8a440.cpp and func_00b8a480.cpp (scratch e983), equal up to the
// check's branch (the same under round 1737E's compiler). Not the source's (JsUnknown::~JsUnknown ends in the same macro and matches): two guard checks exist at selection (the return duplicated into the report's end); the base's two are equal (`mov rax, [GOT]; mov rax, [rax]`, the address made again at each use) and merged into one;
// here the allocator splits the guard address's interval into rbx over the report's blocks (one address load before "Greedy Register Allocator", four after), so the two checks differ and stay
void JsVertexShader::CreateVsVs(const void *binary, size_t size)
{
    FUN_01321570(binary, size, &m_gnmShaderVsVs);
    const VsShader *shader =
        reinterpret_cast<const VsShader *>(static_cast<const u8 *>(binary) + kShaderOffset);
    const void *code = shader->getCode();
    const u32 codeSize = shader->m_common.computeShaderCodeSize();
    void *gpuAddress = D_5adaaa8->AllocateGarlicMemory(codeSize, 0x100, 5);
    VsShader *pShader =
        static_cast<VsShader *>(D_5adaaa8->AllocateOnionMemory(shader->computeSize(), 0x100, 5));
    memcpy(gpuAddress, code, codeSize);
    memcpy(pShader, shader, shader->computeSize());
    pShader->patchShaderGpuAddress(gpuAddress);
    m_gnmShaderVsVs.entry88 = gpuAddress;
    m_gnmShaderVsVs.entryf0 = pShader;
    m_gnmShaderVsVs.fetchControlLow = pShader->m_fetchControl & 0xf;
    m_gnmShaderVsVs.fetchControlHigh = pShader->m_fetchControl >> 4;
    m_gnmShaderVsVs.srtSizeInDWord =
        srtSizeInDWord(pShader->getInputUsageSlotTable(), pShader->m_common.m_numInputUsageSlots);
    ANZU_ASSERT(JS_VERTEX_SHADER_CPP, 43,
                m_gnmShaderVsVs.m_useSrt == pShader->m_common.m_shaderIsUsingSrt);
}

// NONMATCHING: 121/165 in a mini with anzu_assert.cpp, leaf_00b8a440.cpp and func_00b8a480.cpp (scratch e983), equal up to the
// check's branch (the same under round 1737E's compiler). Not the source's (JsUnknown::~JsUnknown ends in the same macro and matches): two guard checks exist at selection (the return duplicated into the report's end); the base's two are equal (`mov rax, [GOT]; mov rax, [rax]`, the address made again at each use) and merged into one;
// here the allocator splits the guard address's interval into rbx over the report's blocks (one address load before "Greedy Register Allocator", four after), so the two checks differ and stay
void JsVertexShader::CreateVsEs(const void *binary, size_t size)
{
    FUN_01321570(binary, size, &m_gnmShaderVsEs);
    const EsShader *shader =
        reinterpret_cast<const EsShader *>(static_cast<const u8 *>(binary) + kShaderOffset);
    const void *code = shader->getCode();
    const u32 codeSize = shader->m_common.computeShaderCodeSize();
    void *gpuAddress = D_5adaaa8->AllocateGarlicMemory(codeSize, 0x100, 5);
    EsShader *pShader =
        static_cast<EsShader *>(D_5adaaa8->AllocateOnionMemory(shader->computeSize(), 0x100, 5));
    memcpy(gpuAddress, code, codeSize);
    memcpy(pShader, shader, shader->computeSize());
    pShader->patchShaderGpuAddress(gpuAddress);
    m_gnmShaderVsEs.entry88 = gpuAddress;
    m_gnmShaderVsEs.entryf0 = pShader;
    m_gnmShaderVsEs.fetchControlLow = pShader->m_fetchControl & 0xf;
    m_gnmShaderVsEs.fetchControlHigh = pShader->m_fetchControl >> 4;
    m_gnmShaderVsEs.srtSizeInDWord =
        srtSizeInDWord(pShader->getInputUsageSlotTable(), pShader->m_common.m_numInputUsageSlots);
    ANZU_ASSERT(JS_VERTEX_SHADER_CPP, 74,
                m_gnmShaderVsEs.m_useSrt == pShader->m_common.m_shaderIsUsingSrt);
}

// NONMATCHING: 121/165 in a mini with anzu_assert.cpp, leaf_00b8a440.cpp and func_00b8a480.cpp (scratch e983), equal up to the
// check's branch (the same under round 1737E's compiler). Not the source's (JsUnknown::~JsUnknown ends in the same macro and matches): two guard checks exist at selection (the return duplicated into the report's end); the base's two are equal (`mov rax, [GOT]; mov rax, [rax]`, the address made again at each use) and merged into one;
// here the allocator splits the guard address's interval into rbx over the report's blocks (one address load before "Greedy Register Allocator", four after), so the two checks differ and stay
void JsVertexShader::CreateVsLs(const void *binary, size_t size)
{
    FUN_01321570(binary, size, &m_gnmShaderVsLs);
    const LsShader *shader =
        reinterpret_cast<const LsShader *>(static_cast<const u8 *>(binary) + kShaderOffset);
    const void *code = shader->getCode();
    const u32 codeSize = shader->m_common.computeShaderCodeSize();
    void *gpuAddress = D_5adaaa8->AllocateGarlicMemory(codeSize, 0x100, 5);
    LsShader *pShader =
        static_cast<LsShader *>(D_5adaaa8->AllocateOnionMemory(shader->computeSize(), 0x100, 5));
    memcpy(gpuAddress, code, codeSize);
    memcpy(pShader, shader, shader->computeSize());
    pShader->patchShaderGpuAddress(gpuAddress);
    m_gnmShaderVsLs.entry88 = gpuAddress;
    m_gnmShaderVsLs.entryf0 = pShader;
    m_gnmShaderVsLs.fetchControlLow = pShader->m_fetchControl & 0xf;
    m_gnmShaderVsLs.fetchControlHigh = pShader->m_fetchControl >> 4;
    m_gnmShaderVsLs.srtSizeInDWord =
        srtSizeInDWord(pShader->getInputUsageSlotTable(), pShader->m_common.m_numInputUsageSlots);
    ANZU_ASSERT(JS_VERTEX_SHADER_CPP, 105,
                m_gnmShaderVsLs.m_useSrt == pShader->m_common.m_shaderIsUsingSrt);
}
