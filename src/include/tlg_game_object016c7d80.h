/* The class whose vtable is at 0x16c7d80 (config/vtables.derived.base.txt's
 * Object016c7d80; stored by FUN_009232e0, by its destructors FUN_01395970
 * and FUN_01395aa0, and by 0x13752a0, the destructor of the class at
 * 0x16cc5b8, which holds this one's in line). All names derived. */
#ifndef TLG_GAME_OBJECT016C7D80_H
#define TLG_GAME_OBJECT016C7D80_H

#include <new>

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_multibase.h"
#include "tlg_game_object016cc6c0.h"
#include "tlg_game_object016cf9f8.h"

/* derived names: the 16-byte node FUN_009232e0 allocates for +0x50 of the
 * class (`mov edi, 0x10; call operator new`), cleared, its first word the
 * address of the field that holds it (a ring of one) */
struct Node016c7d80 {
    void *unknown0; /* +0x0 */
    void *unknown8; /* +0x8 */
};

/* derived names: +0x50 to +0x78 of the class, one double-ended queue of
 * ints in blocks of four (the library's deque: the proxy node, the map of
 * blocks, the map's size, the offset of the first element, the count).
 * FUN_0137ab90 (its push_back, called by FUN_00b3d320) grows the map
 * (FUN_00923b80) when the next element starts a block and the map has no
 * room for it, keeps the offset inside the map, and allocates the block
 * when its slot is empty (`mov edi, 0x10; call operator new`, then
 * _Xbad_alloc on null). The destructor empties it (the offset and the count
 * cleared together, one 16-byte store, when the count is set: 0x1395a17),
 * deletes the blocks from the last (the map's size read once, the map again
 * at each block, each block tested), gives the map back, clears the map and
 * its size in one 16-byte store, then gives the proxy back untested and
 * clears its field (FUN_01395970 at 0x1395a17 to 0x1395a7b). */
class Deque016c7d80 /* derived name */
{
  public:
    ~Deque016c7d80()
    {
        clear();
        for (u64 i = mapSize; i != 0; --i)
            delete map[i - 1];
        if (map)
            operator delete(map);
        map = 0;
        mapSize = 0;
        operator delete(proxy);
        proxy = 0;
    }

    /* also FUN_00b3d280's and FUN_01375590's last step */
    void clear() /* derived name */
    {
        if (count) {
            offset = 0;
            count = 0;
        }
    }

    /* an element put at the back */
    void FUN_0137ab90(const int &value); /* derived name */

  private:
    /* the map grown by one block (its count folded: the body
     * reads no second argument) */
    void FUN_00923b80();

    Node016c7d80 *proxy; /* +0x0 */
    int **map;           /* +0x8 */
    u64 mapSize;         /* +0x10 */
    u64 offset;          /* +0x18 */
    u64 count;           /* +0x20 */
};

/* Over Object016cc6c0, with the bases at +0x28 to +0x40 of the class at
 * 0x16cc5b8 (tlg_game_multibase.h, the class built on this one: its
 * destructor 0x13752a0 stores this vtable after its own members and holds
 * this destructor's body in line before Object016cc6c0's). Primary slots:
 * 0 and 1 the destructors, 2 Object016cc6c0's (0x69a0), 3 FUN_01375590 (the
 * overrider of the base at +0x38's first slot, its thunk 0x13747f0 holding
 * its body), 4 FUN_00b3d280 (the base at +0x38's second, thunk 0xb3d2d0), 5
 * FUN_00b3d320 (reset), 6 pure. The bases at +0x10, +0x28 and +0x30 have pure slots
 * only; the one at +0x40 holds reset's thunk 0xb3d480. 0xa0 bytes: the members below,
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
    int slot0(Context01375860 *context); /* derived name; FUN_01375590 (the argument not read) */
    void FUN_00b3d280();                 /* derived name; not traced here */
    /* FUN_00b3d320; inline, defined below the class: its thunk 0xb3d480 holds
     * the body (cookbook 17100) */
    inline virtual void reset(); /* derived name */
    /* Slot 6, pure here; FUN_01376230 in the class at 0x16cc478. */
    virtual void FUN_01376230() = 0; /* derived name; parameters not traced */

  protected:
    int unknown48;         /* +0x48: -1 after the constructor */
    Deque016c7d80 queue50; /* +0x50 */
    int unknown78;         /* +0x78 */
    int unknown7c;         /* +0x7c */
    float unknown80;       /* +0x80 */
    Array002e2940<u32>
        array88; /* +0x88: element type not traced (no destructor: the block given back alone) */
};

inline Object016c7d80::~Object016c7d80() {}

/* derived names: slot 5 and, through the thunk 0xb3d480 (this - 0x40, the
 * body inlined into it), the one slot of the base at +0x40: the state
 * cleared; the rig's records cleared and chained into one free list, its
 * groups' lists emptied; the pair let go and one entry of the pool pushed
 * for each pose of the rig */
inline void Object016c7d80::reset()
{
    unknown48 = 0;
    unknown7c = 0;
    unknown80 = 0;
    unknown78 = 0;
    static_cast<Records016cf9f8 *>(unknown20.get())->reset();
    const int count = static_cast<Records016cf9f8 *>(unknown20.get())->stride;
    queue50.clear();
    for (int i = 0; i < count; ++i)
        queue50.FUN_0137ab90(i);
}

#endif
