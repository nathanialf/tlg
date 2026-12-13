/* src/include/tlg_game_object016b8188.h: the class whose vtable is at 0x016b8188 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B8188_H
#define TLG_GAME_OBJECT016B8188_H

#include <algorithm>
#include "tlg_game_array01343a80.h"
#include "tlg_game_cache0138e140.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c19c80.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108kind.h"
#include "tlg_libc.h"

/* derived names: the class whose vtable is at 0x16b8188
 * (config/vtables.derived.base.txt), derived from Object016b9108: bit 0 of
 * the flags at +0x28 picks a child at random, and an array of counted
 * references at +0x30, the children, whose elements its destructor's body
 * releases, the block kept for the array's own destructor (0x134f620).
 * FUN_00c1d150, slot 1, is the deleting destructor; slot 5 runs one child
 * (FUN_00c1d170), slot 6 is FUN_00c1b350. The other fields are not
 * traced. */
class Object016b8188 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creator FUN_00c1ccc0 (BhvSwitch, regs FUN_00e03660
     * 0xe05699: 0x48 bytes, parent BhvNode): the kind zero, the children
     * empty with their owner index and lock, then the body's kind 6 and
     * flags zero (one quadword store at +0x24) */
    Object016b8188(const Name &name) : Object016b9108Kind(name)
    {
        kind = 6;
        flags28 = 0;
    }

    virtual ~Object016b8188();
    virtual void slot5(Holder00c19e60 *holder); /* derived name: FUN_00c1d170 */
    virtual void slot6();                       /* derived name; FUN_00c1b350, not traced */

  private:
    u32 flags28; /* +0x28: registered flags */
    u8 unknown2c[0x4];
    Array01343a80<Ref00503fb0<Object016b9108>> children; /* +0x30: registered BhvNode */
};

#endif
