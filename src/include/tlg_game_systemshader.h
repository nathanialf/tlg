/* src/include/tlg_game_systemshader.h: the shaders of the renderer's own
 * passes, read from the shader cache's system directory (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_SYSTEMSHADER_H
#define TLG_GAME_SYSTEMSHADER_H

#include "tlg_types.h"

#include "tlg_game_compiledshader.h"
#include "tlg_game_shaderdefines.h"

/* derived names: the fill of a setup that names none: no defines */
void FUN_00bd2cd0(ShaderDefines *defines, u32 options); /* derived name */

/* derived names: how a system shader's defines are made, and the options its
 * file name carries (16 bytes, copied whole at 0xbd1968) */
struct SystemShaderSetup { /* derived name */

    /* the entry has no vertex shader (0xbd1586; set at 0xbb3ce3) */
    enum { NO_VERTEX_SHADER = 1 }; /* derived name */

    /* the arguments read in this order (0xbd18f7, 0xbd18fc); an entry's own
     * starts with the defaults, stored over its zeroed bytes (0xbd193c) */
    SystemShaderSetup(u32 options = 0, u32 flags = 0,
                      void (*fill)(ShaderDefines *defines, u32 options) = FUN_00bd2cd0)
        : fill(fill), options(options), flags(flags)
    {
    }

    void (*fill)(ShaderDefines *defines, u32 options); /* +0x0 */
    u32 options;                                       /* +0x8 */
    u32 flags;                                         /* +0xc */
};

/* derived names: the shaders made for one set of options (0x48 bytes,
 * `mov edi, 0x48` at 0xbd1900): a pass's vertex, pixel and compute shaders,
 * or the compute shader alone (FUN_00bd1e00) */
struct SystemShader {        /* derived name */
    ShaderSlot vertex;       /* +0x0 */
    ShaderSlot pixel;        /* +0x10 */
    ShaderSlot compute;      /* +0x20 */
    u32 status;              /* +0x30: 1 when the load failed (the caller's) */
    SystemShaderSetup setup; /* +0x38 */
};

/* derived names: the three shaders of a pass, or its compute shader alone,
 * read from the shader cache and made (leaf_00bd1e00.cpp); 0 when a file
 * does not read */
int FUN_00bd1480(const char *name, const char *profile, SystemShaderSetup *setup,
                 SystemShader *entry); /* derived name */
int FUN_00bd1e00(const char *name, const char *profile, SystemShaderSetup *setup,
                 SystemShader *entry); /* derived name */

#endif
