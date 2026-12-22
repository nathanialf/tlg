/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"

#include "tlg_game_jsdesc.h"
#include "tlg_game_object0139e050.h"
#include "tlg_game_systemshader.h"

/* derived names: the renderer (the object at 0x5835fb0), its device at
 * +0x2c8 */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2c8];
    JsDevice *device; /* +0x2c8 */
};

extern Object05835fb0 *D_5835fb0;
/* derived name: the renderer's file reader (CreateBlob, set by CreateDevice) */
extern Object0139e050 *(*D_5adac90)(const char *name);

/* derived names: the device makes a vertex, a pixel or a compute shader of the code */
void FUN_01325f10(JsDevice *device, const void *code, u64 size, JsUnknown **shader);
void FUN_0131e9d0(JsDevice *device, const void *code, u64 size, JsUnknown **shader);
void FUN_01303ee0(JsDevice *device, const void *code, u64 size, JsUnknown **shader);

static inline JsUnknown *createVertexShader(JsDevice *device,
                                            const Object0139e050 *code) /* derived name */
{
    JsUnknown *shader = nullptr;
    FUN_01325f10(device, code->data, code->size, &shader);
    return shader;
}

static inline JsUnknown *createPixelShader(JsDevice *device,
                                           const Object0139e050 *code) /* derived name */
{
    JsUnknown *shader = nullptr;
    FUN_0131e9d0(device, code->data, code->size, &shader);
    return shader;
}

static inline JsUnknown *createComputeShader(JsDevice *device,
                                             const Object0139e050 *code) /* derived name */
{
    JsUnknown *shader = nullptr;
    FUN_01303ee0(device, code->data, code->size, &shader);
    return shader;
}

/* derived names: a renderer pass's vertex, pixel and compute shaders read from
 * the shader cache ("data_trico/ps4_shader_cache/system/vs_<name>_<profile>_
 * <options>.sb", "ps_..." and "cs_...") and made by the device, replacing the
 * entry's; the vertex shader left out where the setup says so; 0 when a file
 * does not read */
// NONMATCHING: 143/229 by index, .842 aligned, 985 bytes against 992: one null test. On the path where
// the shaders were made the base tests the pixel code again before its release (0xbd1782); this build
// folds that test in the link's last JumpThreading (LazyValueInfo: the code is read through to make the
// shader), and the two codes' registers (r12, r15) change places with the test's use. Whether the walk
// proves it depends on the order of the predecessors of the joins between (LazyValueInfo.cpp,
// pushBlockValue on a block already on the stack answers overdefined).
int FUN_00bd1480(const char *name, const char *profile, SystemShaderSetup *setup,
                 SystemShader *entry) /* derived name */
{
    ShaderDefines defines;
    setup->fill(&defines, setup->options);
    JsDevice *device = D_5835fb0->device;
    char vertexPath[0x400];
    char pixelPath[0x400];
    char computePath[0x400];
    snprintf(vertexPath, sizeof(vertexPath) - 1, "%s/system/%s_%s_%s_%08x.sb",
             "data_trico/ps4_shader_cache", "vs", name, profile, setup->options);
    snprintf(pixelPath, sizeof(pixelPath) - 1, "%s/system/%s_%s_%s_%08x.sb",
             "data_trico/ps4_shader_cache", "ps", name, profile, setup->options);
    snprintf(computePath, sizeof(computePath) - 1, "%s/system/%s_%s_%s_%08x.sb",
             "data_trico/ps4_shader_cache", "cs", name, profile, setup->options);
    Object0139e050 *vertexCode = nullptr;
    if (!(setup->flags & SystemShaderSetup::NO_VERTEX_SHADER))
        vertexCode = D_5adac90(vertexPath);
    Object0139e050 *pixelCode = D_5adac90(pixelPath);
    Object0139e050 *computeCode = D_5adac90(computePath);
    if ((vertexCode == nullptr && !(setup->flags & SystemShaderSetup::NO_VERTEX_SHADER)) ||
        pixelCode == nullptr || computeCode == nullptr) {
        if (vertexCode)
            vertexCode->Release();
        if (pixelCode)
            pixelCode->Release();
        if (computeCode)
            computeCode->Release();
        return 0;
    }

    if (!(setup->flags & SystemShaderSetup::NO_VERTEX_SHADER))
        entry->vertex.set(createVertexShader(device, vertexCode));
    entry->pixel.set(createPixelShader(device, pixelCode));
    entry->compute.set(createComputeShader(device, computeCode));
    if (vertexCode)
        vertexCode->Release();
    if (pixelCode)
        pixelCode->Release();
    if (computeCode)
        computeCode->Release();
    return 1;
}

/* derived names: the compute shader of the entry read from the shader cache
 * ("data_trico/ps4_shader_cache/system/cs_<name>_<profile>_<options>.sb") and
 * made by the device, replacing the entry's; 0 when the file does not read */
int FUN_00bd1e00(const char *name, const char *profile, SystemShaderSetup *setup,
                 SystemShader *entry) /* derived name */
{
    ShaderDefines defines;
    setup->fill(&defines, setup->options);
    JsDevice *device = D_5835fb0->device;
    char path[0x400];
    snprintf(path, sizeof(path) - 1, "%s/system/%s_%s_%s_%08x.sb", "data_trico/ps4_shader_cache",
             "cs", name, profile, setup->options);
    Object0139e050 *blob = D_5adac90(path);
    if (blob == nullptr)
        return 0;
    JsUnknown *shader = nullptr;
    FUN_01303ee0(device, blob->data, blob->size, &shader);
    entry->compute.set(shader);
    blob->Release();
    return 1;
}
