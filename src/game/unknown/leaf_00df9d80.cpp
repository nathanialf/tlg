/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bd480.h"
#include "tlg_libc.h"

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

/* derived name: a 160-byte buffer bound as constants (4) made into a
 * holder, its description set again for each */
static inline void makeConstants00df9d80(Device012ff2f0 *device, Shared00901550 **buffer)
{
    BufferDesc012ff2f0 desc;
    desc.ByteWidth = 160;
    desc.unknown4 = 0;
    desc.unknown8 = 4;
    desc.unknownc = 0;
    desc.unknown10 = 0;
    desc.unknown14 = 0;
    FUN_012ff2f0(device, &desc, 0, buffer);
}

/* derived name: set up from a source (after the inlined constructor in
 * FUN_00d2dc80, FUN_00d418a0 and 0xd420f4): the second row is used when the
 * source's +0x40 has its +0x58; each record's buffer made, column by
 * column, the second row's only when used; the block at +0x450 zeroed */
void Object016bd480::FUN_00df9d80(const Source00df9d80 *source)
{
    Device012ff2f0 *device = D_5835fb0->unknown2c8;
    if (source->unknown40 && source->unknown40->unknown58)
        unknown444 = 1;
    else
        unknown444 = 0;
    unknown440 = 0;
    unknown448 = 1;
    for (int i = 0; i < 3; ++i) {
        makeConstants00df9d80(device, &records20[0][i].shared);
        if (unknown444)
            makeConstants00df9d80(device, &records20[1][i].shared);
    }
    memset(unknown450, 0, sizeof(unknown450));
}
