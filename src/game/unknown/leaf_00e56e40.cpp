/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_shared.h"
#include "tlg_simd.h"
#include "tlg_types.h"

/* derived names: the renderer's device at +0x2c8 of the object at
 * 0x5835fb0 and its CreateBuffer (FUN_012ff2f0), as leaf_00901550.cpp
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

/* derived names: the class whose vtable is at 0x16bd8e8
 * (config/vtables.derived.base.txt, stored by FUN_00e56c10), over
 * Object016b85e0: a shared object at +0x4d0 and sixteen names from +0x944.
 * Its complete destructor (0xe56e40; the deleting one 0xe56ef0) releases the
 * names last to first, drops the shared object, then runs the base's as a
 * tail call. The destructor is the class's key function, so this file emits
 * the vtable. The other fields are not traced. */
class Object016bd8e8 : public Object016b85e0 /* derived name */
{
  public:
    Object016bd8e8(const Name &name);
    virtual ~Object016bd8e8();

  private:
    int unknown238;                         /* +0x238: 16 from the constructor */
    int unknown23c;                         /* +0x23c: 1 from the constructor */
    u8 unknown240[0x70];                    /* +0x240: zero from the constructor */
    Vec4 unknown2b0;                        /* +0x2b0: zero again once the buffer is made */
    u8 unknown2c0[0x210];                   /* +0x2c0: zero from the constructor */
    SharedRef00901550<JsUnknown> shared4d0; /* +0x4d0: a buffer of 0x290 bytes */
    u8 unknown4d8[0x8];
    Vec4 unknown4e0;      /* +0x4e0: (32, 3, 0.2, 1) */
    float unknown4f0;     /* +0x4f0: 128 */
    float unknown4f4;     /* +0x4f4: 128 */
    float unknown4f8;     /* +0x4f8 */
    float unknown4fc;     /* +0x4fc */
    float unknown500[4];  /* +0x500: 32, 3, 0.2, 1 */
    float unknown510;     /* +0x510: 2 */
    float unknown514;     /* +0x514 */
    float unknown518;     /* +0x518 */
    float unknown51c;     /* +0x51c */
    float unknown520;     /* +0x520: 128 */
    float unknown524;     /* +0x524: 128 */
    float unknown528;     /* +0x528 */
    float unknown52c;     /* +0x52c */
    float unknown530;     /* +0x530: 4 */
    float unknown534;     /* +0x534: 1 */
    float unknown538[4];  /* +0x538 */
    u64 unknown548;       /* +0x548 */
    Vec4 unknown550[16];  /* +0x550: (0, 0, 0, 1) each */
    Vec4 unknown650[16];  /* +0x650: (0, 0, 0, 1) each */
    Vec4 unknown750[16];  /* +0x750: (32, 3, 0.2, 1) each */
    float unknown850[16]; /* +0x850 */
    float unknown890[16]; /* +0x890 */
    u32 unknown8d0;       /* +0x8d0: 0xff377878, a colour */
    float unknown8d4;     /* +0x8d4: 1.4 */
    float unknown8d8;     /* +0x8d8: 0.01 */
    float unknown8dc;     /* +0x8dc: 1 */
    float unknown8e0[16]; /* +0x8e0: 1e9 each */
    int unknown920;       /* +0x920 */
    float unknown924;     /* +0x924: 0.5 */
    float unknown928;     /* +0x928: 3 */
    float unknown92c;     /* +0x92c: 0.95 */
    int unknown930;       /* +0x930: -1 */
    float unknown934;     /* +0x934: 0.002 */
    u64 unknown938;       /* +0x938 */
    int unknown940;       /* +0x940: 1 */
    Name names944[16];    /* +0x944 */
};

/* derived names: the constructor (FUN_00e56c10): the scene node's, then
 * the fields, the rows of 16, and while the object at 0x5835fb0 is there
 * a buffer of 0x290 bytes made at +0x4d0 */
// NONMATCHING: single-unit 4/84, 517 bytes against 545, one compile (round 1144B): every store is the base's;
// the residual is order and grouping: (1) the base's memset of +0x240 (0x298) comes before the stores of +0x920
// and the names, here after them (MemCpyOpt's merged memset goes where its scan stops, the body's first store;
// the base's stays in place: nothing merged into it, or the scan stopped right after it); (2) the constant
// stores from +0x4f0 merged from +0x4f8 in the base (+0x4f0 and +0x4f4 alone), from +0x4f0 here, and +0x8d4 /
// +0x8d8 not merged in the base; (3) the loop of 16 counts up from 0 in the base with the third row's own
// pointer, here from -0x40; registers (r15 for this, a frame of 0x28)
Object016bd8e8::Object016bd8e8(const Name &name)
    : Object016b85e0(name), unknown23c(1), unknown240(), unknown2b0(), unknown2c0(), unknown920(0)
{
    unknown238 = 16;
    unknown24 |= 0x800;
    unknown924 = 0.5f;
    unknown928 = 3.0f;
    unknown92c = 0.95f;
    unknown930 = -1;
    unknown8dc = 1.0f;
    const Vec4 colour = {32.0f, 3.0f, 0.2f, 1.0f};
    unknown4e0 = colour;
    unknown4f0 = 128.0f;
    unknown4f4 = 128.0f;
    unknown4f8 = 0.0f;
    unknown4fc = 0.0f;
    unknown500[0] = 32.0f;
    unknown500[1] = 3.0f;
    unknown500[2] = 0.2f;
    unknown500[3] = 1.0f;
    unknown510 = 2.0f;
    unknown514 = 0.0f;
    unknown518 = 0.0f;
    unknown51c = 0.0f;
    unknown520 = 128.0f;
    unknown524 = 128.0f;
    unknown528 = 0.0f;
    unknown52c = 0.0f;
    unknown530 = 4.0f;
    unknown534 = 1.0f;
    unknown538[0] = 0.0f;
    unknown538[1] = 0.0f;
    unknown538[2] = 0.0f;
    unknown538[3] = 0.0f;
    unknown548 = 0;
    unknown934 = 0.002f;
    unknown8d0 = 0xff377878;
    unknown8d4 = 1.4f;
    unknown8d8 = 0.01f;
    const Vec4 unit = {0.0f, 0.0f, 0.0f, 1.0f};
    for (int i = 0; i < 16; ++i) {
        unknown550[i] = unit;
        unknown650[i] = unit;
        unknown750[i] = colour;
        unknown850[i] = 0.0f;
        unknown890[i] = 0.0f;
        unknown8e0[i] = 1e9f;
    }
    unknown940 = 1;
    unknown938 = 0;
    if (D_5835fb0) {
        BufferDesc012ff2f0 desc;
        desc.ByteWidth = 0x290;
        desc.unknown4 = 0;
        desc.unknown8 = 4;
        desc.unknownc = 0;
        desc.unknown10 = 0;
        desc.unknown14 = 0;
        FUN_012ff2f0(D_5835fb0->unknown2c8, &desc, 0, &shared4d0);
        unknown2b0 = Vec4();
    }
}

Object016bd8e8::~Object016bd8e8() {}
