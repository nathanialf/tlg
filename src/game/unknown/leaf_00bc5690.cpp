/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_object016b8b70.h"
#include "tlg_game_object016d06d0.h"
#include "tlg_game_shadercache.h"
#include "tlg_libc.h"
#include "tlg_sce_kernel.h"

/* derived name: the type of Object016b91f0 (ParticleMaterialDefinition) */
extern Type00503fb0 *D_5945a58;

/* derived name: the 32-bit FNV-1a hash of a string (offset basis
 * 0x811c9dc5, prime 0x1000193), each char sign-extended */
static inline u32 hashString(const char *string)
{
    u32 hash = 0x811c9dc5;
    const u32 length = strlen(string);
    for (u32 i = 0; i < length; ++i)
        hash = (hash ^ string[i]) * 0x1000193;
    return hash;
}

/* derived name: a shader not compiled yet, under its key and its names */
static inline CompiledShader *makeShader(u32 materialFlags, u32 options, u32 extraFlags, u32 hash,
                                         const Name &variant, const char *name, const char *label)
{
    CompiledShader *shader = new CompiledShader;
    shader->key.set(materialFlags, options, extraFlags, hash);
    strlcpy(shader->variantName, variant.string(), sizeof shader->variantName);
    strlcpy(shader->name, name, sizeof shader->name);
    strlcpy(shader->label, label, sizeof shader->label);
    return shader;
}

/* FUN_00bc4ed0: the shaders a material is drawn with: the ones it was last
 * drawn with when the key is the same, else the compiled ones with the key,
 * else new ones: compiled at once when `immediate` is set, or left for the
 * cache's thread, null returned until they are ready */
// NONMATCHING: 427/434, 1969 bytes as the base (its thread flag in the linker's form). Left, one
// scheduling decision at 0xbc5256: before the first unlock the base keeps the shared constant 1 of the
// second lock above the exchange (`xor esi, esi; mov eax, 1; mov edx, [rbp+0x10]; mov ecx, 1; lock
// cmpxchg`), this build's pre-RA scheduler puts it below, so the 0 takes ecx; and the reload of the
// cache before the second lock (0xbc5350) comes one instruction early.
CompiledShader *ShaderCache::FUN_00bc4ed0(Object016b8b70 *material, u32 options, u32 streamFlags,
                                          u32 extraFlags, const Name &variant, int immediate)
{
    const u32 materialFlags = material->shaderFlags;
    const int particle = material->type == D_5945a58;
    options |= streamFlags | (particle ? 0x200 : 0);
    if (material->renderPass == 2) { /* Forward */
        options = (options & ~0x10) | 0x80;
    } else {
        if (material->renderPass == 4) /* Emissive */
            options |= 0x20;
        if (material->renderPass == 3) /* Transparent */
            options |= 0x8080;
    }
    if (material->blendType != 0)
        options |= 0x20000000;

    const char *name = "GBufferTemplate";
    u32 hash = 0;
    const Object016d06d0 *custom =
        static_cast<const Object016d06d0 *>(material->CustomShader.get());
    if (custom && custom->path.index) {
        if (const char *path = custom->path.string()) {
            name = path;
            hash = hashString(path);
        }
    }
    const char *label = name;
    char text[0x80];
    if (variant.index) {
        sprintf(text, "%s_%s", name, variant.string());
        label = text;
        hash = hashString(variant.string());
    }

    extraFlags &= 0xffff;
    if (material->compiled &&
        material->compiled->key.matches(materialFlags, options, extraFlags, hash))
        return material->compiled;

    shaders.lock.lock();
    for (unsigned i = 0; i < shaders.size(); ++i) {
        CompiledShader *shader = shaders.at(i);
        if (shader->key.matches(materialFlags, options, extraFlags, hash)) {
            material->compiled = shader;
            shaders.lock.unlock();
            return shader;
        }
    }
    shaders.lock.unlock();

    if (immediate) {
        CompiledShader *shader =
            makeShader(materialFlags, options, extraFlags, hash, variant, name, label);
        material->compiled = shader;
        FUN_00bd08f0(shader, particle);
        return shader;
    }

    jobs.lock.lock();
    for (unsigned i = 0; i < jobs.size(); ++i) {
        if (jobs.at(i).shader->key.matches(materialFlags, options, extraFlags, hash)) {
            jobs.lock.unlock();
            return 0;
        }
    }
    jobs.push(ShaderJob(makeShader(materialFlags, options, extraFlags, hash, variant, name, label),
                        particle));
    jobs.lock.unlock();
    sceKernelSignalSema(wake, 1);
    return 0;
}

/* FUN_00bc5690: every shared object dropped, the records deleted and their
 * arrays given back, then the thread woken a last time, waited for and its
 * semaphores deleted */
void ShaderCache::release()
{
    for (int i = 0; i < 79; ++i) {
        vertexShaders[i].reset();
        shared1598[i].reset();
    }
    for (int i = 0; i < 112; ++i)
        pixelShaders[i].reset();
    for (int i = 0; i < 134; ++i)
        shadersbf8[i].reset();
    for (unsigned i = 0; i < shaders.size(); ++i)
        delete shaders.at(i);
    shaders.clear();
    for (unsigned i = 0; i < shaders1848.size(); ++i)
        delete shaders1848.at(i);
    shaders1848.clear();
    for (unsigned i = 0; i < records18b0.size(); ++i)
        delete records18b0.at(i);
    records18b0.clear();
    for (int i = 0; i < 4; ++i) {
        Array01343a80<Record00bc5bd4 *> &records = pools1480[i].records18;
        for (unsigned j = 0; j < records.size(); ++j)
            delete records.at(j);
        records.clear();
    }
    for (unsigned i = 0; i < pool1560.records18.size(); ++i)
        delete pool1560.records18.at(i);
    pool1560.records18.clear();
    for (unsigned i = 0; i < entries1810.size(); ++i) {
        if (void *block = entries1810.at(i).block8)
            FUN_00ebf3f0(block);
    }
    entries1810.clear();
    if (running) {
        running = 0;
        sceKernelSignalSema(wake, 1);
        sceKernelWaitSema(done, 1, 0);
        if (wake) {
            sceKernelDeleteSema(wake);
            wake = 0;
        }
        if (done) {
            sceKernelDeleteSema(done);
            done = 0;
        }
    }
}

/* FUN_00bc5fc0: the cache's thread (FUN_00c32940 hands it to the thread's
 * maker with the cache as its argument, 0xc3622e): the first job compiled
 * and taken off at each signal, until the cache is let go */
void ShaderCache::CompileShader(void *argument)
{
    ShaderCache *cache = static_cast<ShaderCache *>(argument);
    sceKernelWaitSema(cache->wake, 1, 0);
    while (cache->running) {
        cache->jobs.lock.lock();
        const ShaderJob job = cache->jobs.at(0);
        cache->jobs.lock.unlock();
        cache->FUN_00bd08f0(job.shader, job.particle);
        cache->jobs.lock.lock();
        cache->jobs.removeAt(0);
        if (cache->jobs.size() == 0)
            cache->jobs.clearOwned();
        cache->jobs.lock.unlock();
        sceKernelWaitSema(cache->wake, 1, 0);
    }
    sceKernelSignalSema(cache->done, 1);
}
