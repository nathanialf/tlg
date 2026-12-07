/* src/include/tlg_game_object016bd3b0.h: the class whose vtable is at
 * 0x16bd3b0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BD3B0_H
#define TLG_GAME_OBJECT016BD3B0_H

#include "tlg_game_jsdesc.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_game_jsshaderresourceview.h"
#include "tlg_game_object016b7840.h"
#include "tlg_game_shared.h"
#include "tlg_simd.h"

/* derived names: a render texture of the class below and its sixteen
 * unordered access views (0x88 bytes, five at +0xd0): the texture made by
 * the creator (FUN_00b981a0), made again at a size with its first view by
 * makeSetTexture (FUN_00df1960); plain pointers dropped by FUN_00df1030
 * (the loop at 0xdf11a0) */
struct Set016bd3b0 /* derived name */
{
    Object016b7840 *texture;         /* +0x0 */
    JsUnorderedAccessView *access8;  /* +0x8 */
    JsUnorderedAccessView *access10; /* +0x10 */
    JsUnorderedAccessView *access18; /* +0x18 */
    JsUnorderedAccessView *access20; /* +0x20 */
    JsUnorderedAccessView *access28; /* +0x28 */
    JsUnorderedAccessView *access30; /* +0x30 */
    JsUnorderedAccessView *access38; /* +0x38 */
    JsUnorderedAccessView *access40; /* +0x40 */
    JsUnorderedAccessView *access48; /* +0x48 */
    JsUnorderedAccessView *access50; /* +0x50 */
    JsUnorderedAccessView *access58; /* +0x58 */
    JsUnorderedAccessView *access60; /* +0x60 */
    JsUnorderedAccessView *access68; /* +0x68 */
    JsUnorderedAccessView *access70; /* +0x70 */
    JsUnorderedAccessView *access78; /* +0x78 */
    JsUnorderedAccessView *access80; /* +0x80 */
};

static_assert(sizeof(Set016bd3b0) == 0x88, "Set016bd3b0: five from +0xd0 to +0x378");

/* derived names: a texture the class below keeps for a size and format,
 * with its shader resource view and its unordered access view (0x28 bytes,
 * sixteen from +0x378; findTarget, FUN_00df1e80); the three references
 * plain pointers dropped by FUN_00df1030 (the loop at 0xdf10e0) */
struct Target00df1e80 {            /* derived name */
    u32 width;                     /* +0x0 */
    u32 height;                    /* +0x4 */
    u32 format;                    /* +0x8 */
    Texture01307080 *texture;      /* +0x10 */
    JsShaderResourceView *view;    /* +0x18 */
    JsUnorderedAccessView *access; /* +0x20 */
};

static_assert(sizeof(Target00df1e80) == 0x28, "Target00df1e80: sixteen from +0x378 to +0x5f8");

/* derived names: the constants FUN_00df3670 sends before its second
 * dispatch: the value and three zeros */
struct Constants00df3670 { /* derived name */
    u32 value;
    u32 unknown4;
    u32 unknown8;
    u32 unknownc;
};

/* derived names: the constants of FUN_00df21c0's passes (0x50 bytes at
 * +0x70, sent through the buffer at +0xc0): three source sizes, the
 * target's size, four words of 1 and two tile pans (the layers'
 * texTilePan, stored aligned: `vmovaps [rsi], xmm0` at 0xdf2a17) */
struct Constants00df21c0 { /* derived name */
    float size0[2];        /* +0x0 */
    float size1[2];        /* +0x8 */
    float size2[2];        /* +0x10 */
    float target[2];       /* +0x18 */
    u32 unknown20[4];      /* +0x20: 1 in every pass */
    Vec4 pan0;             /* +0x30 */
    Vec4 pan1;             /* +0x40 */
};

class MaterialComposite; /* ComputeInterface.cpp */
class Object00d6eeb0;    /* tlg_game_object00d6eeb0.h */
struct Request00df3010;  /* ComputeInterface.cpp */
struct Image00df3010;    /* ComputeInterface.cpp */

/* derived names: the class whose vtable is at 0x16bd3b0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00b981a0
 * and its complete destructor FUN_00df0f40; home ComputeInterface.cpp, as
 * leaf_00df2f80.cpp reads it): four shared objects held at +0x30, +0x60,
 * +0xc0 and +0x630, dropped by the destructor last first after it hands
 * the object to releaseResources (FUN_00df1030, also called by
 * FUN_00b8e610 at 0xb8e949), which drops those and the references the
 * object holds by plain pointers: the sets at +0xd0, the targets at +0x378,
 * four at +0x600 to +0x618, two of six at +0x660 and +0x690 and two at
 * +0x650 and +0x658. FUN_00df1930, slot 1, is the deleting destructor. The
 * other members are not traced. */
class Object016bd3b0 /* derived name */
{
  public:
    /* inlined in its creator FUN_00b981a0 (0x6c0 bytes from operator new):
     * every field cleared but +0x8, +0x38, +0x68, +0xc8, the three
     * references at +0x608 to +0x618 its creator makes and +0x638 to
     * +0x648 (+0xd0 to +0x608 by one memset) */
    Object016bd3b0()
        : unknown10(), unknown40(), constants70(), sets(), targets(), targetCount(0), nextTarget(0),
          readback(0), constants620(), unknown648(0), shared650(0), shared658(0), sharedA(),
          sharedB()
    {
    }

    virtual ~Object016bd3b0();

    void releaseResources(); /* derived name */

    /* FUN_00b981a0 (ComputeInterface.cpp): the buffers, the sets' textures
     * and the view made after construction */
    void createResources(); /* derived name */

    /* the compute functions of ComputeInterface.cpp */
    void makeSetTexture(int index, u32 width, u32 height);         /* derived name: FUN_00df1960 */
    Target00df1e80 *findTarget(u32 format, u32 width, u32 height); /* derived name: FUN_00df1e80 */
    int readBack(Request00df3010 *request, u32 index,
                 Image00df3010 *image); /* derived name: FUN_00df3010 */
    int readBackRenderer(Request00df3010 *request, Image00df3010 *first, Image00df3010 *second,
                         Image00df3010 *third); /* derived name: FUN_00df32f0 */
    int FUN_00df3670(u32 value, void *out);
    /* slot 3 (0xdf21c0) */
    int FUN_00df21c0(MaterialComposite *composite, Object00d6eeb0 **textures); /* derived name */

  private:
    u8 unknown8[0x8];
    u64 unknown10[4];
    SharedRef00901550<JsUnknown> shared30; /* +0x30: 0x20 bytes of constants */
    u8 unknown38[0x8];
    u64 unknown40[4];
    SharedRef00901550<JsUnknown> shared60; /* +0x60: 0x20 bytes of constants */
    u8 unknown68[0x8];
    /* +0x70: FUN_00df21c0's constants, their buffer at +0xc0 (0x50 bytes);
     * +0xc8 is the padding the constructor leaves */
    JsConstants<Constants00df21c0> constants70;
    Set016bd3b0 sets[5];              /* +0xd0 */
    Target00df1e80 targets[16];       /* +0x378 */
    u32 targetCount;                  /* +0x5f8: the targets in use */
    u32 nextTarget;                   /* +0x5fc: the one made again when all are */
    Texture01307080 *readback;        /* +0x600: CPU-readable, made by readBack */
    JsUnknown *shared608;             /* +0x608: a buffer of 0x80000 bytes for unordered access */
    JsUnknown *shared610;             /* +0x610: its staging copy, read and written by the CPU */
    JsUnorderedAccessView *shared618; /* +0x618: the buffer's unordered access view */
    JsConstants<Constants00df3670> constants620; /* +0x620: its buffer at +0x630 */
    u8 unknown638[0x10];
    u64 unknown648;
    JsUnknown *shared650;  /* +0x650 */
    JsUnknown *shared658;  /* +0x658 */
    JsUnknown *sharedA[6]; /* +0x660 */
    JsUnknown *sharedB[6]; /* +0x690 */
};

static_assert(sizeof(Object016bd3b0) == 0x6c0, "Object016bd3b0: FUN_00b981a0's operator new");

#endif
