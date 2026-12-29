/* src/include/tlg_game_object016a8dd8.h: the class whose vtable is at 0x16a8dd8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A8DD8_H
#define TLG_GAME_OBJECT016A8DD8_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_record0134e060.h"
#include "tlg_math.h"
#include "tlg_game_object0134df00.h"

/* derived name: the class of the objects the array at +0x38 of
 * Object016a8dd8 holds, over the counted base. The array at +0x50
 * holds plain references to the root: the destructor tears it down through
 * the shared 0x134f620, where the one at +0x38, an instantiation of its
 * own, is inlined (as Ai2VolumeEntity's at +0x258). Its own references, at
 * +0x10, are released in FUN_0037ac90 (0x37acf0 to 0x37ad8d) */
class Item016a8dd8_38 : public Counted00c14bc0 /* derived name */
{
  public:
    u8 unknownc[0x4];
    Array05943280<Ref00503fb0<Object016b9108>> items; /* +0x10 */
};

/* derived names: the lists at +0x38 of Object016a8dd8, built before the
 * members after them: both arrays emptied with room for 128 references,
 * then FUN_0037ac90 run over them, all before the name at +0xa0 is cleared
 * (0x37e753 to 0x37e771) */
struct Lists016a8dd8 { /* derived name */
    Lists016a8dd8();

    Array01343a80<Ref00503fb0<Item016a8dd8_38>> items;  /* +0x0 */
    Array01343a80<Ref00503fb0<Object016b9108>> objects; /* +0x18 */
    AtomicRef0045c470<Item016a8dd8_38> list30;          /* +0x30 */
    AtomicRef0045c470<Item016a8dd8_38> list38;          /* +0x38 */
    AtomicRef0045c470<Object0134df00>
        references40[2]; /* +0x40: emptied by FUN_0134df00 (0x37b203) */
    AtomicRef0045c470<Object0134df00> references50[2]; /* +0x50 */
    AtomicRef0045c470<Object016b9108> reference60;     /* +0x60 */
};

/* derived name: the lists' items' own arrays emptied, the references
 * released (leaf_0037ac90.cpp) */
void FUN_0037ac90(Lists016a8dd8 *lists);

inline Lists016a8dd8::Lists016a8dd8()
{
    items.clear(128);
    objects.clear(128);
    FUN_0037ac90(this);
}

/* derived name: the 64-byte element of the array at +0xa8 (the
 * constructor's room for 64 is 0x1000 bytes, aligned to 16); no destructor;
 * not traced */
struct Element016a8dd8_a8 { /* derived name */
    Float4A unknown0[4];
};

/* derived names: the block the pointer at +0x158 owns: 4096 bytes made
 * with new[] by the constructor, given back with delete[] (`call 0x14b03a8`
 * when not null), then the holder deleted */
struct Buffer016a8dd8 { /* derived name */

    Buffer016a8dd8() : unknown8(0)
    {
        data = new u8[4096];
    }

    ~Buffer016a8dd8()
    {
        delete[] data;
    }

    u8 *data;     /* +0x0 */
    u32 unknown8; /* +0x8: zero from the constructor */
};

/* derived name: the 32-byte element of the holder's array below (the
 * constructor's room for 512 is 0x4000 bytes, aligned to 8); not traced */
struct Entry016a8dd8 { /* derived name */
    u64 unknown0[4];
};

/* derived names: the holder the pointer at +0x160 owns: an array with its
 * lock, made with room for 512 entries, whose elements have no destructor
 * (its block released), then the holder deleted */
struct Values016a8dd8 { /* derived name */

    Values016a8dd8()
    {
        values.clear(512);
    }

    Array01343a80<Entry016a8dd8> values; /* +0x0 */
};

/* derived names: the class whose vtable is at 0x16a8dd8
 * (config/vtables.derived.base.txt, stored by FUN_0037e6a0 FUN_0037e960), 0x210 bytes
 * (`mov edi, 0x210` before operator new in its creator FUN_0037d990),
 * derived from Object01343880 (slots 5 to 8 are its 0x58a0, 0x1343880 and
 * 0x1af750 twice; the constructor clears +0x28 and +0x30 before the vptr
 * store). Its constructor FUN_0037e6a0 is in leaf_0037e960.cpp. Its complete destructor FUN_0037e960
 * deletes the two holders, then the members' destructors run last first
 * (the record's at +0x170 a call, FUN_0134e060); FUN_0037ef70, slot 1, is
 * the deleting one. The destructor is the class's key function, so its file
 * (leaf_0037e960.cpp) emits the vtable. */
class Object016a8dd8 : public Object01343880 /* derived name */
{
  public:
    Object016a8dd8(const Name &name); /* FUN_0037e6a0 */
    virtual ~Object016a8dd8();

  private:
    Lists016a8dd8 lists38;                      /* +0x38 */
    Name namea0;                                /* +0xa0 */
    Array01343a80<Element016a8dd8_a8> valuesa8; /* +0xa8 */
    u32 unknownc0;                              /* +0xc0: zero at the end of the constructor */
    u8 unknownc4[0x2c];
    void *unknownf0; /* +0xf0 */
    u8 unknownf8[0x38];
    void *unknown130; /* +0x130 */
    u8 unknown138[0x18];
    u32 unknown150;            /* +0x150 */
    Buffer016a8dd8 *buffer158; /* +0x158 */
    Values016a8dd8 *values160; /* +0x160 */
    u32 unknown168;            /* +0x168 */
    u32 unknown16c;            /* +0x16c */
    Record0134e060 record170;  /* +0x170 */
    u8 unknown208[0x8];
};

#endif
