/* src/include/tlg_game_object016aeb70.h: the class whose vtable is at 0x016aeb70 (game region;
 * docs/TARGETS.md). The registered fields' names are noted; the others are
 * derived. */
#ifndef TLG_GAME_OBJECT016AEB70_H
#define TLG_GAME_OBJECT016AEB70_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"

class Object016aeb70; /* derived name */

/* derived name: the one object of the class, set by its constructor
 * (`mov [0x581bce0], r15` at 0x829c3e) and cleared by its destructor
 * (`mov qword [0x581bce0], 0` at 0x82a82c, before the members go) */
extern Object016aeb70 *D_581bce0;

/* derived names: the class whose vtable is at 0x16aeb70
 * (config/vtables.derived.base.txt, stored by FUN_00829a40 FUN_0082a810),
 * derived from Object016b9108: its destructor FUN_0082a810 ends with that
 * class's (the vtable 0x16b9108 stored, the Names at +0x10 and +0xc
 * released). Its members are traced only where the destructor releases
 * them: a counted reference at +0x28, two arrays of counted references
 * (destroyed by FUN_0134f620) at +0x30 and +0x78 and two arrays of Names
 * between them (the loops over `[r12+rbx*4]` with the counts at +0x68 and
 * +0x50, each block released after its loop). */
class Object016aeb70 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00829a40 (Permanents, regs FUN_00829c80
     * 0x82a659: 0x90 bytes): the reference and the four arrays empty (each
     * with its owner index and its lock), then the body: the one object
     * this one and bit 0 of the root's flags at +0x16 set (0x829c3e,
     * 0x829c45) */
    Object016aeb70(const Name &name) : Object016b9108(name)
    {
        D_581bce0 = this;
        flags16 |= 1;
    }

    virtual ~Object016aeb70();

  private:
    AtomicRef0045c470<Object016b9108> held28;           /* +0x28: registered SceneRoot */
    Array01343a80<Ref00503fb0<Object016b9108>> array30; /* +0x30: registered Entity */
    Array01343a80<Name> names48;                        /* +0x48: registered watchTypes */
    Array01343a80<Name> names60;                        /* +0x60: registered watchSubTypes */
    Array01343a80<Ref00503fb0<Object016b9108>> array78; /* +0x78: registered objects */
};

#endif
