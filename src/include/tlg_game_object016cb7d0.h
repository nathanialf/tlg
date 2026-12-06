/* src/include/tlg_game_object016cb7d0.h: the class whose vtable is 0x16cb7d0
 * and whose destructor is 0x13671a0, a base of other game classes (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CB7D0_H
#define TLG_GAME_OBJECT016CB7D0_H

#include "tlg_game_node.h"
#include "tlg_game_object00ced570.h"

/* derived names: the class whose vtable is at 0x16cb7d0
 * (config/vtables.derived.base.txt, stored by its complete destructor
 * FUN_013671a0), derived from Object00ced570 (0x13671bf tail-calls
 * 0xced570). The classes derived from it tail-call that destructor from
 * their own (the files that include this header). Its own slots are not
 * traced; its fields are traced only where its destructor releases them:
 * two counted references at +0x68 and +0x70, the last first. The
 * destructor is the key function (leaf_013671a0.cpp). */
extern bool D_5946608; /* derived name: picks the constructor's value at +0x60 */

class Object016cb7d0 : public Object00ced570 /* derived name */
{
  public:
    /* inlined into the derived class's constructor (0x7b2850): the base's
     * +0x50 given 2, +0x5c 2 and +0x60 chosen by the flag at 0x5946608
     * (`cmovne`) */
    Object016cb7d0(const Name &name)
        : Object00ced570(name, 2), unknown60(D_5946608 ? 0xc7001b : 0x5b), unknown64(0)
    {
        unknown5c = 2;
    }

    virtual ~Object016cb7d0();

  protected:
    /* a change to either int sets the root's flag bit 2 (`or byte [r14+0x20],
     * 4` only where the value differs, 0x7b2a4a and 0x7b2a5e), as the state
     * of tlg_game_object00774560.h does at +0x60 and +0x64 */
    void setUnknown5c(int value) /* derived name */
    {
        if (unknown5c != value) {
            unknown5c = value;
            flags |= 4;
        }
    }

    void setUnknown60(int value) /* derived name */
    {
        if (unknown60 != value) {
            unknown60 = value;
            flags |= 4;
        }
    }

  private:
    int unknown60; /* +0x60 */
    int unknown64; /* +0x64 */

  protected:
    Ref00503fb0<Object016b9108> held68; /* +0x68: emptied by Object016b9a30's slot 7 */

  private:
    Ref00503fb0<Object016b9108> held70; /* +0x70 */
};

#endif
