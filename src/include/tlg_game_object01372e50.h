/* src/include/tlg_game_object01372e50.h: the class whose destructor is
 * 0x1372e50 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT01372E50_H
#define TLG_GAME_OBJECT01372E50_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the class whose vtable is at 0x16cc378
 * (config/vtables.derived.base.txt, stored by FUN_00886dc0, FUN_0088b4e0,
 * FUN_008a4490 and FUN_01372e50): two slots, the destructors. A member at
 * +0x10 of the 64-byte records FUN_01372960 empties (so 0x30 bytes). Four
 * counted references from +0x8; the destructor (leaf_01372e40.cpp) hands
 * the ones at +0x10 and +0x20 to FUN_00c57220 before the members go, so
 * those two are scene nodes. The rest is not traced. */
class Object016cc378 /* derived name */
{
  public:
    virtual ~Object016cc378();

  private:
    Ref00503fb0<Object016b9108> held8;  /* +0x8 */
    Ref00503fb0<Object016b85e0> node10; /* +0x10 */
    Ref00503fb0<Object016b9108> held18; /* +0x18 */
    Ref00503fb0<Object016b85e0> node20; /* +0x20 */
    u8 unknown28[0x8];
};

/* derived names: 64 bytes, a name, a counted reference and an
 * Object016cc378 (0x1372960: `shl rbx, 6`, the member at +0x10 destroyed
 * first by 0x1372e50, then the reference at +0x8 and the name) */
struct Entry01372960 /* derived name */
{
    Name name0;                           /* +0x0 */
    Ref00503fb0<Object016b9108> unknown8; /* +0x8 */
    Object016cc378 unknown10;             /* +0x10 */
};

#endif
