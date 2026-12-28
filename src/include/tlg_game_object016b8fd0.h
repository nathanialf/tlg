/* src/include/tlg_game_object016b8fd0.h: the classes whose vtables are at
 * 0x16b8fd0 and 0x16b8828 (game region; docs/TARGETS.md). The field names
 * are the registration's; the others are derived. */
#ifndef TLG_GAME_OBJECT016B8FD0_H
#define TLG_GAME_OBJECT016B8FD0_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b8d40.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_mutex.h"

/* derived names: the class whose vtable is at 0x16b8fd0
 * (config/vtables.derived.base.txt, stored by its creator FUN_00cb2fb0),
 * derived from Object016b8d40. Its destructor (its key function) calls
 * FUN_00cb33a0 on the object, then the counted reference at +0xb8 is
 * released and the base's destructor tail-called (FUN_00cb32e0; FUN_00cb3500
 * the deleting one). It registers as "WaterModifier" (regs FUN_00ca4420
 * 0xca68e3: 0xc0 bytes, parent Modifier), its fields from +0x54 to +0x80
 * registered. */
/* derived names: the grid of Object016b8fd0, at its +0x88: the sizes, a
 * block of two floats a cell and a block of a word a cell. Its release
 * gives the cells' block back, then the pairs', and clears it whole (the
 * base forms the grid's address once, `add r14, 0x88` after the cells'
 * release, and stores 32 zero bytes there, 0xcb34a4) */
struct Grid016b8fd0 { /* derived name */

    /* the sizes and the cells cleared (the creator FUN_00cb2fb0, 0xcb30ee
     * to 0xcb3104); the two pointers between them are its owner's to set */
    Grid016b8fd0() : width(0), height(0), cells(0) {}

    void release() /* derived name */
    {
        FUN_00ebf3f0(cells);
        FUN_00ebf3f0(pairs);
        width = 0;
        height = 0;
        pairs = 0;
        unknown10 = 0;
        cells = 0;
    }

    unsigned width;  /* +0x0 */
    unsigned height; /* +0x4 */
    float *pairs;    /* +0x8: two floats a cell, cleared by slot 10 */
    void *unknown10; /* +0x10: cleared with the blocks by the release */
    u32 *cells;      /* +0x18: a word a cell, 0xff80ff80 from slot 10 */
};

class Object016b8fd0 : public Object016b8d40 /* derived name */
{
  public:
    /* inlined in the creator FUN_00cb2fb0 (0xcb30bd..0xcb312e): the base's
     * constructor (0xca34c0) out of line, then the registered defaults; the
     * grid's two pointers are cleared in the body, after the four floats at
     * +0xa8 (0xcb3125: one 16-byte zero of their own, where the sizes, the
     * cells and the first float are single stores: in one run with them all
     * would be one memset) */
    Object016b8fd0(const Name &name)
        : Object016b8d40(name), tessellation{63.0f, 63.0f}, waveLength(1.0f), waveLength60(1.0f),
          velDamping{0.0f, 0.0f}, velDamping6c(0.001f), sharpness(1.0f), force{0.0f, 1.0f},
          forceFrequency(10.0f), warmup(0.0f), unknowna8(0.0f, 1.0f, 0.0f, 0.0f)
    {
        grid.pairs = 0;
        grid.unknown10 = 0;
    }

    virtual ~Object016b8fd0();
    /* slot 9, 0xcb35c0, not traced: sets the int at +0x50 and returns an
     * int (Object016b8d40's slot 9 does the same alone) */
    virtual int slot9(); /* derived name */
    /* slot 10, FUN_00cb3b00 (leaf_00cb32e0.cpp): with the grid on (+0x50),
     * its pairs cleared, its cells set to 0xff80ff80 and the four floats
     * at +0xa8 set; 1, else 0 */
    virtual int slot10(); /* derived name */

    /* slot 11 (leaf_00cb33a0.cpp), called directly by the destructor: with
     * the grid on (+0x50), the reference at +0xb8 emptied, the grid turned
     * off, the cells and the pairs given back and the sizes and blocks
     * cleared */
    void FUN_00cb33a0(); /* derived name */

  private:
    float tessellation[2]; /* +0x54 (kind 5) */
    float waveLength;      /* +0x5c */
    float waveLength60;    /* +0x60: registered "waveLength" again */
    float velDamping[2];   /* +0x64 (kind 5) */
    float velDamping6c;    /* +0x6c: registered "velDamping" again */
    float sharpness;       /* +0x70 */
    float force[2];        /* +0x74 (kind 5) */
    float forceFrequency;  /* +0x7c */
    float warmup; /* +0x80: the w slot 10 gives +0xa8 (copied through a general register) */
    u8 unknown84[0x4];
    Grid016b8fd0 grid; /* +0x88 */
    Float4 unknowna8;  /* +0xa8: (0, 1, 0, the float at +0x80) from slot 10 */
    /* +0xb8: emptied by compare and swap (FUN_00cb33a0), dropped the plain
     * way by the destructor */
    AtomicRef0045c470<Object016b9108> unknownb8;
};

#include "tlg_game_object016ba2a0.h"

class Object016b8208; /* the camera: tlg_game_object016b8208.h */
class Object016b8828;
struct Registry0593a938;

extern Registry0593a938 *D_593a938; /* derived name */

/* derived names: the object at 0x593a938 that FUN_00c822d0 is called on with
 * an Object016b8828 being destroyed: under its recursive mutex at +0x28, the
 * objects it holds (+0x40) and two lists of them, each list's count after
 * the two (+0x58 to +0x6c, indexed by the list: `[r15+rcx*8+0x58]`,
 * `[r15+rcx*4+0x68]`); the other fields are not traced */
struct Registry0593a938 { /* derived name */

    /* in line in FUN_00d37b20 (0xd37cdd to 0xd37e18): the members, then the
     * two lists' groups and the room for their objects, each list's block
     * made cleared, and the object at 0x593a938 set */
    Registry0593a938()
    {
        unknown10 = 0;
        unknown14 = 0;
        unknown18 = -1;
        listCounts[0] = 0;
        listGroups[0] = 0x80;
        listCapacities[0] = 64;
        lists[0] = new Object016b8828 *[64]();
        listCounts[1] = 0;
        listGroups[1] = 0x200;
        listCapacities[1] = 8;
        lists[1] = new Object016b8828 *[8]();
        D_593a938 = this;
    }

    /* FUN_00c82450: the two lists freed and cleared, the mutex destroyed
     * and the object at 0x593a938 cleared; then the members, last first */
    ~Registry0593a938();

    /* the mutex, the camera and the view made with it (leaf_00c82620.cpp);
     * called on the registry FUN_00d37b20 has just made */
    void FUN_00c82620(); /* derived name */

    /* +0x0 and +0x8: counted references, released last by the destructor */
    Ref00503fb0<Object016ba2a0> held0; /* the probe's view, made by FUN_00c82620 */
    Ref00503fb0<Object016b9108> held8;
    int unknown10; /* +0x10: cleared again by FUN_00c82620 (0xc82985) */
    int unknown14; /* +0x14 */
    int unknown18; /* +0x18: -1 from the constructor */
    u8 unknown1c[0x4];
    Object016b8208 *camera; /* +0x20: "_lprobe_cam", made by FUN_00c82620 (0xc826d9) */
    Mutex013847e0 mutex;    /* +0x28 */
    /* +0x40: with a lock of its own, made free by the constructor
     * (0xd37d2d) */
    Array01343a80<Object016b8828 *> objects;
    Object016b8828 **lists[2]; /* +0x58 */
    unsigned listCounts[2];    /* +0x68 */
    /* +0x70: each list's group, the name index its objects' group has
     * (FUN_00c829b0) */
    unsigned listGroups[2];
    unsigned listCapacities[2]; /* +0x78 */
};

void FUN_00c822d0(Registry0593a938 *registry, Object016b8828 *object); /* derived name */
void FUN_00c829b0(Registry0593a938 *registry);                         /* derived name */

/* derived names: the class whose vtable is at 0x16b8828
 * (config/vtables.derived.base.txt, stored by its creator FUN_00c81f90),
 * derived from Object016b85e0. Its destructor (its key function) hands the
 * object to FUN_00c822d0 when the object at 0x593a938 exists, then the
 * counted reference at +0x280 is released and the base's destructor
 * tail-called (FUN_00c82210; FUN_00c82430 the deleting one). The other fields
 * are not traced. */
class Object016b8828 : public Object016b85e0 /* derived name */
{
  public:
    /* FUN_00c81f90 (leaf_00cb32e0.cpp) */
    explicit Object016b8828(const Name &name);
    virtual ~Object016b8828();

  private:
    friend void FUN_00c822d0(Registry0593a938 *registry, Object016b8828 *object);
    /* FUN_00c829b0's (leaf_00c829b0.cpp) */
    friend unsigned groupOf(const Object016b8828 *object);
    friend void addToList(Registry0593a938 *registry, Object016b8828 *object);

    u8 unknown238[0x8];
    Float4A unknown240; /* +0x240: (5, 10, 3, 1) from the constructor */
    float unknown250;   /* +0x250: 2 from the constructor */
    u8 unknown254[0xc];
    Float4A unknown260;                     /* +0x260: (0, 0, 0, 1) from the constructor */
    Float4A unknown270;                     /* +0x270: zero from the constructor */
    Ref00503fb0<Object016b9108> unknown280; /* +0x280 */
    Float4 unknown288;                      /* +0x288: (10, 1, 0, 0) from the constructor */
    int unknown298;                         /* +0x298: -1 from the constructor */
    float unknown29c;                       /* +0x29c: 1 from the constructor */
    int unknown2a0;                         /* +0x2a0: 0 from the constructor */
    u8 unknown2a4[0xc];
    void *unknown2b0[4]; /* +0x2b0: null from the constructor */
    /* +0x2d0: its place in the registry's list that holds it, -1 when in
     * none (FUN_00c822d0) */
    int slot;
};

/* derived name: the type of Object016b8fd0 (WaterModifier) */
extern Type00503fb0 *D_5945850;

#endif
