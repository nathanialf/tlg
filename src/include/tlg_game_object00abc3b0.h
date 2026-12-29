/* src/include/tlg_game_object00abc3b0.h: the object of 0xb0 bytes kept at
 * +0x378 of Object016a9a38 (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_OBJECT00ABC3B0_H
#define TLG_GAME_OBJECT00ABC3B0_H

#include "tlg_types.h"
#include "tlg_game_counted004b5ff0.h"
#include "tlg_game_node.h"

class Object016a9a38;
struct SlotKind00abc3b0; /* leaf_00abcc10.cpp */

/* derived names: a 0x28-byte member of Object00abc3b0, twice: an index (-1
 * when empty), what it runs (its kind), a counted reference another thread
 * may replace, a time, an int, a flag and its state (1 while it runs, 2
 * once it may end: FUN_00abcc10); reset() empties it, the reference by an
 * exchange after the first fields (0xabc41c to 0xabc4da). */
struct Slot00abc3b0 /* derived name */
{
    void reset() /* derived name */
    {
        index = -1;
        kind = 0;
        time18 = 0;
        held10.clear();
        order1c = 0;
        unknown20 = 0;
        state24 = 0;
    }

    int index;                                   /* +0x0: -1 when empty (derived name) */
    const SlotKind00abc3b0 *kind;                /* +0x8 (derived name) */
    AtomicRef0045c470<SoldierTargetInfo> held10; /* +0x10 */
    float time18;                                /* +0x18: a float (`vmovss` at 0xabcdae) */
    int order1c;    /* +0x1c: the lower of two running slots is the current one (FUN_00f3bf40) */
    bool unknown20; /* +0x20: set once the kind's start test fails */
    int state24;    /* +0x24 (derived name) */
};

/* derived names: an entry of the list FUN_00abc5b0 appends to: an int key
 * and a counted reference, 16 bytes */
struct Entry00abc5b0 {                       /* derived name */
    int key;                                 /* +0x0 */
    AtomicRef0045c470<Object016b9108> value; /* +0x8 */
};

/* derived names: an object of 0xb0 bytes Object016a9a38's constructor
 * makes (`mov edi, 0xb0` before operator new, kept at +0x378 of the
 * owner) with no vtable: the owner at +0x0, counted references empty, the
 * two slots empty and the word at +0xa0 with the reference after it
 * cleared (one 16-byte store, 0xabc403). Its destructor is in line where
 * the owner's destructor deletes it (0x42e7d6 to 0x42eb66: the references
 * at +0xa8, +0x88, +0x60, +0x40, +0x30, +0x20 and +0x10 released, then
 * operator delete). FUN_00abc5b0 appends to its entries (the count signed:
 * `movsxd rax, [rdi+0x48]`); the word at +0xa0 is a pointer to the slot
 * that ended last (0x45cb86, 0x470238, 0x12068a3). */
class Object00abc3b0 /* derived name */
{
  public:
    Object00abc3b0(Object016a9a38 *owner);

    /* whether the slot that ended last is the one of this index (3 at
     * 0x442646, 14 at 0xaaff76) */
    bool hasEnded(int index) const /* derived name */
    {
        bool result = false;
        if (ended && ended->state24 == 2 && ended->index == index)
            result = true;
        return result;
    }

    /* the index of the slot that ended last, -1 for none or one not ended */
    int endedIndex() const /* derived name */
    {
        return ended && ended->state24 == 2 ? ended->index : -1;
    }

    /* the index of the current slot: the one that ended last, else the
     * running slot of the two, the second when only it runs or when its
     * order is not above the first's; -1 for none (FUN_00f3bf40: `cmp edx,
     * [rcx+0x94]; jle`) */
    int currentIndex() const /* derived name */
    {
        if (ended)
            return ended->index;
        int index = -1;
        int order = -1;
        if (slots[0].state24) {
            index = slots[0].index;
            order = slots[0].order1c;
        }
        if (slots[1].state24 && (index == -1 || order > slots[1].order1c))
            index = slots[1].index;
        return index;
    }

    Object016a9a38 *owner;    /* +0x0 */
    Entry00abc5b0 entries[4]; /* +0x8 */
    int count;                /* +0x48 */
    u8 unknown4c[0x4];
    Slot00abc3b0 slots[2];                   /* +0x50 */
    Slot00abc3b0 *ended;                     /* +0xa0 */
    Ref00503fb0<Object016b9108> referenceA8; /* +0xa8 */
};

static_assert(sizeof(Slot00abc3b0) == 0x28 && __builtin_offsetof(Slot00abc3b0, order1c) == 0x1c,
              "Slot00abc3b0");
static_assert(__builtin_offsetof(Object00abc3b0, slots) == 0x50 &&
                  __builtin_offsetof(Object00abc3b0, ended) == 0xa0,
              "Object00abc3b0");

#endif
