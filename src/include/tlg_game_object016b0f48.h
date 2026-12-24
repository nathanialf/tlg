/* src/include/tlg_game_object016b0f48.h: the particles' registry, at +0xa8 of
 * the game's record, made by the game's start (0x1d8344) and set up by its
 * initialize() once held (0x1d8410) (game region; docs/TARGETS.md). Every name
 * here is derived. Moved out of leaf_00948ee0.cpp. */
#ifndef TLG_GAME_OBJECT016B0F48_H
#define TLG_GAME_OBJECT016B0F48_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object0092cba0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016bdb18.h"
#include "tlg_game_ring016b0f48.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: an entry of the table of 1024 buckets at +0x90: the hash,
 * a key, an array the entry owns (deleted with it: its block given back,
 * then operator delete, 0x949b54 to 0x949bab), the next entry; no name is
 * released with it */
struct Entry016b0f48 { /* derived name */

    ~Entry016b0f48()
    {
        delete values;
    }

    u32 hash;                   /* +0x0 */
    u32 key;                    /* +0x4 */
    Array01343a80<u32> *values; /* +0x8 */
    Entry016b0f48 *next;        /* +0x10 */
};

/* derived names: the class whose vtable is at 0x16b0f48
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00948c30
 * and its complete destructor FUN_00948ee0), a counted object (the count
 * at +0x8 cleared by the constructor after the vptr). The members are typed
 * from the destructor and the constructor's stores (the arrays' owners at
 * +0x10 of each, the table's 0x400 buckets of 0x18 bytes at +0x20a0); the
 * untraced runs have no destructor. The complete destructor is the class's
 * key function, so this file emits the vtable; FUN_00949df0, slot 1, is
 * the deleting one. */
class Object016b0f48 : public Counted00c14bc0 /* derived name */
{
  public:
    Object016b0f48();
    virtual ~Object016b0f48();
    int initialize(); /* derived name */

  private:
    u8 unknownc[0x4];
    Array01343a80<Ref00503fb0<Object016b9108>> references10;    /* +0x10 */
    RefArray0134f620<Object0092cba0> nodes28;                   /* +0x28: the scene nodes */
    Array01343a80<AtomicRef0045c470<Object016b9108>> objects40; /* +0x40 */
    Array01343a80<Ref00503fb0<Object016b9108>> references58;    /* +0x58 */
    Array01343a80<Ref00503fb0<Object016b9108>> references70;    /* +0x70 */
    AtomicRef0045c470<Object016bdb18> linked88;                 /* +0x88: holds links */
    NameTable<Entry016b0f48, 1024> entries90;                   /* +0x90 */
    u8 unknown20b0[0x80];
    Float4A unknown2130; /* +0x2130: (0, 0, 0, 1) from the constructor's body */
    u8 unknown2140[0x14];
    int unknown2154; /* +0x2154: 1 from the constructor */
    int unknown2158; /* +0x2158: 0 from the constructor */
    u8 unknown215c[0x4];
    Array01343a80<Ref00503fb0<Object016b9108>> references2160;    /* +0x2160 */
    Array01343a80<Ref00503fb0<Object016b9108>> references2178;    /* +0x2178 */
    Array01343a80<AtomicRef0045c470<Object016b9108>> objects2190; /* +0x2190 */
    /* +0x21a8 to +0x21bc: zero from the constructor; not traced */
    void *unknown21a8;
    int unknown21b0;
    int unknown21b4;
    int unknown21b8;
    u8 unknown21bc[0x4];
    Ring016b0f48 ring; /* +0x21c0, 0x8010 bytes */
    int unknowna1d0;   /* +0xa1d0: 0 from the constructor */
    int unknowna1d4;   /* +0xa1d4: 0 from the constructor */
};

#endif
