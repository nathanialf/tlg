/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"

#include "tlg_game_jsdesc.h"
#include "tlg_game_object0139e050.h"

/* derived names: a shader's defines, pairs of a name and a value, the list
 * empty when the first name is null; the count after them (+0x2400) */
struct ShaderDefine00bd1e00 { /* derived name */
    const char *name;
    const char *value;
};

struct ShaderDefines00bd1e00 { /* derived name */

    ShaderDefines00bd1e00()
    {
        count = 0;
        defines[0].name = nullptr;
        defines[0].value = nullptr;
    }

    ShaderDefine00bd1e00 defines[576];
    u32 count; /* +0x2400 */
};

/* derived names: how an entry's defines are made and the hash its file name
 * carries */
struct ShaderSetup00bd1e00 {                                /* derived name */
    void (*fill)(ShaderDefines00bd1e00 *defines, u32 hash); /* +0x0 */
    u32 hash;                                               /* +0x8 */
};

/* derived names: one compute shader of FUN_00bc62a0's owner (the table at
 * +0x1578 of the owner, +0x20 tested before the load) */
struct ShaderEntry00bd1e00 { /* derived name */
    u8 unknown0[0x20];
    void *pending;             /* +0x20: cleared once loaded */
    JsUnknown *shader;         /* +0x28 */
    u32 status;                /* +0x30: 1 when the load failed (the caller's) */
    ShaderSetup00bd1e00 setup; /* +0x38 */

    /* the entry's shader replaced, the old one released first */
    void setShader(JsUnknown *created) /* derived name */
    {
        if (shader) {
            shader->Release();
            shader = nullptr;
        }
        shader = created;
    }
};

/* derived names: the renderer (the object at 0x5835fb0), its device at
 * +0x2c8 */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2c8];
    Device012ff2f0 *device; /* +0x2c8 */
};

extern Object05835fb0 *D_5835fb0;
/* derived name: the renderer's file reader (CreateBlob, set by CreateDevice) */
extern Object0139e050 *(*D_5adac90)(const char *name);

/* derived name: the device makes a compute shader of the code */
void FUN_01303ee0(Device012ff2f0 *device, const void *code, u64 size, JsUnknown **shader);

/* derived names: the compute shader of the entry read from the shader cache
 * ("data_trico/ps4_shader_cache/system/cs_<name>_<profile>_<hash>.sb") and
 * made by the device, replacing the entry's; 0 when the file does not read */
int FUN_00bd1e00(const char *name, const char *profile, ShaderSetup00bd1e00 *setup,
                 ShaderEntry00bd1e00 *entry) /* derived name */
{
    ShaderDefines00bd1e00 defines;
    setup->fill(&defines, setup->hash);
    Device012ff2f0 *device = D_5835fb0->device;
    char path[0x400];
    snprintf(path, sizeof(path) - 1, "%s/system/%s_%s_%s_%08x.sb", "data_trico/ps4_shader_cache",
             "cs", name, profile, setup->hash);
    Object0139e050 *blob = D_5adac90(path);
    if (blob == nullptr)
        return 0;
    JsUnknown *shader = nullptr;
    FUN_01303ee0(device, blob->data, blob->size, &shader);
    entry->setShader(shader);
    entry->pending = nullptr;
    blob->Release();
    return 1;
}
