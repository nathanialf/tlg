/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00d6eeb0.h"
#include "tlg_game_object016b8b70.h"
#include "tlg_game_object016bda38.h"

/* FUN_00c9ac00 (tlg_game_object016b8b70.h) */
// NONMATCHING: module probe 620/624, size equal: the base stores +0x9c..+0xbb as one ymm and +0xbc..+0xcb
// as one xmm; here the SLP vectorizer's chunk of 16 stores ends at +0xa8 (+0x9c xmm, +0xac ymm)
Object016b8b70::Object016b8b70(const Name &name) : Object016ba268(name), unknown1e0(0)
{
    Member05938c40_38 *defaults = D_5938c40->unknown38;
    reference50.set(defaults->unknown30);
    reference58.set(defaults->unknown50);
    reference60.set(defaults->unknown48);
    reference68.set(defaults->unknown30);
    reference70.set(defaults->unknown38);
    reference78.set(defaults->unknown38);
    reference80.set(defaults->unknown50);
    reference88.set(defaults->unknown38);
    unknownf0[0] = 1.0f;
    unknownf0[1] = 1.0f;
    unknownf0[2] = 0.0f;
    unknownf0[3] = 0.0f;
    unknownf0[4] = 1.0f;
    unknownf0[5] = 1.0f;
    unknownf0[6] = 0.0f;
    unknownf0[7] = 0.0f;
    unknown150 = 1.0f;
    unknown154 = 0;
    unknownd0 = 0;
    unknown130 = _mm_setzero_ps();
    unknown140 = _mm_set1_ps(1.0f);
    weight98.index = -1;
    weight98.weight = 1.0f;
    unknowna0[0] = 0.04f;
    unknowna0[1] = 1.0f;
    unknowna0[2] = 1.0f;
    unknowna0[3] = 1.0f;
    unknowna0[4] = 0.5f;
    unknowna0[5] = 0.3f;
    unknowna0[6] = 0.05f;
    unknownbc[0] = 0.0f;
    unknownbc[1] = -1.0f;
    unknownbc[2] = 0.0f;
    unknownbc[3] = 0.0f;
    unknowncc = 0;
    unknownd4[0] = 0.0f;
    unknownd4[1] = 0.0f;
    unknownd4[2] = 0.0f;
    unknownd4[3] = 0.0f;
    unknowne4 = 0;
    blendType = 0;
    renderPass = 0;
    renderPriority = 0;
    shaderFlags = 0;
    unknown168 = 0;
    customParamArray.clear();
    customTextures.clear();
    customTextureUsage = 1;
    weight1a8.index = -1;
    weight1a8.weight = 1.0f;
    weight1b0.index = -1;
    weight1b0.weight = 1.0f;
    unknown1b8 = 0;
    number = 0xffffffff;
    unknown1c0 = 0.04f;
    unknown1c4 = 1.0f;
    unknown1c8 = 1.0f;
    compiled = 0;
    unknown1e4 = 0;
}

/* _ZN14Object016b8b70D1Ev, the complete destructor (tlg_game_object016b8b70.h):
 * the object taken out of the table at 0x593b140 under its lock, the last
 * entry moved into its place and given its number; the members'
 * destructors and the base's follow. FUN_00c9bef0, slot 1, is the deleting
 * one. */
/* The number is read once: the base keeps it in eax across the store of the
 * last entry into its slot (0xc9b7f3 to 0xc9b805). The array at +0x190 is
 * torn down by the shared destructor (0x134f620) and the block at +0x178
 * released in line where the link sees their units (leaf_0134f620.cpp,
 * leaf_00ebf3f0.cpp). */
Object016b8b70::~Object016b8b70()
{
    D_593b138.lock();
    const u32 index = number;
    if (index != 0xffffffff) {
        const u32 last = D_593b13c - 1;
        if (index < last) {
            D_593b140[index] = D_593b140[last];
            D_593b140[last]->number = index;
        }
        D_593b13c = last;
        D_593b140[last] = nullptr;
    }
    D_593b138.unlock();
}
