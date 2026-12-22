/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"

#include "tlg_game_compiledshader.h"
#include "tlg_game_object0139e050.h"
#include "tlg_game_object05adaaa8.h"
#include "tlg_game_shadercache.h"
#include "tlg_game_shaderdefines.h"

/* derived names: the renderer (the object at 0x5835fb0), its device at
 * +0x2c8 */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2c8];
    JsDevice *device; /* +0x2c8 */
};

extern Object05835fb0 *D_5835fb0;
/* derived name: the renderer's file reader (CreateBlob, set by CreateDevice) */
extern Object0139e050 *(*D_5adac90)(const char *name);

/* derived names: the device makes a vertex or a pixel shader of the code */
void FUN_01325f10(JsDevice *device, const void *code, u64 size, JsUnknown **shader);
void FUN_0131e9d0(JsDevice *device, const void *code, u64 size, JsUnknown **shader);

/* derived name: the defines a key stands for, in a vertex (0) or a pixel (1)
 * shader, with the variant's name if it has one */
void FUN_00bcd770(ShaderDefines *defines, int pixel, const ShaderKey *key, const char *variantName);

/* derived names: the particle's kind in a key's flags (0xbd0d3d) */
enum { PARTICLE_POLYGON = 0x4000, PARTICLE_POLYLINE = 0x8000, PARTICLE_RIPPLE = 0x10000 };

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

/* derived names: a particle's vertex and pixel shaders read from the shader
 * cache ("data_trico/ps4_shader_cache/particle/vs_<name>_<flags>.sb" and
 * "ps_...") and made by the device, replacing the pair's; 0 when a file does
 * not read */
// NONMATCHING: 72/186 by index, .978 aligned, 783 bytes against 790: around the first slot's release the
// base moves the new vertex shader from r13 to rbx and back (0xbd0e6f, 0xbd0e9a) and keeps the old
// object's count in r13, where this build has the count in rbx; and `mov rbx, r15` comes after the last
// exchange (0xbd0f6a), not before it, as in FUN_00bd1030.
int FUN_00bd0d10(CompiledShader *shader) /* derived name */
{
    const ShaderKey &key = shader->key;
    const char *name;
    if (key.materialFlags & PARTICLE_POLYGON)
        name = "CustomPolygonParticles";
    else if (key.materialFlags & PARTICLE_POLYLINE)
        name = "CustomPolyLineParticles";
    else if (key.materialFlags & PARTICLE_RIPPLE)
        name = "RippleParticles";
    else
        name = "CustomParticles";

    ShaderDefines defines;
    JsDevice *device = D_5835fb0->device;
    char vertexPath[0x400];
    char pixelPath[0x400];
    sprintf(vertexPath, "data_trico/ps4_shader_cache/particle/vs_%s_%08x.sb", name,
            key.materialFlags);
    sprintf(pixelPath, "data_trico/ps4_shader_cache/particle/ps_%s_%08x.sb", name,
            key.materialFlags);
    Object0139e050 *vertexCode = D_5adac90(vertexPath);
    Object0139e050 *pixelCode = D_5adac90(pixelPath);
    if (vertexCode == nullptr || pixelCode == nullptr) {
        printf("load_error particle shader %s ( or psh )\n", vertexPath);
        if (vertexCode)
            vertexCode->Release();
        if (pixelCode)
            pixelCode->Release();
        return 0;
    }

    JsUnknown *vertex = createVertexShader(device, vertexCode);
    JsUnknown *pixel = createPixelShader(device, pixelCode);
    shader->vertex.set(vertex);
    shader->pixel.set(pixel);
    FUN_00bcd770(&defines, 0, &key, nullptr);
    defines.clear();
    FUN_00bcd770(&defines, 1, &key, nullptr);
    vertexCode->Release();
    pixelCode->Release();
    return 1;
}

/* derived name: the shader's file in the shader cache, for one stage */
static inline void makeShaderPath(char *path, size_t size, const char *stage,
                                  const CompiledShader *shader) /* derived name */
{
    snprintf(path, size, "%s/material/%s_%s_%08x_m%08x_%08x_ex%08x.sb",
             "data_trico/ps4_shader_cache", shader->label, stage, shader->key.variant,
             shader->key.materialFlags, shader->key.options, shader->key.extraFlags);
}

/* derived names: a material's vertex and pixel shaders read from the shader
 * cache ("data_trico/ps4_shader_cache/material/<label>_vs_<variant>_m<flags>_
 * <options>_ex<stream flags>.sb" and "<label>_ps_...") and made by the device,
 * replacing the pair's; 0 when a file does not read. The defines and the text
 * made of them are not used after (the retail build compiles no shader) */
// NONMATCHING: 238/243, 1097 bytes as the base. Left, two places of a reload: `mov rbx, [rbp-0x3468]`
// after the last exchange (0xbd1367), not before it, and `mov rdi, [rbp-0x3458]` before the -1 at
// 0xbd13fb, not after it.
int FUN_00bd1030(CompiledShader *shader) /* derived name */
{
    ShaderDefines defines;
    JsDevice *device = D_5835fb0->device;
    char vertexPath[0x400];
    char pixelPath[0x400];
    char name[0x400];
    makeShaderPath(vertexPath, sizeof(vertexPath), "vs", shader);
    makeShaderPath(pixelPath, sizeof(pixelPath), "ps", shader);
    sprintf(name, "material/%s", shader->label);
    Object0139e050 *vertexCode = D_5adac90(vertexPath);
    Object0139e050 *pixelCode = D_5adac90(pixelPath);
    if (vertexCode == nullptr || pixelCode == nullptr) {
        defines.clear();
        FUN_00bcd770(&defines, 0, &shader->key, shader->variantName);
        defines.clear();
        FUN_00bcd770(&defines, 1, &shader->key, shader->variantName);
        if (vertexCode)
            vertexCode->Release();
        if (pixelCode)
            pixelCode->Release();
        return 0;
    }

    JsUnknown *vertex = createVertexShader(device, vertexCode);
    JsUnknown *pixel = createPixelShader(device, pixelCode);
    shader->vertex.set(vertex);
    shader->pixel.set(pixel);
    FUN_00bcd770(&defines, 0, &shader->key, shader->variantName);
    defines.clear();
    FUN_00bcd770(&defines, 1, &shader->key, shader->variantName);

    enum { TEXT_SIZE = 0x400 }; /* derived name */

    char text[TEXT_SIZE];
    u32 length = snprintf(text, TEXT_SIZE, "%s;", shader->name);
    for (u32 i = 0; i < 32; ++i) {
        if (defines.defines[i].name == nullptr)
            break;
        length += snprintf(text + length, TEXT_SIZE - length, "%s=%s", defines.defines[i].name,
                           defines.defines[i].value);
    }
    vertexCode->Release();
    pixelCode->Release();
    return 1;
}
