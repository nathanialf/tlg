/* src/include/tlg_game_object016aeb28.h: the 0xd8-byte object FUN_00823f50
 * makes, as its destructor (FUN_00826c90) tears it down (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AEB28_H
#define TLG_GAME_OBJECT016AEB28_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016c7948.h"
#include "tlg_game_object016c81c0.h"

/* derived names: the class of the vtable 0x16aeb28 (stored by FUN_00823f50
 * and FUN_00826c90), over Object016c81c0 (its destructor, 0xd687e0, is the
 * tail call). The destructor empties the reference at +0xc8 by exchange
 * when it holds one, then, under the array's lock, runs FUN_00822b10 on
 * each graph of the array at +0xa0 and empties its reference by exchange;
 * then the members go, last first. */
class Object016aeb28 : public Object016c81c0 /* derived name */
{
  public:
    /* inlined in its creator FUN_00823f50 after the base's 0xd68470 (with
     * 0xffffffff, 0 and 0): the array empty (its lock word stored after its
     * heap index, 0x8240ac), the references and the Name empty, the word at
     * +0xd0 zero (0x8240d8); +0x98 left */
    Object016aeb28(const Name &name) : Object016c81c0(name, 0xffffffff, 0, 0), timed0(0.0f) {}

    virtual ~Object016aeb28();

    /* 0x8293f0 (FUN_00829600 calls it with the string of its Name at
     * +0xc0): the object a name names loaded (FUN_00d44120) and put under
     * the world's root, then its first child of D_581b938's type held at
     * +0xb8; whether one was found */
    int FUN_008293f0(const char *name);

    /* slot 5: the first run loads what `namec0` names when flag 2 asks for
     * it; then each graph is run by the frame's time (slot 11), one that
     * lost its flag 1 taken out instead */
    virtual void slot5(); /* derived name; FUN_00829600 */

    /* 0x829210 (called by FUN_00822af0 and FUN_008271e0): a graph added to
     * the array under its lock */
    void FUN_00829210(Object016c7948 *path); /* derived name */

    /* a graph taken out of the array under its lock, its nodes and edges
     * given up first (FUN_00822b10): FUN_00829210's counterpart. In line at
     * its one use, by the link: the null test of the reference made of the
     * graph stands again after FUN_008271e0's own (0x8286d0, 0x828b64) */
    void removePath(Object016c7948 *path) /* derived name */
    {
        paths.lock.lock();
        const int index = paths.indexOf(Ref00503fb0<Object016c7948>(path));
        if (index >= 0) {
            paths.at(index).get()->FUN_00822b10();
            paths.removeUnordered(index);
        }
        paths.lock.unlock();
    }

    /* +0x98: 1 once slot 5 has run, 2 while `namec0` waits to be loaded
     * (0x829640 to 0x829697; FUN_008271e0 sets 2) */
    int flags98; /* derived name */
    u8 unknown9c[0x4];
    /* +0xa0: the graphs (its append is 0x829810, its removal 0x8298d0) */
    Array01343a80<Ref00503fb0<Object016c7948>> paths; /* derived name */
    Ref00503fb0<Object016b9108> heldb8;               /* +0xb8: a node's child (FUN_008293f0) */
    Name namec0;                                      /* +0xc0: the name slot 5 loads */

  private:
    /* the reference at +0xc8 emptied when it holds one, then
     * FUN_00822b10 run on each graph of the array and its reference emptied, under the
     * array's lock; the destructor's work (its addresses are formed apart
     * from the members' own releases after it: 0x826cc9, 0x826f4f) */
    void tearDown() /* derived name */
    {
        if (heldc8.get())
            heldc8.clear();
        paths.lock.lock();
        for (unsigned i = 0; i < paths.size(); ++i) {
            paths.at(i).get()->FUN_00822b10();
            paths.at(i).clear();
        }
        paths.lock.unlock();
    }

    Ref00503fb0<Object016b9108> heldc8; /* +0xc8: its class not traced */
    float timed0; /* +0xd0: the frames' time added up by slot 5; derived name */
    u8 unknownd4[0x4];
};

/* derived name: the type of Object016aeb28, registered "PathManager"
 * (regs.txt: 0xd8 bytes, parent "Task", FUN_00824120 0x824cf7) */
extern Type00503fb0 *D_581bb90;

#endif
