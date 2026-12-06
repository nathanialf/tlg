/* The class whose vtable is at 0x16c7d80 (config/vtables.derived.base.txt's
 * Object016c7d80; stored by FUN_009232e0, by its destructors FUN_01395970
 * and FUN_01395aa0, and by 0x13752a0, the destructor of the class at
 * 0x16cc5b8, which holds this one's in line). All names derived. */
#ifndef TLG_GAME_OBJECT016C7D80_H
#define TLG_GAME_OBJECT016C7D80_H

#include <new>

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_multibase.h"
#include "tlg_game_object016cc6c0.h"

/* derived names: the 16-byte node FUN_009232e0 allocates for +0x50 of the
 * class (`mov edi, 0x10; call operator new`), cleared, its first word the
 * address of the field that holds it (a ring of one) */
struct Node016c7d80 {
    void *unknown0; /* +0x0 */
    void *unknown8; /* +0x8 */
};

/* derived names: an element of the list at +0x58, a block of four ints:
 * FUN_0137ab90 (the push of an int, called by FUN_00b3d320 for +0x50)
 * allocates it with `mov edi, 0x10; call operator new` when the slot is
 * empty and stores the int at index (offset + count) & 3 of it. No
 * destructor: the destructor gives it back with operator delete alone. */
struct Item016c7d80 {
    int values[4]; /* +0x0 */
};

/* derived names: +0x50 to +0x68 of the class: the node above, then a list of
 * owned items with a 64-bit count. Its destructor deletes the items from the
 * last (the count read once, the list again at each item, each item
 * tested), gives the list back, clears the list and the count in one
 * 16-byte store, then gives the node back untested and clears its field
 * (FUN_01395970 at 0x1395a28 to 0x1395a7b). */
class Pool016c7d80 /* derived name */
{
  public:
    ~Pool016c7d80()
    {
        for (u64 i = count; i != 0; --i)
            delete items[i - 1];
        if (items)
            operator delete(items);
        items = 0;
        count = 0;
        operator delete(node);
        node = 0;
    }

  private:
    Node016c7d80 *node;   /* +0x0 */
    Item016c7d80 **items; /* +0x8 */
    u64 count;            /* +0x10 */
};

/* derived names: two pointers cleared together when the second is set by the
 * destructor (FUN_01395970 at 0x1395a17: the 16-byte store behind the test
 * of +0x70), as FUN_00b3d280 clears the same pair (Pair00b3d280). */
struct PairHolder016c7d80 /* derived name */
{
    ~PairHolder016c7d80()
    {
        clear();
    }

    /* also FUN_01375590's last step */
    void clear() /* derived name */
    {
        if (pair.unknown8)
            pair = Pair00b3d280();
    }

    Pair00b3d280 pair; /* +0x0 */
};

/* Over Object016cc6c0, with the bases at +0x28 to +0x40 of the class at
 * 0x16cc5b8 (tlg_game_multibase.h, the class built on this one: its
 * destructor 0x13752a0 stores this vtable after its own members and holds
 * this destructor's body in line before Object016cc6c0's). Primary slots:
 * 0 and 1 the destructors, 2 Object016cc6c0's (0x69a0), 3 FUN_01375590 (the
 * overrider of the base at +0x38's first slot, its thunk 0x13747f0 holding
 * its body), 4 FUN_00b3d280 (the base at +0x38's second, thunk 0xb3d2d0), 5
 * FUN_00b3d320, 6 pure. The bases at +0x10, +0x28 and +0x30 have pure slots
 * only; the one at +0x40 holds FUN_00b3d480. 0xa0 bytes: the members below,
 * set up by FUN_009232e0 (+0x48 to -1, +0x50 to +0x70 cleared, the node
 * allocated, +0x78 to +0x80 cleared, the array at +0x88 empty with its
 * owner's index, +0x9c cleared). */
class Object016c7d80 /* derived name */
    : public Object016cc6c0,
      public Class16cc478Base28,
      public Class16cc478Base30,
      public Class16cc478Base38,
      public Class16cc478Base40
{
  public:
    /* inline (cookbook 1642, 2203): the deleting destructor holds the
     * complete one's body; the vtable and both are emitted with the key
     * function, slot0 (leaf_01395970.cpp) */
    inline virtual ~Object016c7d80();
    int slot0();          /* derived name; FUN_01375590 */
    void FUN_00b3d280();  /* derived name; not traced here */
    virtual void slot5(); /* derived name; FUN_00b3d320, not traced */
    /* Slot 6, pure here; FUN_01376230 in the class at 0x16cc478. */
    virtual void FUN_01376230() = 0; /* derived name; parameters not traced */

  protected:
    int unknown48;             /* +0x48: -1 after the constructor */
    Pool016c7d80 pool50;       /* +0x50 */
    PairHolder016c7d80 pair68; /* +0x68 */
    int unknown78;             /* +0x78 */
    int unknown7c;             /* +0x7c */
    float unknown80;           /* +0x80 */
    Array002e2940<u32>
        array88; /* +0x88: element type not traced (no destructor: the block given back alone) */
};

inline Object016c7d80::~Object016c7d80() {}

#endif
