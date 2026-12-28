/* src/include/tlg_game_object016bac50.h: the class whose vtable is at
 * 0x16bac50 (game region; docs/TARGETS.md). Every name here is derived
 * but the registered ones. */
#ifndef TLG_GAME_OBJECT016BAC50_H
#define TLG_GAME_OBJECT016BAC50_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016d15b0.h"
#include "tlg_math.h"

/* derived names: the three blocks of constants the fur's shaders take, each
 * handed to FUN_00c68b00 with its size and its slot by FUN_00d826c0: 0x260
 * bytes for slot 5 (0xd83bfd), 0x60 for slot 2 (0xd83c16), 0x40 for slot 8
 * (0xd83c2f). The constructor clears the first two, one memset of 0x2c0. */
struct FurConstants016bac50 { /* derived name */
    Float4A rows0[15];        /* +0x0: matrices and lanes, not traced one by one */
    /* +0xf0, +0xf4: 0xf0ef0e from the constructor, as SwingBuffer's pair:
     * not filled in yet (0xd82899) */
    u32 unknownf0;
    u32 unknownf4;
    u8 unknownf8[0x8];
    Float4A rows100[22]; /* +0x100: the same */
};

struct FurColors016bac50 { /* derived name */
    Float4A unknown0;      /* +0x0: (0.13, 0.08, 0.01, 1) from the constructor */
    Float4A unknown10;     /* +0x10 */
    Float4A unknown20;     /* +0x20: (0.4, 0, 0, 1) from the constructor */
    Float4A unknown30[3];  /* +0x30 */
};

struct FurFrame016bac50 { /* derived name */
    Float4A rows[4];      /* +0x0: not traced one by one */
};

/* derived names: two lanes moved on by their speeds each frame (0xd841be to
 * 0xd8422f), set together with their speeds (0xd83bdf) */
struct FurScroll016bac50 { /* derived name */
    /* out of line (leaf_00d81bf0.cpp), inlined by the link: the owner's unit
     * does not see the store, so the zeros of the references before it
     * (0xd81930) and those of the constants and the references after it
     * (0xd8198b, 0xd819b9) are gathered as two runs */
    FurScroll016bac50();

    int unknown0; /* +0x0: zero from the constructor; not traced */
    float unknown4;
    float unknown8;
    float unknownc;  /* +0xc: what +0x4 moves by */
    float unknown10; /* +0x10: what +0x8 moves by */
};

static_assert(sizeof(FurConstants016bac50) == 0x260 && sizeof(FurColors016bac50) == 0x60 &&
                  sizeof(FurFrame016bac50) == 0x40,
              "FurBuffer's constants");

/* derived names: a number under 100 written as its two digits, the part a fur
 * buffer's name ends in. In line wherever a buffer is named, the digits one
 * store and the end another: 99 in the constructor (0xd819ed), 1 to 6 and 8
 * in FUN_00d826c0 (`mov word [rbp-0x70], 0x3130; mov byte [rbp-0x6e], 0` at
 * 0xd82b82, and at 0xd82ca3, 0xd83082, 0xd831a3, 0xd83643, 0xd8374a and
 * 0xd839eb), 1 to 4 in FUN_00d866e0 (0xd86c67, 0xd86e41, 0xd87014 and
 * 0xd871e6): a string copied keeps its end's store first (0xd81ab7). */
inline void writeTwoDigits(char *text, int number)
{
    text[0] = '0' + number / 10;
    text[1] = '0' + number % 10;
    text[2] = 0;
}

/* derived names: the class whose vtable is at 0x16bac50
 * (config/vtables.derived.base.txt, stored by its constructor 0xd81800
 * and its destructor FUN_00d81bf0), registered "FurBuffer" (the type at
 * 0x598a588, FUN_00d7f5b0 0xd8164c: 0x4a0 bytes, parent "InstanceBuffer2"),
 * derived from Object016d15b0 (tlg_game_object016d15b0.h). Its references
 * are eleven from +0xb0 to +0x100, three from +0x118 and four from +0x470. */
class Object016bac50 : public Object016d15b0 /* derived name */
{
  public:
    Object016bac50(const Name &name); /* 0xd81800 (leaf_00d7f450.cpp) */
    virtual ~Object016bac50();

    /* 0xd84cc0, the vtable's slot 6 (leaf_00d84cc0.cpp): how the hair of
     * what it is on swings */
    void FUN_00d84cc0(const Object016b9108 *owner); /* derived name */

  private:
    Ref00503fb0<Object016b9108> heldb0;  /* +0xb0 */
    Ref00503fb0<Object016b9108> heldb8;  /* +0xb8 */
    Ref00503fb0<Object016b9108> heldc0;  /* +0xc0 */
    Ref00503fb0<Object016b9108> heldc8;  /* +0xc8 */
    Ref00503fb0<Object016b9108> heldd0;  /* +0xd0 */
    Ref00503fb0<Object016b9108> heldd8;  /* +0xd8 */
    Ref00503fb0<Object016b9108> helde0;  /* +0xe0 */
    Ref00503fb0<Object016b9108> helde8;  /* +0xe8 */
    Ref00503fb0<Object016b9108> heldf0;  /* +0xf0 */
    Ref00503fb0<Object016b9108> heldf8;  /* +0xf8 */
    Ref00503fb0<Object016b9108> held100; /* +0x100 */
    Name extRoot;                        /* +0x108: registered, as the next two */
    Name extAsset;                       /* +0x10c */
    Name extSubType;                     /* +0x110 */
    u8 unknown114[0x4];
    Ref00503fb0<Object016b9108> held118; /* +0x118 */
    /* +0x120: its SwingType (FUN_00d84cc0 reads the parameters at +0x28) */
    Ref00503fb0<Object016b9108> held120;
    /* +0x128: its FurType (FUN_00d84cc0 makes the SwingParams at +0xc8 and
     * +0xd0, the offsets registered for "FurType") */
    Ref00503fb0<Object016b9108> held128;
    u8 unknown130[0x10];
    FurConstants016bac50 constants; /* +0x140: derived name */
    FurColors016bac50 colors;       /* +0x3a0: derived name */
    FurFrame016bac50 frame;         /* +0x400: derived name */
    FurScroll016bac50 scroll;       /* +0x440: derived name */

  public:
    /* +0x454: derived name: the save file's path; FUN_00d85680 names it after the node that
     * handed the buffer its reference */
    Name savePath;
    u32 saveHash; /* +0x458: registered: the hash of its own name's file name (0xd858dd) */
    unsigned
        bufferFlags; /* +0x45c: derived name: bits tested at 0xd83dd4 on; bit 0 once loadE is handed over */
    int unknown460[2]; /* +0x460: the one of the two that +0x468 chooses (0xd84612) */
    int unknown468;    /* +0x468: which of the two (`xor byte, 1` at 0xd84677) */
    Ref00503fb0<Object016b9108>
        saveE; /* +0x470: registered, as the next three; renamed with savePath */
    AtomicRef0045c470<Object016b9108> loadE; /* +0x478 */
    Ref00503fb0<Object016b9108> saveP;       /* +0x480 */
    Ref00503fb0<Object016b9108> loadP;       /* +0x488 */
    u8 unknown490[0x10];                     /* to the registered 0x4a0 bytes ("FurBuffer") */
};

static_assert(sizeof(Object016bac50) == 0x4a0, "Object016bac50: the registered size");

#endif
