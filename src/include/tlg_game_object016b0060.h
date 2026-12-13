/* src/include/tlg_game_object016b0060.h: the class whose vtable is at 0x016b0060 (game region;
 * docs/TARGETS.md). The registered fields' names are noted; the others are
 * derived. */
#ifndef TLG_GAME_OBJECT016B0060_H
#define TLG_GAME_OBJECT016B0060_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"

/* derived name: the counted object the array of references of the class
 * below refers to; nothing of it is traced but its base. */
class Node008bf4b0 : public Object016b9108 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16b0060
 * (config/vtables.derived.base.txt, stored by FUN_008bf290 FUN_008bf4b0),
 * derived from Object016b9108: its destructor FUN_008bf4b0 ends with that
 * class's (the vtable 0x16b9108 stored, the Names at +0x10 and +0xc
 * released). Its members are traced only where the destructor releases
 * them: a Name at +0x2c, an array of counted references at +0x30, an array of Names at +0x48, three counted references from +0x60, an array of counted references at +0x78 and seven counted references from +0x90. */
class Object016b0060 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_008bf290 (BreakEvent, regs FUN_008c25c0
     * 0x8c816c: 0xc8 bytes): every field zero or empty, the arrays with
     * their owner indices and locks (0x8bf2cd to 0x8bf471) */
    Object016b0060(const Name &name) : Object016b9108(name), flag(0), startPoint(0) {}

    virtual ~Object016b0060();

  private:
    int flag;                                          /* +0x24 */
    int startPoint;                                    /* +0x28 */
    Name eventName;                                    /* +0x2c */
    Array01343a80<Ref00503fb0<Object016b9108>> refs30; /* +0x30: registered BreakEvent */
    Array01343a80<Name> names48;                       /* +0x48: registered previous_name */
    AtomicRef0045c470<Object016b9108> held60;          /* +0x60: registered BreakObject */
    AtomicRef0045c470<Object016b9108> held68;          /* +0x68: registered BreakObjectArray */
    AtomicRef0045c470<Object016b9108> held70; /* +0x70: registered BreakPartialObjectArray */
    /* +0x78: registered BreakEventLink: an array of counted references
     * (references to a class of its own: the instantiation has this one
     * caller, and its destructor is inlined, where the one at +0x30 is
     * called) */
    Array01343a80<AtomicRef0045c470<Node008bf4b0>> refs78;
    AtomicRef0045c470<Object016b9108> held90; /* +0x90: registered callback_enter */
    AtomicRef0045c470<Object016b9108> held98; /* +0x98: a counted reference */
    AtomicRef0045c470<Object016b9108> helda0; /* +0xa0: a counted reference */
    AtomicRef0045c470<Object016b9108> helda8; /* +0xa8: a counted reference */
    AtomicRef0045c470<Object016b9108> heldb0; /* +0xb0: a counted reference */
    AtomicRef0045c470<Object016b9108> heldb8; /* +0xb8: a counted reference */
    AtomicRef0045c470<Object016b9108> heldc0; /* +0xc0: a counted reference */
};

#endif
