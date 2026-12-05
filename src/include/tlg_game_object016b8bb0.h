/* src/include/tlg_game_object016b8bb0.h: the heap whose vtable is at
 * 0x16b8bb0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B8BB0_H
#define TLG_GAME_OBJECT016B8BB0_H

#include "tlg_types.h"
#include "tlg_game_block.h"

struct Owner00c9e2b0; /* derived name: leaf_00c9e2b0.cpp */

/* derived names: the class whose vtable is at 0x16b8bb0
 * (config/vtables.derived.base.txt, stored by FUN_001bd010, FUN_001db8b0,
 * FUN_00783b40, FUN_00949e10, FUN_009c3230 and FUN_00a8b610, each of which
 * builds one in place of 0x48 bytes under its owner's name and hands it a
 * block, FUN_00c9e680), a heap of the table: a block at +0x28, given back to
 * the object at 0x5938c40 when the int at +0x30 is set, else released to its
 * heap, and the owner at +0x38 whose mutex is destroyed with it. Slots 4 to
 * 7 are its own (FUN_00c9e850, FUN_00ca0090, FUN_00ca0b80, FUN_00ca1e60). */
class Object016b8bb0 : public Owner05943280 /* derived name */
{
  public:
    /* the base built under the name, the four fields cleared, then +0x1c
     * set (0xa8ba94: the vptr, +0x28 to +0x40, then `mov dword [r12+0x1c],
     * 1`) */
    explicit Object016b8bb0(const char *name)
        : Owner05943280(name), block28(0), fromGame30(0), owner38(0), unknown40(0)
    {
        unknown1c = 1;
    }

    virtual ~Object016b8bb0();

    void *block28;          /* +0x28 */
    int fromGame30;         /* +0x30 */
    Owner00c9e2b0 *owner38; /* +0x38 */
    int unknown40;          /* +0x40: zero from the constructor; not traced */
};

/* derived name: the heap set up over a block of `size` bytes (not
 * written) */
void FUN_00c9e680(Object016b8bb0 *heap, void *block, unsigned size);

#endif
