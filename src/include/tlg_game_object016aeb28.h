/* src/include/tlg_game_object016aeb28.h: the 0xd8-byte object FUN_00823f50
 * makes, as its destructor (FUN_00826c90) tears it down (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AEB28_H
#define TLG_GAME_OBJECT016AEB28_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_node00822b10.h"
#include "tlg_game_object016c81c0.h"

/* derived names: the class of the vtable 0x16aeb28 (stored by FUN_00823f50
 * and FUN_00826c90), over Object016c81c0 (its destructor, 0xd687e0, is the
 * tail call). The destructor empties the reference at +0xc8 by exchange
 * when it holds one, then, under the array's lock, hands each node of the
 * array at +0xa0 to FUN_00822b10 and empties its reference by exchange;
 * then the members go, last first. */
class Object016aeb28 : public Object016c81c0 /* derived name */
{
  public:
    /* inlined in its creator FUN_00823f50 after the base's 0xd68470 (with
     * 0xffffffff, 0 and 0): the array empty (its lock word stored after its
     * heap index, 0x8240ac), the references and the Name empty, the word at
     * +0xd0 zero (0x8240d8); +0x98 left */
    Object016aeb28(const Name &name) : Object016c81c0(name, 0xffffffff, 0, 0), unknownd0(0) {}

    virtual ~Object016aeb28();

    /* 0x8293f0 (FUN_00829600 calls it with the string of its Name at
     * +0xc0): the object a name names loaded (FUN_00d44120) and put under
     * the world's root, then its first child of D_581b938's type held at
     * +0xb8; whether one was found */
    int FUN_008293f0(const char *name);

  private:
    u8 unknown98[0x8]; /* +0x98: not traced */

    /* the reference at +0xc8 emptied when it holds one, then each node of
     * the array handed to FUN_00822b10 and its reference emptied, under the
     * array's lock; the destructor's work (its addresses are formed apart
     * from the members' own releases after it: 0x826cc9, 0x826f4f) */
    void tearDown() /* derived name */
    {
        if (heldc8.get())
            heldc8.clear();
        nodes.lock.lock();
        for (unsigned i = 0; i < nodes.size(); ++i) {
            FUN_00822b10(nodes.at(i).get());
            nodes.at(i).clear();
        }
        nodes.lock.unlock();
    }

    Array01343a80<Ref00503fb0<Node00822b10>> nodes; /* +0xa0 */
    Ref00503fb0<Object016b9108> heldb8;             /* +0xb8: a node's child (FUN_008293f0) */
    Name namec0;                                    /* +0xc0 */
    Ref00503fb0<Object016b9108> heldc8;             /* +0xc8: its class not traced */
    int unknownd0;                                  /* +0xd0: 0 from the constructor; not traced */
    u8 unknownd4[0x4];
};

/* derived name: the type of Object016aeb28, registered "PathManager"
 * (regs.txt: 0xd8 bytes, parent "Task", FUN_00824120 0x824cf7) */
extern Type00503fb0 *D_581bb90;

#endif
