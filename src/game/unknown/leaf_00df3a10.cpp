/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_list0138c3b0.h"
#include "tlg_game_object016b7840.h"
#include "tlg_game_shared.h"
#include "tlg_simd.h"

/* derived names: the one instance of a class held at D_598c4c0 with a
 * count of its users at D_598c5fc, 0xe0 bytes (FUN_00df3b10): a volume's
 * size at +0x0, a shared buffer at +0x80, the volume's texture at +0x90 and
 * a list at +0x98 (FUN_00df3830 adds the objects it makes to it through
 * 0x13c89e0). Its constructor clears +0x10 to +0x88 (one 0x78-byte clear)
 * and makes the list empty; the texture and +0xd0 are left to the maker.
 * Its destructor drops the texture, empties the list, then the members go
 * last first (the list's block, the shared buffer). Not polymorphic as far
 * as this file reads it; the other members are not traced. */
class Manager00df3a10 /* derived name */
{
  public:
    Manager00df3a10() : unknown10(_mm_setzero_ps()), unknown20() {}

    ~Manager00df3a10()
    {
        releaseAndClear(texture90);
        FUN_0138c3b0(&list98);
    }

    /* the volume's size (64 x 36 x 128, stored by FUN_00df3b10) */
    u32 width;  /* +0x0 */
    u32 height; /* +0x4 */
    u32 depth;  /* +0x8 */
    u8 unknownc[0x4];
    Vec4 unknown10;                        /* +0x10: cleared again once the texture is made */
    u64 unknown20[12];                     /* +0x20 */
    SharedRef00901550<JsUnknown> shared80; /* +0x80 */
    u8 unknown88[0x8];
    Object016b7840 *texture90; /* +0x90 */
    List0138c3b0 list98;       /* +0x98 */
    float unknownd0;           /* +0xd0: -1 once the texture is made */
    u8 unknownd4[0xc];
};

extern Manager00df3a10 *D_598c4c0; /* derived name: the instance */
extern int D_598c5fc;              /* derived name: its users */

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

/* derived names: the renderer's device at +0x2c8 of the object at
 * 0x5835fb0 and its CreateBuffer (FUN_012ff2f0), as leaf_00df9d80.cpp
 * declares them */
struct Device012ff2f0; /* derived name */

struct BufferDesc012ff2f0 { /* derived name */
    unsigned ByteWidth;     /* +0x0: from the assert string */
    unsigned unknown4;      /* +0x4 */
    unsigned unknown8;      /* +0x8 */
    unsigned unknownc;      /* +0xc */
    unsigned unknown10;     /* +0x10 */
    unsigned unknown14;     /* +0x14 */
};

void FUN_012ff2f0(Device012ff2f0 *device, const BufferDesc012ff2f0 *pDesc, const void *initialData,
                  JsUnknown **buffer); /* derived name */

struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2c8];
    Device012ff2f0 *unknown2c8; /* +0x2c8 */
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
            BufferDesc012ff2f0 desc;
            desc.ByteWidth = 112;
            desc.unknown4 = 0;
            desc.unknown8 = 4;
            desc.unknownc = 0;
            desc.unknown10 = 0;
            desc.unknown14 = 0;
            FUN_012ff2f0(D_5835fb0->unknown2c8, &desc, 0, &manager->shared80);
        }
    }
    ++D_598c5fc;
    return D_598c4c0;
}
