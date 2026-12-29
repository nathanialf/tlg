/* src/include/tlg_game_object016b54b8.h: the water modifiers registered as
 * "CustomWaterModifier" (vtable 0x16b54b8) and "CustomWaterInteractionLayer"
 * (vtable 0x16b0788) (game region; docs/TARGETS.md). The field names are the
 * registrations' (FUN_008f61f0; scratch c1608 regs.txt); the classes keep
 * the names config/vtables.derived.base.txt gives their vtables. */
#ifndef TLG_GAME_OBJECT016B54B8_H
#define TLG_GAME_OBJECT016B54B8_H

#include <stddef.h>

#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_creation.h"
#include "tlg_game_float2.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b8d40.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_readlock.h"

/* derived names: the record at +0xc0 of Object016b54b8, torn down by its
 * destructor FUN_01392bf0 (leaf_01392bf0.cpp, out of line: the two
 * destructors of the classes over it call it): the two arrays of "Light"
 * references and the two "CustomWaterCausticsParam" references the
 * registration lists at +0xc0, +0xd8, +0xf0 and +0xf8, and a name,
 * destroyed last first (the arrays through their destructor 0x134f620, the
 * second a tail call). */
struct Object01392bf0 /* derived name */
{
    ~Object01392bf0();

    /* 0xb1fdb0: the caustics made when either reference is empty (not
     * written) */
    void FUN_00b1fdb0(); /* derived name */

    /* the arrays with their lock words (+0x14), which the constructor of the class over it
     * clears (0xb20532, 0xb2056e) */
    Array01343a80<Ref00503fb0<Object016b9108>> references0;  /* +0x0 */
    Array01343a80<Ref00503fb0<Object016b9108>> references18; /* +0x18 */
    Ref00503fb0<Object016b9108> held30;                      /* +0x30 */
    Ref00503fb0<Object016b9108> held38;                      /* +0x38 */
    Name name40;                                             /* +0x40 */
};

/* derived names: one ripple handed to the simulation (FUN_00b21930 copies
 * it in under the simulation's lock), 0x24 bytes */
struct Ripple008f2f80 { /* derived name */

    /* every value taken before the first store (0x8f30c7 to 0x8f3104,
     * after the random phase's call) */
    Ripple008f2f80(float force_, float size_, float x_, float z_, float phase_, float inverse_,
                   float width_, float height_, float scale_)
        : force(force_), size(size_), x(x_), z(z_), phase(phase_), inverse(inverse_), width(width_),
          height(height_), scale(scale_)
    {
    }

    float force;   /* +0x0 */
    float size;    /* +0x4 */
    float x;       /* +0x8 */
    float z;       /* +0xc */
    float phase;   /* +0x10 */
    float inverse; /* +0x14 */
    float width;   /* +0x18 */
    float height;  /* +0x1c */
    float scale;   /* +0x20 */
};

class Object016b54b8;

/* The simulation's references and the pointer at +0x150, cleared together: the
 * thirteen zeros are one block that stands behind +0x150's and ahead of
 * +0x158's (FUN_00b206f0, 0xb20831 to 0xb2085f). */
struct References01392d50 /* derived name */
{
    References01392d50() : unknown70(0) {}

    /* thirteen members, not an array: the destructor releases them one after the
     * other with no loop (from 0x1392f49, +0x140 first), as it does the buffers
     * (0x1392e6d to 0x1392f3e) */
    Ref00503fb0<Object016b9108> reference0;  /* +0x0 */
    Ref00503fb0<Object016b9108> reference8;  /* +0x8 */
    Ref00503fb0<Object016b9108> reference10; /* +0x10 */
    Ref00503fb0<Object016b9108> reference18; /* +0x18 */
    Ref00503fb0<Object016b9108> reference20; /* +0x20 */
    Ref00503fb0<Object016b9108> reference28; /* +0x28 */
    Ref00503fb0<Object016b9108> reference30; /* +0x30 */
    Ref00503fb0<Object016b9108> reference38; /* +0x38 */
    Ref00503fb0<Object016b9108> reference40; /* +0x40 */
    Ref00503fb0<Object016b9108> reference48; /* +0x48 */
    Ref00503fb0<Object016b9108> reference50; /* +0x50 */
    Ref00503fb0<Object016b9108> reference58; /* +0x58 */
    Ref00503fb0<Object016b9108> reference60; /* +0x60 */
    void *unknown68; /* +0x68: cleared by the simulation's constructor, late (0xb20923) */
    void *unknown70; /* +0x70 */
};

/* The two blocks and the ripples behind them, cleared as one 32-byte block
 * ahead of the zeros from +0x160 (0xb20884 against 0xb2088c). */
struct RippleQueue01392d50 /* derived name */
{
    RippleQueue01392d50() : heights(0), block8(0) {}

    float *
        heights; /* +0x0: the grid's values, read under the simulation's reader count (FUN_008f3ab0) */
    void *block8; /* +0x8 */
    /* +0x10: the ripples FUN_00b21930 adds (0x24 bytes apart: `lea rcx,
     * [r14+r14*8]` and the element's 0x24-byte copy at 0xb21b9f) */
    Array01343a80<Ripple008f2f80> ripples;
};

/* derived names: the water simulation the modifier owns through +0x108,
 * made by its slot 10 (FUN_00b206f0: new 0x2a0, the constructor in line)
 * and deleted by its destructor (FUN_01392d50, called on the pointer just
 * before operator delete: its row named for it, D15). The first 0xe0 bytes
 * are not stored by the constructor; thirteen counted references from
 * +0xe0, the five buffers from +0x160, two blocks at +0x268 and +0x270
 * and an array at +0x278 that the destructor releases, and the lock at
 * +0x294 that FUN_00b21930 takes. */
struct Object01392d50 /* derived name */
{
    /* the members zeroed, then +0x148 and the 0x80 bytes from +0x1c8
     * cleared in the body (stored after the array's heap index, 0xb20923
     * to 0xb20946, and not merged with the members around them) */
    Object01392d50()
        : unknown158(0), object160(0), unknown168(0), unknown170(0), object178(0), unknown180(0),
          unknown188(0), object190(0), unknown198(0), unknown1a0(0), object1a8(0), unknown1b0(0),
          unknown1b8(0), unknown1c0(0), unknown248(), unknown290(0)
    {
        references.unknown68 = 0;
        memset(unknown1c8, 0, sizeof(unknown1c8));
    }

    ~Object01392d50();

    /* 0xb240a0: the simulation set up for the modifier (FUN_00b206f0 calls
     * it with 1 once the grid has cells) */
    void FUN_00b240a0(Object016b54b8 *modifier, bool reset); /* derived name */

    u8 unknown0[0xe0];
    References01392d50 references; /* +0xe0 */
    int unknown158;                /* +0x158 */
    void *object160;               /* +0x160: counted at its +0x8 */
    u64 unknown168;                /* +0x168 */
    int unknown170;                /* +0x170 */
    void *object178;               /* +0x178: counted at its +0x8 */
    u64 unknown180;                /* +0x180 */
    int unknown188;                /* +0x188 */
    void *object190;               /* +0x190: counted at its +0x8 */
    u64 unknown198;                /* +0x198 */
    int unknown1a0;                /* +0x1a0 */
    void *object1a8;               /* +0x1a8: counted at its +0x8 */
    u64 unknown1b0;                /* +0x1b0 */
    int unknown1b8;                /* +0x1b8 */
    void *unknown1c0;              /* +0x1c0: counted as the buffers' objects */
    u8 unknown1c8[0x80];           /* +0x1c8 */
    u32 unknown248[7];             /* +0x248 */
    u8 unknown264[0x4];            /* +0x264 */
    RippleQueue01392d50 queue;     /* +0x268 */
    int unknown290;                /* +0x290 */
    Lock059458a4 lock;             /* +0x294 */
    ReadLock01331c10
        readers; /* +0x298: taken by FUN_008f3ab0, cleared by a store of its own (0xb20919) */
};

static_assert(offsetof(Object01392d50, object160) == 0x160 &&
                  offsetof(Object01392d50, queue) == 0x268 &&
                  offsetof(Object01392d50, lock) == 0x294 && sizeof(Object01392d50) == 0x2a0,
              "Object01392d50");

/* a ripple added to the simulation under its lock (leaf_00b21930.cpp): given the
 * address of the modifier's simulation pointer, read again at each use */
void FUN_00b21930(Object01392d50 **simulation, const Ripple008f2f80 *ripple); /* derived name */

/* the simulation brought to the modifier's settings, rebuilt when the grid
 * changed size (not written): nonzero when it is ready */
bool FUN_00b21c00(Object01392d50 **simulation, Object016b54b8 *modifier,
                  bool resized); /* derived name */

/* derived name: the default tessellation, plain data each unit sees: copied,
 * its two floats are integer constants, in one 16-byte store with the three
 * ints before them (0xb2048d, {0, 0, 0, 64.0} at +0x54) */
static const Float2Data CUSTOM_WATER_TESSELLATION = {64.0f, 64.0f}; /* derived name */

/* "CustomWaterModifier" (FUN_008f61f0 at 0x8f8168, size 0x110, parent
 * Modifier, which is Object016b8d40): the class whose vtable is at 0x16b54b8
 * (config/vtables.derived.base.txt), stored by its constructor FUN_00b20380
 * and by FUN_008ef2f0 and FUN_008ef5c0, which build the classes derived from
 * it (0x16b0788, 0x16b0808). Its destructor is FUN_00b20610
 * (leaf_00b20610.cpp). The two ints at +0x54 and +0x58 are not registered
 * (both tested non-zero before a ripple is added, FUN_008f2f80). */
class Object016b54b8 : public Object016b8d40 /* derived name */
{
  public:
    /* inlined in the creator FUN_00b20380 (0xb2048d to 0xb2058e): the base's constructor
     * a call, then the fields in their order, the record at +0xc0 and the simulation
     * pointer cleared */
    Object016b54b8(const Name &name)
        : Object016b8d40(name), unknown54(0), unknown58(0), unknown5c(0),
          tessellation(CUSTOM_WATER_TESSELLATION), gridSpace(1.0f), speed(1.0f), viscosity(0.0f),
          viscosity74(-1.0f), dampingRate(0.001f), inWallDampingRate(0.05f),
          reflectionWallBias(-0.5f), randomForce{0.0f, 0.0f}, randomNoiseStamp{0.0f, 0.0f},
          randomForceFreq(0.0f), noiseSmoothness(10.0f), noiseAttenuation(0.5f), warmupFrames(0.0f),
          boundaryFlag(0), widtha8(0.0f), heightac(0.0f), centreXb0(0.0f), centreZb4(0.0f),
          columnb8(0), rowbc(0), simulation(0)
    {
    }

    virtual ~Object016b54b8();

    /* slot 9, FUN_00b206d0 (leaf_00b206d0.cpp): 1 while active, else slot
     * 10's result */
    int slot9(); /* derived name */
    /* slot 10, FUN_00b206f0 (leaf_00b206f0.cpp): the grid's sizes rounded to
     * powers of two, the caustics and the simulation made or brought up to
     * date; the active flag (+0x50) set when it is ready, and returned */
    int slot10(); /* derived name */
    /* slot 11, FUN_00b20990 (leaf_00b20990.cpp): made inactive (the store
     * only when the flag is set) */
    void slot11(); /* derived name */
    /* slot 12 is FUN_00b209a0 (not written: 3,979 bytes) */

    /* derived name: shown with the flags under the name: state 3 first when
     * the words at +0x50 and +0x30 are set, the caustics made when flag
     * 0x10 asks for them and either is missing, then state 1 (FUN_008f2a40,
     * FUN_008f2bc0) */
    void show(unsigned flags, const Name &name)
    {
        if (unknown50 && unknown30)
            state = 3;
        unknown5c = flags;
        if (flags & 0x10) {
            if (!unknownc0.held30.get() || !unknownc0.held38.get())
                unknownc0.FUN_00b1fdb0();
        }
        unknownc0.name40 = name;
        state = 1;
    }

    /* derived name: the modifier is active, has its node (+0x30) and both
     * grid sizes set (FUN_008f2f80, in this order) */
    bool canRipple() const
    {
        return unknown50 && unknown30 && unknown54 && unknown58;
    }

    /* derived name: the same for a modifier that may be null (FUN_008f2d70
     * tests the pointer first and reads the modifier's sizes either way) */
    static bool hasGrid(const Object016b54b8 *modifier)
    {
        return modifier && modifier->canRipple();
    }

    unsigned unknown54;         /* +0x54: the grid's width, a power of two */
    unsigned unknown58;         /* +0x58: its height */
    unsigned unknown5c;         /* +0x5c: bit 4 the caustics */
    Float2 tessellation;        /* +0x60 (kind 5) */
    float gridSpace;            /* +0x68 */
    float speed;                /* +0x6c */
    float viscosity;            /* +0x70 */
    float viscosity74;          /* +0x74: registered "viscosity" again */
    float dampingRate;          /* +0x78 */
    float inWallDampingRate;    /* +0x7c */
    float reflectionWallBias;   /* +0x80 */
    float randomForce[2];       /* +0x84 (kind 5) */
    float randomNoiseStamp[2];  /* +0x8c (kind 5) */
    float randomForceFreq;      /* +0x94 */
    float noiseSmoothness;      /* +0x98 */
    float noiseAttenuation;     /* +0x9c */
    float warmupFrames;         /* +0xa0 (kind 4) */
    int boundaryFlag;           /* +0xa4 */
    float widtha8;              /* +0xa8: derived name; the grid's size (FUN_008f2d70) */
    float heightac;             /* +0xac: derived name */
    float centreXb0;            /* +0xb0: derived name; the centre from the origin */
    float centreZb4;            /* +0xb4: derived name */
    int columnb8;               /* +0xb8: derived name; the origin's cell */
    int rowbc;                  /* +0xbc: derived name */
    Object01392bf0 unknownc0;   /* +0xc0: the lights and caustics */
    Object01392d50 *simulation; /* +0x108: derived name */
};

/* "CustomWaterInteractionLayer" (FUN_008f61f0 at 0x8fa149, size 0x140,
 * parent CustomWaterModifier): the class whose vtable is at 0x16b0788
 * (config/vtables.derived.base.txt), stored by FUN_008ef2f0 (new 0x140);
 * its destructor (FUN_008f2ec0, leaf_008f2ec0.cpp) is defined empty, and
 * its base's is inlined in it. */
class Object016b0788 : public Object016b54b8 /* derived name */
{
  public:
    /* in line in the creators FUN_008ef2f0 and FUN_008ef5c0 (0x8ef50e to 0x8ef57f, 0x8ef7de to
     * 0x8ef84f): the force 1, the boundary flag set, the grid's origin the position of the node it
     * was given (four zeros without one: 0x8ef550 to 0x8ef56b), the grid laid over it, and the
     * flags 0xc. The position goes through a copy with a float's alignment (`vmovups xmm0,
     * [rax+0x120]`, stored by `vmovaps`) */
    Object016b0788(const Name &name) : Object016b54b8(name), applyForce(1.0f)
    {
        boundaryFlag = 1;
        Float4 position(0.0f, 0.0f, 0.0f, 0.0f);
        if (node)
            position = node->unknown120;
        areaPosition = position;
        FUN_008f2d70(&areaPosition);
        unknown5c |= 0xc;
    }

    virtual ~Object016b0788();

    /* slot 12 is FUN_008f3150 (leaf_008f3150.cpp, written on a view of its
     * own: the base's slot 12, its tail call's target, has no row to place
     * a member's symbol by, D90) */
    /* slot 13, FUN_008f3130 (leaf_008f3130.cpp): the area laid over the
     * position of the node at +0x28, when there is one; the camera's view
     * (a 4x4 matrix) is read by the class derived from it (0x16b0808,
     * FUN_008f3160) */
    virtual void slot13(const Matrix01343890 *view); /* derived name */

    /* 0x8f2d70 (leaf_008f2d70.cpp): the grid laid over the position: the
     * origin moved by whole cells to the cell holding it, the sizes and their
     * inverses stored (FUN_008ef2f0, FUN_008ef5c0, slot 13) */
    void FUN_008f2d70(const Float4A *position); /* derived name */

    Float4A areaPosition;    /* +0x110 (kind 7): the grid's origin; stored aligned (0x8ef56b) */
    float inverseSize120[4]; /* +0x120: derived name; 1/width, 1, 1/height, 1/cell */
    float areaSize[2];       /* +0x130 (kind 5) */
    float applyForce;        /* +0x138 */
    /* +0x13c: the tail padding, "offset" in the class derived from it */
};

/* "CustomWaterCameraForwardInteraction" (FUN_008f61f0 at 0x8fa689, size
 * 0x140, parent CustomWaterInteractionLayer): the class whose vtable is at
 * 0x16b0808 (config/vtables.derived.base.txt), stored by FUN_008ef5c0 (new
 * 0x140); its destructor is its base's (0xb20610 in its slots) */
class Object016b0808 : public Object016b0788 /* derived name */
{
  public:
    /* in line in the creator FUN_008ef5c0 (0x8ef848 to 0x8ef86b): the offset 3.2 and one more flag */
    Object016b0808(const Name &name) : Object016b0788(name), offset(3.2f)
    {
        unknown5c |= 0x10;
    }

    /* slot 13, FUN_008f3160 (leaf_008f3160.cpp): the grid laid over the
     * camera's position, taken from the inverse of its view, moved back
     * along the view's forward axis on the ground by the offset */
    void slot13(const Matrix01343890 *view); /* derived name */

    float offset; /* +0x13c */
};

static_assert(offsetof(Object016b54b8, unknown54) == 0x54 &&
                  offsetof(Object016b54b8, boundaryFlag) == 0xa4 &&
                  offsetof(Object016b54b8, simulation) == 0x108 && sizeof(Object016b54b8) == 0x110,
              "CustomWaterModifier");
static_assert(offsetof(Object016b0788, applyForce) == 0x138 && sizeof(Object016b0788) == 0x140,
              "CustomWaterInteractionLayer");
static_assert(offsetof(Object016b0808, offset) == 0x13c && sizeof(Object016b0808) == 0x140,
              "CustomWaterCameraForwardInteraction");

#endif
