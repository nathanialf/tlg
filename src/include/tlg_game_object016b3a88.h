/* src/include/tlg_game_object016b3a88.h: the class whose vtable is at
 * 0x16b3a88 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B3A88_H
#define TLG_GAME_OBJECT016B3A88_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016bdb18.h"
#include "tlg_game_object05945a38.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */

extern Type00503fb0 *D_582d0d8; /* derived name: the class's type */

/* derived names: the class whose vtable is at 0x16b3a88
 * (config/vtables.derived.base.txt, stored by its creator FUN_00ad6850),
 * derived from Object016b85e0, with an array of counted references at
 * +0x238 and a counted reference at +0x288 to an object of links. Its
 * destructor (its key function, leaf_00ad6a00.cpp) empties it
 * (emptyEntries), then the members are released, last first, and the base's destructor
 * tail-called (0xad6a00; FUN_00ad6b00 the deleting one). The other fields
 * are not traced. */
class Object016b3a88 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in its creator FUN_00ad6850 after the base's 0xc55320: the
     * array empty (its lock word stored after its heap index, 0xad69a2: the
     * locked array), the reference empty, 0 and -1 at +0x290 (one
     * eight-byte store, 0xad69c2); the pointers at +0x250 left */
    Object016b3a88(const Name &name) : Object016b85e0(name), unknown290(0), unknown294(-1) {}

    virtual ~Object016b3a88();

    /* one made from the registry under the empty name (FUN_00cbc5a0, mode
     * 1): the name's temporary ends here, so its release is gone once the
     * call is known not to change it (FUN_004673d0: the name's store at
     * -0x50, the readers' slot, and no release after the call at 0x4675a4) */
    static Object016b3a88 *make() /* derived name */
    {
        return static_cast<Object016b3a88 *>(FUN_00cbc5a0(D_5945a38, D_582d0d8, Name(), 1));
    }

    void FUN_00ad6b20();                       /* derived name; func_00ad7990.cpp */
    void FUN_00ad6d20(Object016b9108 *target); /* derived name; not traced */
    void FUN_00ad77d0();                       /* derived name */
    void FUN_00ad78e0(int value);              /* derived name; not traced */

    /* FUN_00ad6b20 called, each referenced object handed to FUN_00c57220
     * (the count read once, `mov r15d, [r14+0x240]; test r15d, r15d; jle`),
     * then the array emptied to no capacity (FUN_0138c8d0 with 0): the
     * destructor's body and FUN_004673d0's for the entity it replaces */
    void emptyEntries() /* derived name */
    {
        FUN_00ad6b20();
        const int count = unknown238.size();
        for (int i = 0; i < count; ++i)
            if (unknown238[i].get())
                FUN_00c57220(static_cast<Object016b85e0 *>(unknown238[i].get()));
        unknown238.clear(0);
    }

    /* the node an entry refers to (the entries are nodes: FUN_00c57220
     * takes them, FUN_00ad6b20 searches their components); the array holds
     * them as the root class, its clear the shared FUN_0138c8d0 */
    Object016b85e0 *entryAt(int index) const /* derived name */
    {
        return static_cast<Object016b85e0 *>(unknown238.at(index).get());
    }

  private:
    Array01343a80<Ref00503fb0<Object016b9108>> unknown238; /* +0x238 */
    /* +0x250: one pointer per entry of the first seven of +0x238, cleared
     * by FUN_00ad77d0 (two ymm stores) */
    Object016b9108 *unknown250[7];
    AtomicRef0045c470<Object016bdb18> unknown288; /* +0x288: an object's links */
    int unknown290;                               /* +0x290: 0 from FUN_00ad77d0 */

  public:
    /* +0x294: -1 from FUN_00ad77d0; the modes set it from outside (FUN_00ac7130: 4 and 1) */
    int unknown294;
};

#endif
