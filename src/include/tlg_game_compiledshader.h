/* src/include/tlg_game_compiledshader.h: the shader pairs the renderer's
 * shader cache makes and a material keeps (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_COMPILEDSHADER_H
#define TLG_GAME_COMPILEDSHADER_H

#include "tlg_game_shared.h"
#include "tlg_types.h"

/* derived names: one shader of the cache: a word its maker clears (0xbd0ea9,
 * 0xbd0ef2) and the render object, held with one reference. set() takes the
 * object as it is, the caller raises its count where it is shared
 * (0xbd0a07, 0xbd0a14) */
class ShaderSlot /* derived name */
{
  public:
    ShaderSlot() : object(0) {}

    ~ShaderSlot()
    {
        reset();
    }

    void reset() /* derived name */
    {
        releaseAndClear(object);
    }

    void set(const ShaderSlot &other) /* derived name */
    {
        reset();
        object = other.object;
        value = other.value;
    }

    void set(JsUnknown *created) /* derived name: a new object, taken over (0xbd0e58) */
    {
        reset();
        object = created;
        value = 0;
    }

    u64 value;         /* +0x0 */
    JsUnknown *object; /* +0x8 */
};

/* derived names: what tells one compiled shader from another, in the order
 * of its file's name ("%s/material/%s_%s_%08x_m%08x_%08x_ex%08x.sb" at
 * 0x15b044b, FUN_00bd1030: the variant, then `m` with the material's flags,
 * the options and `ex` with the stream flags); FUN_00bd0d10 is given its
 * address */
struct ShaderKey { /* derived name */

    ShaderKey() : materialFlags(0), options(0) {} /* the two zeroed at 0xbc5298 */

    bool matches(u32 flags, u32 wanted, u32 extra, u32 hash) const /* derived name */
    {
        return materialFlags == flags && options == wanted && extraFlags == extra &&
               variant == hash;
    }

    /* field by field (0xbc52cc to 0xbc52d6): a copy of a whole key would
     * leave no zero store of the constructor's under it */
    void set(u32 flags, u32 wanted, u32 extra, u32 hash) /* derived name */
    {
        materialFlags = flags;
        options = wanted;
        extraFlags = extra;
        variant = hash;
    }

    u32 materialFlags; /* +0x0 */
    u32 options;       /* +0x4 */
    u32 extraFlags;    /* +0x8 */
    u32 variant;       /* +0xc: the FNV-1a hash of the shader's or the variant's name */
};

/* derived names: a vertex and a pixel shader compiled for a key (0xf8 bytes,
 * `mov edi, 0xf8` at 0xbc5273), with the names it was asked for */
struct CompiledShader { /* derived name */

    CompiledShader() : variantName(), name(), label() {}

    ShaderSlot vertex;      /* +0x0 */
    ShaderSlot pixel;       /* +0x10 */
    ShaderKey key;          /* +0x20 */
    int entry;              /* +0x30: its variant's place in the cache's list, or -1 */
    char variantName[0x40]; /* +0x34 */
    char name[0x40];        /* +0x74 */
    char label[0x40];       /* +0xb4: "name_variant", or the name alone */
};

#endif
