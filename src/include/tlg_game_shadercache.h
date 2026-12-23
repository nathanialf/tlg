/* src/include/tlg_game_shadercache.h: the renderer's shader cache (game
 * region; docs/TARGETS.md). The class's name is the one its two semaphores
 * and its thread are made under ("ShaderCache::Compile" at 0x15aeac1,
 * "ShaderCache::Terminate" at 0x15aead6, "ShaderCache::CompileShader" at
 * 0x15aeaed, all in FUN_00c32940); every other name here is derived. */
#ifndef TLG_GAME_SHADERCACHE_H
#define TLG_GAME_SHADERCACHE_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_compiledshader.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_game_jsunknown.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b8b70.h"
#include "tlg_game_object016c8208.h"
#include "tlg_game_shared.h"
#include "tlg_game_systemshader.h"
#include "tlg_sce_kernel.h"

/* derived names: records of one of the cache's arrays, each deleted by
 * release(): three shaders with a name (0xbc5a3a: the name, then the objects
 * from the last to the first) */
struct Record00bc5a3a { /* derived name */
    ShaderSlot first0;
    ShaderSlot second10; /* +0x10 */
    ShaderSlot third20;  /* +0x20 */
    u8 unknown30[0x18];
    Name name48; /* +0x48 */
};

/* derived names: an entry of 0x58 bytes (`imul rax, rax, 0x58` at
 * 0xbc5e7a) with a block of its own */
struct Entry00bc5e7a { /* derived name */
    u64 unknown0;
    void *block8; /* +0x8 */
    u8 unknown10[0x48];
};

/* derived names: a pass's shaders, one entry for each set of options it was
 * asked for (0x38 bytes, `imul rax, rax, 0x38` at 0xbc5b94), read from the
 * files of its name and profile, and the cache's own shaders bound where
 * they are missing (FUN_00bd1860) */
struct Pool00bc5b90 { /* derived name */
    u8 unknown0[0x8];
    const char *name;                        /* +0x8 */
    const char *profile;                     /* +0x10 */
    Array01343a80<SystemShader *> records18; /* +0x18 */
    u32 vertexShader;                        /* +0x30: into the cache's vertexShaders */
    u32 pixelShader;                         /* +0x34: into its pixelShaders */
};

/* derived names: a variant the cache has compiled a shader for: its name's
 * FNV-1a hash and its label's Name (FUN_00bd08f0 looks one up by its hash,
 * 0xbd0a53, and appends the ones it does not find, 0xbd0b06) */
struct Record0139e890 { /* derived name */

    bool operator==(u32 other) const
    {
        return hash == other;
    }

    u32 hash;  /* +0x0 */
    Name name; /* +0x4 */
};

/* derived names: a shader left for the cache's thread to compile */
struct ShaderJob { /* derived name */

    ShaderJob(CompiledShader *shader, int particle) : shader(shader), particle(particle) {}

    CompiledShader *shader; /* +0x0 */
    int particle;           /* +0x8 */
};

/* The object at +0x3e8 of the renderer (Object016b7148, whose destructor
 * FUN_00b8e610 calls release() before the members' own destructors, `lea
 * rdi, [r15+0x3e8]` at 0xb8fb77 and 0xb90c20), which the pointer at
 * 0x58b6240 names: the shared shaders by index, the ones compiled for
 * materials, and the thread that compiles them */
class ShaderCache
{
  public:
    CompiledShader *FUN_00bc4ed0(Object016b8b70 *material, u32 options, u32 streamFlags,
                                 u32 extraFlags, const Name &variant,
                                 int immediate); /* derived name */
    void release();                              /* derived name */
    void FUN_00bd1860(JsDeviceContext *context, u32 pass,
                      const SystemShaderSetup *setup); /* derived name */
    static void CompileShader(void *argument);

    /* the semaphores and the thread made (func_00c32940.cpp: in line at the
     * one place that calls it, the pointer read once, 0xc361c2) */
    void start(); /* derived name */

  private:
    /* the shader read from its files by FUN_00bd0d10 or FUN_00bd1030, or given
     * the cache's own where they are missing, and entered in `shaders` */
    void FUN_00bd08f0(CompiledShader *shader, int particle); /* derived name */

    /* derived names: a pass's shaders bound: the entry's, its vertex shader
     * the cache's own where the setup leaves it out, or both the cache's */
    void bind(JsDeviceContext *context, u32 pass, const SystemShaderSetup *setup,
              const SystemShader *shader) const
    {
        const ShaderSlot &vertex = setup->flags & SystemShaderSetup::NO_VERTEX_SHADER
                                       ? vertexShaders[pools1480[pass].vertexShader]
                                       : shader->vertex;
        context->setUnknown4698(vertex.object);
        context->setUnknown4690(shader->pixel.object);
    }

    void bindOwn(JsDeviceContext *context, u32 pass) const
    {
        context->setUnknown4698(vertexShaders[pools1480[pass].vertexShader].object);
        context->setUnknown4690(pixelShaders[pools1480[pass].pixelShader].object);
    }

    u8 unknown0[0x8];
    ShaderSlot vertexShaders[79]; /* +0x8 */
    ShaderSlot pixelShaders[112]; /* +0x4f8 */
    ShaderSlot shadersbf8[134];   /* +0xbf8 */
    u8 unknown1458[0x28];
    Pool00bc5b90 pools1480[4];                   /* +0x1480 */
    Pool00bc5b90 pool1560;                       /* +0x1560 */
    SharedRef00901550<JsUnknown> shared1598[79]; /* +0x1598 */
    Array01343a80<Entry00bc5e7a> entries1810;    /* +0x1810 */
    u8 unknown1828[0x8];
    Array01343a80<CompiledShader *> shaders;     /* +0x1830 */
    Array01343a80<CompiledShader *> shaders1848; /* +0x1848: not traced beyond release() */
    SceKernelSema wake; /* +0x1860 */            /* derived name */
    SceKernelSema done; /* +0x1868 */            /* derived name */
    int running; /* +0x1870 */                   /* derived name */
    u8 unknown1874[0x4];
    Array01343a80<ShaderJob> jobs; /* +0x1878 */
    pthread_t thread; /* +0x1890: "ShaderCache::CompileShader"'s (0xc36250); derived name */
    Array05943280<Record0139e890> variants;      /* +0x1898 */
    Array01343a80<Record00bc5a3a *> records18b0; /* +0x18b0 */
};

/* the renderer's cache, set where the renderer is made */
extern ShaderCache *D_58b6240; /* derived name */

/* the shaders of particles and of materials read from their files; 0 when
 * one is missing (leaf_00bd0d10.cpp) */
int FUN_00bd0d10(CompiledShader *shader); /* derived name */
int FUN_00bd1030(CompiledShader *shader); /* derived name */

#endif
