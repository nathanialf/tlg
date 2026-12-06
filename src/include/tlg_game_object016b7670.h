/* src/include/tlg_game_object016b7670.h: the class whose vtable is at
 * 0x16b7670, a base of game classes (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT016B7670_H
#define TLG_GAME_OBJECT016B7670_H

#include "tlg_types.h"

/* derived names: the class whose vtable is at 0x16b7670
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00bc3620
 * and its complete destructor FUN_00bc3780, after its canary set-up; that
 * row named for it, D15). The classes derived from it tail-call that
 * destructor from their own (leaf_00b893e0.cpp, leaf_00b89eb0.cpp,
 * leaf_00bc3b10.cpp, leaf_013c96e0.cpp). Every object is an entry of one
 * list, kept under one lock (func_00bc3900.cpp): the constructor enters it
 * at the head, the destructor takes it out (Object00f0e560's links: the
 * pointer that points at the entry at +0x10, the next entry at +0x18). The
 * destructor, the key function, is in that unit, so it emits the vtable
 * (two slots: the complete destructor and the deleting one 0xbc38e0). */
class Object016b7670 /* derived name */
{
  public:
    /* FUN_00bc3620 (func_00bc3900.cpp) */
    Object016b7670();

    virtual ~Object016b7670();

    /* a reference given back: the count at +0x8 taken down in place, the
     * holder of the last one deleting the object through slot 1 (FUN_00df3a10
     * on the texture at +0x90 of its holder: `mov eax, [rdi+8]; lea ecx,
     * [rax-1]; cmp eax, 1; mov [rdi+8], ecx; jg`, then `call [rax+8]`) */
    void Release() /* derived name, as JsUnknown's */
    {
        if (--unknown8 <= 0)
            delete this;
    }

  private:
    int unknown8; /* +0x8: the reference count, 1 from the constructor */
    u8 unknownc[0x4];
    Object016b7670 **link10; /* +0x10: the pointer that points at this entry */
    Object016b7670 *next18;  /* +0x18: the next entry of the list */
};

#endif
