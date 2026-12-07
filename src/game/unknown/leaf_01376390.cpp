/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_jsunknown.h"
#include "tlg_game_object013752a0.h"
#include "tlg_libc.h"

/* derived names: the renderer's device and its CreateBuffer (FUN_012ff2f0,
 * as leaf_00df9930.cpp declares them) */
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
                 JsUnknown **buffer); /* derived name */

struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2c8];
    Device012ff2f0 *unknown2c8; /* +0x2c8 */
};

extern Object05835fb0 *D_5835fb0;

/* derived names: the constant buffers FUN_01376390 makes when they are
 * missing, three of them only when their flag is set in the word at +0x8,
 * and the four words at +0x200 it sets */
struct Buffers01376390 { /* derived name */
    u8 unknown0[0x8];
    u32 flags; /* +0x8 */
    u8 unknownc[0x58 - 0xc];
    int unknown58; /* +0x58 */
    u8 unknown5c[0x70 - 0x5c];
    JsUnknown *buffer70; /* +0x70: 96 bytes */
    u8 unknown78[0x110 - 0x78];
    JsUnknown *buffer110; /* +0x110: 144 bytes */
    u8 unknown118[0x150 - 0x118];
    JsUnknown *buffer150; /* +0x150: 48 bytes, flag 1 */
    u8 unknown158[0x1b0 - 0x158];
    JsUnknown *buffer1b0; /* +0x1b0: 80 bytes, flag 8 */
    u8 unknown1b8[0x1f0 - 0x1b8];
    JsUnknown *buffer1f0; /* +0x1f0: 48 bytes, flag 0x10 */
    u8 unknown1f8[0x200 - 0x1f8];
    int unknown200[4]; /* +0x200 */
};

/* derived names: the view FUN_01376390 fills from the object */
struct View01376390 { /* derived name */
    u8 unknown0[0x4d0];
    float unknown4d0; /* +0x4d0: the field of view plus one */
    float unknown4d4; /* +0x4d4: 21.65 over the tangent of its half */
    u8 unknown4d8[0x4e8 - 0x4d8];
    float unknown4e8; /* +0x4e8 */
    float unknown4ec; /* +0x4ec */
    u8 unknown4f0[0x4f4 - 0x4f0];
    float unknown4f4; /* +0x4f4 */
    float unknown4f8; /* +0x4f8 */
    float unknown4fc; /* +0x4fc */
    float unknown500; /* +0x500 */
    float unknown504; /* +0x504 */
    u8 unknown508[0x55c - 0x508];

    /* the word and the pair handed in together (the pair's 8 bytes loaded
     * before the word's store: both arguments read first) */
    void set55c(Pair01376390 pair, u32 word) /* derived name */
    {
        unknown55c = word;
        unknown560 = pair;
    }

    u32 unknown55c;          /* +0x55c */
    Pair01376390 unknown560; /* +0x560 */
    u8 unknown568[0x5b0 - 0x568];
    Buffers01376390 *buffers; /* +0x5b0 */
};

struct Context01376390 { /* derived name */
    u8 unknown0[0x10];
    View01376390 *view; /* +0x10 */
    u8 unknown18[0x44 - 0x18];
    int unknown44; /* +0x44 */
    u8 unknown48[0x68 - 0x48];
    u32 unknown68; /* +0x68 */
};

/* derived names: one constant buffer of `size` bytes made in `buffer` (the
 * description's first 16 bytes one constant, the last 8 cleared) */
static void makeBuffer(Device012ff2f0 *device, unsigned size, JsUnknown **buffer) /* derived name */
{
    BufferDesc012ff2f0 desc;
    desc.ByteWidth = size;
    desc.unknown4 = 0;
    desc.unknown8 = 4;
    desc.unknownc = 0;
    desc.unknown10 = 0;
    desc.unknown14 = 0;
    FUN_012ff2f0(device, &desc, 0, buffer);
}

/* derived names: slot 9 of the vtable at 0x16cc478 and, through the thunk
 * 0x1374750 (this - 0x28), the base at +0x28's one slot: the object's
 * state handed to the context's view and its constant buffers made;
 * returns 1 */
// NONMATCHING: 140 of 143, the rest the base's tail after the +0x58 store: `vmovaps xmm0, [rbx+0x10]; vmovaps [rbx+0x10], xmm0; mov dword [rbx+0x200], 1` (the 16 bytes at +0x10 written back onto themselves, then the first of the four words set again; at IR the copy must read through an address not yet seen as +0x10, or DSE drops the first word's earlier store and InstCombine the copy): source not found
int Object016cc478::FUN_01376390(Context01376390 *context)
{
    context->unknown44 = unknown1fc != 0.0f || unknown200 != 0.0f;
    if (View01376390 *view = context->view) {
        view->set55c(unknown3b4, unknown3b0);
    }
    if (unknown384) {
        if (View01376390 *view = context->view) {
            view->unknown4f4 = unknown130;
            view->unknown4f8 = unknown134;
            view->unknown4fc = fieldOfView;
            view->unknown500 = unknown140;
            view->unknown504 = unknown138;
            view->unknown4e8 = unknown144;
            view->unknown4ec = unknown148;
            float angle = fieldOfView + 1.0f;
            view->unknown4d0 = angle;
            view->unknown4d4 = 21.65f / tanf(angle * 0.008726646f);
        }
    }
    Buffers01376390 *buffers = context->view->buffers;
    buffers->flags = unknown404;
    Device012ff2f0 *device = D_5835fb0->unknown2c8;
    if (!buffers->buffer70)
        makeBuffer(device, 96, &buffers->buffer70);
    if (!buffers->buffer110)
        makeBuffer(device, 144, &buffers->buffer110);
    if ((buffers->flags & 1) && !buffers->buffer150)
        makeBuffer(device, 48, &buffers->buffer150);
    if ((buffers->flags & 8) && !buffers->buffer1b0)
        makeBuffer(device, 80, &buffers->buffer1b0);
    if ((buffers->flags & 0x10) && !buffers->buffer1f0)
        makeBuffer(device, 48, &buffers->buffer1f0);
    buffers->unknown200[0] = 1;
    buffers->unknown200[1] = 1;
    buffers->unknown200[2] = 1;
    buffers->unknown200[3] = 1;
    buffers->unknown58 = unknown38;
    context->unknown68 = unknown404;
    return 1;
}
