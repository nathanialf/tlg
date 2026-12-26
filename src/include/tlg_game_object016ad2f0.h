/* src/include/tlg_game_object016ad2f0.h: the class whose vtable is at
 * 0x16ad2f0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AD2F0_H
#define TLG_GAME_OBJECT016AD2F0_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00774560.h"
#include "tlg_math.h"

/* derived names: a pointer, a counted reference and an int, twice in the
 * class below (+0x100 and +0x130): the constructor nulls the pointer and the
 * reference, one 16-byte clear made in this constructor before it is inlined
 * (the clear at +0x130 is stored before the 20 bytes from +0xfc); the class's
 * constructor body empties both again in the same order. */
struct Held016ad2f0 { /* derived name */

    Held016ad2f0() : unknown0(0) {}

    void clear() /* derived name */
    {
        held.clear();
        unknown0 = 0;
        unknown10 = 0.0f;
    }

    u64 unknown0; /* +0x0: zero from the constructor; the value of the point's support */
    /* +0x8: a counted reference another thread may replace, emptied by
     * compare-and-swap, released by the destructor (the pointer cleared,
     * `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    AtomicRef0045c470<Object016b9108> held;
    /* +0x10: zero from the class's constructor; how far along the point's
     * side the holder is (`vmulss` at 0x77b59a, `vmovss` at 0x77b1b9) */
    float unknown10;
};

/* derived names: the class whose vtable is at 0x16ad2f0
 * (config/vtables.derived.base.txt, stored by FUN_0077a9d0 FUN_0077ac30), derived from
 * Object00774560: slots 2 to 22 are the base's or override them.
 * Its own fields are traced only where its destructor FUN_0077ac30 tears them
 * down (the counted references at +0x138, +0x108, the Name at +0xfc), the others where its constructor FUN_0077a9d0 sets
 * them. 0x150 bytes (`mov edi, 0x150` before operator new in its creator
 * FUN_0077a870). */
class Object016ad2f0 : public Object00774560 /* derived name */
{
  public:
    Object016ad2f0(const Name &name); /* FUN_0077a9d0 */
    virtual ~Object016ad2f0();
    virtual void slot7(Start00774760 *pose); /* FUN_0077b4f0 */
    virtual void slot14(Pose0077bac0 *pose); /* FUN_0077bac0 */

  private:
    Name namefc;          /* +0xfc: released by the destructor (`mov eax, [rbx+0xfc]; shl 5`) */
    Held016ad2f0 held100; /* +0x100 */
    /* +0x120: (0, 0, 0, 1.0) from the constructor, one aligned store
     * (`vmovaps [r15+0x120]`); not traced */
    Float4A unknown120;
    Held016ad2f0 held130; /* +0x130 */
};

#endif
