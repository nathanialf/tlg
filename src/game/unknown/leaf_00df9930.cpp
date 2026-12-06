/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00bc3b10.h"
#include "tlg_game_shared.h"

/* derived names: the device at +0x2c8 of the object at 0x5835fb0 and its
 * CreateBuffer (FUN_012ff2f0, as leaf_00901550.cpp declares them): the
 * description of the buffer, no initial data and where to put the buffer
 * made */
struct Device012ff2f0; /* derived name */

struct BufferDesc012ff2f0 { /* derived name */
    unsigned ByteWidth;     /* +0x0: from the assert string */
    unsigned unknown4;      /* +0x4 */
    unsigned unknown8;      /* +0x8 */
    unsigned unknownc;      /* +0xc */
    unsigned unknown10;     /* +0x10 */
    unsigned unknown14;     /* +0x14 */
};

int FUN_012ff2f0(Device012ff2f0 *device, const BufferDesc012ff2f0 *pDesc, const void *initialData,
                 Shared00901550 **buffer); /* derived name */

struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2c8];
    Device012ff2f0 *unknown2c8; /* +0x2c8 */
};

extern Object05835fb0 *D_5835fb0;

/* derived name: the targets' formats (two, format 26: R11G11B10 float)
 * (generated from the base by tools/gen_data_inc.py, docs/DECISIONS.md D18) */
static const u32 D_151f4b0[2] = {
#include "gen/D_151f4b0.inc"
};

/* derived names: an owner of a set of targets at a size: the size it
 * keeps (set by its callers), the targets, the size as floats and their
 * inverses, and a 16-byte constant buffer */
struct Owner00df9930 { /* derived name */
    u32 width;         /* +0x0 */
    u32 height;        /* +0x4 */
    u8 unknown8[0x20];
    Object00bc3b10 *targets;                     /* +0x28 */
    float size[2];                               /* +0x30 */
    float inverseSize[2];                        /* +0x38 */
    SharedRef00901550<Shared00901550> constants; /* +0x40 */
};

/* derived name: the owner's targets made again at a size (called at
 * 0xbab276, 0xbab663 and 0xdfd60e): two targets of format 26, then the
 * constant buffer (the device read first), then the floats from the size
 * the owner keeps (both read before the first store) */
// NONMATCHING: 69/74 (by the diff from 0xdf9a1b), same size: the base issues each division before the size's store
// (`vdivss xmm3, xmm2, xmm0` then the store of xmm0; the inverses in xmm3 and xmm2); this build stores the size
// first and divides into xmm0 and xmm1. Lead: the inverses computed before the size is stored.
void FUN_00df9930(Owner00df9930 *owner, u32 width, u32 height)
{
    delete owner->targets;
    owner->targets = new Object00bc3b10;
    owner->targets->FUN_00bc3da0(D_151f4b0, 2, width, height, 0, 0xa8);
    Device012ff2f0 *device = D_5835fb0->unknown2c8;
    BufferDesc012ff2f0 desc;
    desc.ByteWidth = 16;
    desc.unknown4 = 0;
    desc.unknown8 = 4;
    desc.unknownc = 0;
    desc.unknown10 = 0;
    desc.unknown14 = 0;
    FUN_012ff2f0(device, &desc, 0, &owner->constants);
    const float width_f = static_cast<float>(owner->width);
    const float height_f = static_cast<float>(owner->height);
    owner->size[0] = width_f;
    owner->size[1] = height_f;
    owner->inverseSize[0] = 1.0f / width_f;
    owner->inverseSize[1] = 1.0f / height_f;
}
