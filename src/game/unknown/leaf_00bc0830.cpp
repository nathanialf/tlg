/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b7148.h"

/* derived name: a sampler state made from a description into a reference */
static void createSampler(JsUnknown **state, int filter, int address, float mipLodBias,
                          u32 maxAnisotropy, int comparisonFunc, float maxLod)
{
    JsSamplerDesc desc(filter, address, mipLodBias, maxAnisotropy, comparisonFunc, maxLod);
    FUN_01320fe0(&desc, state);
}

/* derived names: the ten sampler states made into the references at
 * +0x3b70 to +0x3bb8: point and trilinear ones over two address modes, four
 * after the two quality sets of the settings at +0x130, one with its own
 * address mode and one with a comparison */
void Object016b7148::createSamplers()
{
    createSampler(&shared3b70, 0, 2, 0.0f, 1, 1, FLT_MAX);
    createSampler(&shared3b78, 0, 0, 0.0f, 1, 1, FLT_MAX);
    createSampler(&shared3b80, 7, 2, 0.0f, 1, 1, FLT_MAX);
    createSampler(&shared3b88, 7, 0, 0.0f, 1, 1, FLT_MAX);
    createSampler(&shared3b90, (held130.get()->flags24 & 2 ? 8 : 7), 2, held130.get()->mipLodBiasB,
                  held130.get()->maxAnisotropyB, 1, held130.get()->maxLodB);
    createSampler(&shared3b98, (held130.get()->flags24 & 2 ? 8 : 7), 0, held130.get()->mipLodBiasB,
                  held130.get()->maxAnisotropyB, 1, held130.get()->maxLodB);
    createSampler(&shared3ba0, (held130.get()->flags24 & 1 ? 8 : 7), 2, held130.get()->mipLodBiasA,
                  held130.get()->maxAnisotropyA, 1, held130.get()->maxLodA);
    createSampler(&shared3ba8, (held130.get()->flags24 & 1 ? 8 : 7), 0, held130.get()->mipLodBiasA,
                  held130.get()->maxAnisotropyA, 1, held130.get()->maxLodA);
    createSampler(&shared3bb0, 7, 1, 0.0f, 1, 1, FLT_MAX);
    createSampler(&shared3bb8, 16, 2, 0.0f, 1, 4, FLT_MAX);
}
