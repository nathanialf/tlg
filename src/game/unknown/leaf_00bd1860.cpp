/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_shadercache.h"

/* derived names: a pass's shaders bound for the options of its setup, the
 * ones the pass does not read left out of the search: the entry made for
 * them before, or a new one read from the cache's files, kept when it
 * loads; without one the cache's own shaders are bound */
void ShaderCache::FUN_00bd1860(JsDeviceContext *context, u32 pass, const SystemShaderSetup *setup)
{
    u32 options = setup->options;
    switch (pass) {
    case 0:
        options &= 0x1f0;
        break;
    case 1:
        options &= 0x87;
        break;
    case 2:
        options &= 0x8e;
        break;
    case 3:
        options &= 0xa0;
        break;
    }

    Pool00bc5b90 &pool = pools1480[pass];
    for (unsigned i = 0; i < pool.records18.size(); ++i) {
        SystemShader *shader = pool.records18.at(i);
        if (shader->setup.options == options) {
            if (shader->status)
                bindOwn(context, pass);
            else
                bind(context, pass, setup, shader);
            return;
        }
    }

    SystemShaderSetup used(options, setup->flags, setup->fill);
    SystemShader *shader = new SystemShader();
    if (!FUN_00bd1480(pool.name, pool.profile, &used, shader)) {
        delete shader;
        bindOwn(context, pass);
        return;
    }
    shader->status = 0;
    shader->setup = used;
    pool.records18.push(shader);
    bind(context, pass, setup, shader);
}
