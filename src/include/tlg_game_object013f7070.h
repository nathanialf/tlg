/* src/include/tlg_game_object013f7070.h: the class with no vtable whose
 * destructor is 0x13f7070 (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_OBJECT013F7070_H
#define TLG_GAME_OBJECT013F7070_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016d5528.h"

class Object013f7070;

/* derived name: the counted object the reference at +0x78 holds, which
 * points back at its holder from +0xa0 */
class Linked013f7070 : public Counted00c14bc0
{
  public:
    u8 unknownc[0x94];
    Object013f7070 *holder; /* +0xa0 */
};

/* derived names: a class with no vtable whose destructor is FUN_013f7070
 * (leaf_013f7070.cpp): it unlinks and drops the object it holds at +0x78
 * (the reference emptied by compare-and-swap), then its members go, the two
 * names, the reference and the member at +0x58 (Object016d5528, its
 * destructor in line). 0x1f0 bytes: Object01052d30 holds two, at +0x10 and
 * +0x200 (FUN_01052d30). The other members are not traced. */
class Object013f7070
{
  public:
    ~Object013f7070();

  private:
    u8 unknown0[0x58];
    Object016d5528 member58;            /* +0x58: 0x20 bytes, its list from +0x60 */
    Ref00503fb0<Linked013f7070> linked; /* +0x78 */
    u8 unknown80[0x124];
    Name name1a4; /* +0x1a4 */
    u8 unknown1a8[0x2c];
    Name name1d4; /* +0x1d4 */
    u8 unknown1d8[0x18];
};

#endif
