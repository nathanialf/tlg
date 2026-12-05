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
class Object016cb7d0 : public Object00ced570 /* derived name */
{
  public:
    virtual ~Object016cb7d0();

  private:
    u8 unknown60[0x8];
    Ref00503fb0<Object016b9108> held68; /* +0x68 */
    Ref00503fb0<Object016b9108> held70; /* +0x70 */
};

#endif
