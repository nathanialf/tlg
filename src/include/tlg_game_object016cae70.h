/* src/include/tlg_game_object016cae70.h: the class whose vtable is at
 * 0x16cae70 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CAE70_H
#define TLG_GAME_OBJECT016CAE70_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class of the vtable at 0x16cae70
 * (config/vtables.derived.base.txt), 0x70 bytes (`mov edi, 0x70` before
 * operator new in FUN_005073e0, which makes it value-initialised: the whole
 * object zeroed, then the vptr and the members). A counted object: the
 * maker takes a reference through the count at +0x8 (`lea rcx, [r15+8]`,
 * the `lock inc` behind the released mark). Three locked arrays, each with
 * the heap index and its lock word stored (+0x20/+0x24, +0x38/+0x3c,
 * +0x68/+0x6c). Its complete destructor 0x1354610 releases the block at
 * +0x58, tears down the references at +0x28 (0x134f620), then releases the
 * block at +0x10 as a tail call, and calls no base: the three members
 * destroyed, last first; the deleting one 0x13546c0 is the compiler's. */
class Object016cae70 : public Counted00c14bc0 /* derived name */
{
  public:
    virtual ~Object016cae70();

  private:
    u8 unknownc[0x4];
    /* +0x10, +0x58: their blocks freed with no pass over the elements; the
     * element type is not traced (32-bit here) */
    Array01343a80<u32> array10;
    Array01343a80<Ref00503fb0<Object016b9108>> refs28; /* +0x28 */
    u8 unknown40[0x18];
    Array01343a80<u32> array58; /* +0x58 */
};

#endif
