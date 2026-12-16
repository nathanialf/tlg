/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_jsdesc.h"
#include "tlg_game_object016bd420.h"

/* derived name: a user of the instance gone (called at 0xdfca43): the count
 * taken down, and the instance deleted and forgotten once the last user of
 * it has gone */
void FUN_00df3a10(Manager00df3a10 *manager)
{
    if (!manager)
        return;
    --D_598c5fc;
    if (D_598c4c0 == manager && D_598c5fc == 0) {
        delete manager;
        D_598c4c0 = 0;
    }
}

struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2c8];
    JsDevice *unknown2c8; /* +0x2c8 */
};

extern Object05835fb0 *D_5835fb0;

/* derived name: a texture made from a size and its pixels (not traced): the
 * format index (0x36) first of the arguments on the stack (`mov r10d, [rbp+0x10]`,
 * looked up in a table of 0x5d entries), the pixels third; nonzero when made */
int FUN_00bd86d0(Object016b7840 *texture, u32 width, u32 height, u32 depth, int unknown4,
                 int unknown5, int format, int unknown7, const void *pixels, int unknown9,
                 int unknown10, const void *unknown11, int unknown12); /* derived name */

/* FUN_00df3b10 */
// NONMATCHING: 9/121, 469 bytes against 579, three compiles (round 1115D). Residual: (1) the volume's
// clearing: here LoopIdiom makes the three loops one memset of 0x90000 (also with u32 indices); the
// base keeps the loops, the x loop vectorized to four 32-byte stores per row (two 8-bit channels
// stored apiece kept the loops but not the vectorizing: `mov word` per texel); (2) the instance read
// once and kept for the return on the found path, read again at the end of the making (GVN's load PRE
// with one unavailable predecessor: the making's two ends join before the return in the base); (3) the
// constructor's two clears in the base's order ([0x10,0x88) first, here the list's first).
/* derived name: a user of the instance come (the counterpart of
 * FUN_00df3a10): the instance made the first time, its 64 x 36 x 128 volume
 * of 16-bit texels made cleared and turned into a texture and, once that is
 * made, a 112-byte buffer made at +0x80; the count of users raised */
Manager00df3a10 *FUN_00df3b10()
{
    if (!D_598c4c0) {
        Manager00df3a10 *manager = new Manager00df3a10;
        D_598c4c0 = manager;
        manager->width = 64;
        manager->height = 36;
        manager->depth = 128;
        u16 *texels = new u16[64 * 36 * 128];
        for (int z = 0; z < 128; ++z) {
            for (int y = 0; y < 36; ++y) {
                for (int x = 0; x < 64; ++x)
                    texels[(z * 36 + y) * 64 + x] = 0;
            }
        }
        Object016b7840 *texture = new Object016b7840;
        if (FUN_00bd86d0(texture, manager->width, manager->height, manager->depth, 1, 0x80, 0x36, 0,
                         texels, 1, 1, 0, 0)) {
            manager->texture90 = texture;
            manager->unknownd0 = -1.0f;
            delete[] texels;
            manager->unknown10 = _mm_setzero_ps();
            JsBufferDesc desc;
            desc.ByteWidth = 112;
            desc.Usage = JS_USAGE_DEFAULT;
            desc.BindFlags = 4;
            desc.CPUAccessFlags = 0;
            desc.MiscFlags = 0;
            desc.StructureByteStride = 0;
            FUN_012ff2f0(D_5835fb0->unknown2c8, &desc, 0, &manager->shared80);
        }
    }
    ++D_598c5fc;
    return D_598c4c0;
}
