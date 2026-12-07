/* src/include/tlg_game_shared.h: the pointer that holds one reference to
 * a render object (JsUnknown, tlg_game_jsunknown.h: its 64-bit count at
 * +0x8 taken down by `lock xadd`, slot 2 called for the last reference)
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_SHARED_H
#define TLG_GAME_SHARED_H

#include "tlg_types.h"

#include "tlg_game_jsunknown.h"

/* derived names: the pointer that holds one reference to a shared object:
 * dropped and cleared by reset() and by the destructor (0x901550: `test
 * rdi, rdi; je` around the release, then `mov qword [rbx+0x90], 0`) */
template <class T> class SharedRef00901550 /* derived name */
{
  public:
    SharedRef00901550() : object(0) {}

    ~SharedRef00901550()
    {
        reset();
    }

    /* where a maker puts the object it makes (0x901721: `add rax, 0x90`
     * passed as the device's last argument) */
    T **operator&()
    {
        return &object;
    }

    T *get() const /* derived name */
    {
        return object;
    }

    void reset() /* derived name */
    {
        if (object) {
            object->Release();
            object = 0;
        }
    }

  private:
    T *object;
};

/* derived name: a reference held by a plain pointer dropped and the pointer
 * cleared (0xbc3b4a: `test rdi, rdi; je` around the release, then `mov
 * qword [rbx+0x50], 0`), for a holder whose destructor does not drop it
 * (FUN_00bc3b10 hands the object to FUN_00bc3b40 and drops nothing itself).
 * T has Release() (JsUnknown, Counted00bd7e30). */
template <class T> inline void releaseAndClear(T *&object)
{
    if (object) {
        object->Release();
        object = 0;
    }
}

#endif
