/* src/include/tlg_game_object01372e50.h: the class whose destructor is
 * 0x1372e50 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT01372E50_H
#define TLG_GAME_OBJECT01372E50_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* derived names: the class whose destructor is 0x1372e50 (its row named for
 * it, D15), a base of Object01372e40 (leaf_01372e40.cpp) and a member at
 * +0x10 of the 64-byte records FUN_01372960 empties (so 0x30 bytes); the
 * destructor is not written and the fields are not traced */
class Object01372e50 /* derived name */
{
  public:
    virtual ~Object01372e50();

  private:
    u8 unknown8[0x28];
};

/* derived names: 64 bytes, a name, a counted reference and an
 * Object01372e50 (0x1372960: `shl rbx, 6`, the member at +0x10 destroyed
 * first by 0x1372e50, then the reference at +0x8 and the name) */
struct Entry01372960 /* derived name */
{
    Name name0;                           /* +0x0 */
    Ref00503fb0<Object016b9108> unknown8; /* +0x8 */
    Object01372e50 unknown10;             /* +0x10 */
};

#endif
