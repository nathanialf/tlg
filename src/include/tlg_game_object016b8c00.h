/* src/include/tlg_game_object016b8c00.h: the heap whose vtable is at
 * 0x16b8c00 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B8C00_H
#define TLG_GAME_OBJECT016B8C00_H

#include "tlg_types.h"
#include "tlg_game_block.h"

/* derived names: the class whose vtable is at 0x16b8c00
 * (config/vtables.derived.base.txt, stored by FUN_001bd010, FUN_002212a0,
 * FUN_00c32940, FUN_00c4fdb0, FUN_00cd7ee0 and FUN_00eb3c90), a heap of the
 * table over the C library's allocator, 0x28 bytes (0xeb3ea2: `mov edi,
 * 0x28` before the allocation): slots 4 to 7 are its own (FUN_00ca2540
 * and FUN_00ca25c0, leaf_00ca2540.cpp; FUN_00ca26a0; FUN_00ca2510). Its
 * complete destructor FUN_00ca24c0 (the key function, leaf_00ca24c0.cpp) is
 * the base's in line; FUN_00ca24e0 is the deleting one. */
class Object016b8c00 : public Owner05943280 /* derived name */
{
  public:
    /* the base built under the name, then +0x1c cleared after the vptr
     * (0xeb3ecc: the vptr, then `mov dword [r15+0x1c], 0`) */
    explicit Object016b8c00(const char *name) : Owner05943280(name)
    {
        unknown1c = 0;
    }

    virtual ~Object016b8c00();
};

#endif
