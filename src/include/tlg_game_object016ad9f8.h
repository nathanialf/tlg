/* src/include/tlg_game_object016ad9f8.h: the class whose vtable is at
 * 0x16ad9f8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AD9F8_H
#define TLG_GAME_OBJECT016AD9F8_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00774560.h"

/* derived names: the class whose vtable is at 0x16ad9f8
 * (config/vtables.derived.base.txt, stored by FUN_0079c900 FUN_0079cad0), derived from
 * Object00774560: slots 2 to 22 are the base's or override them.
 * Its own fields are traced only where its destructor FUN_0079cad0 tears them
 * down (the counted reference at +0x158, the Name at +0xfc); the rest are not traced. */
class Object016ad9f8 : public Object00774560 /* derived name */
{
  public:
    Object016ad9f8(const Name &name); /* FUN_0079c900 */
    virtual ~Object016ad9f8();
    virtual void slot6(const Start00774760 *start); /* FUN_0079cbe0 (func_00775420.cpp) */
    virtual void slot7(Start00774760 *start);       /* FUN_0079ce90 */
    virtual void slot14(Pose0077bac0 *pose);        /* FUN_0079d4a0 */
    virtual void slot17(Pose0077bac0 *pose);        /* FUN_0079d640 */

  private:
    Name namefc;        /* +0xfc: released by the destructor (`mov eax, [rbx+0xfc]; shl 5`) */
    Float4A scale100;   /* +0x100: a scale, set by slot 6 (FUN_0079cbe0); derived name */
    Float4A unknown110; /* +0x110: a velocity, set by slot 6 */
    float unknown120;   /* +0x120: 0.0 from the constructor; not traced */
    float unknown124;   /* +0x124: 4.9 from the constructor; not traced */
    float unknown128;   /* +0x128: 0.0 from the constructor; not traced */
    float unknown12c;   /* +0x12c: 1.0 from the constructor; not traced */
    float unknown130;   /* +0x130: 0.0 from the constructor; not traced */
    float unknown134;   /* +0x134: 0.3 from the constructor; not traced */
    float unknown138;   /* +0x138: 0.0 from the constructor; not traced */
    float unknown13c;   /* +0x13c: 1.0 from the constructor; not traced */
    float unknown140;   /* +0x140: 1.0 from the constructor; not traced */
    float unknown144;   /* +0x144: zero from the constructor; the length again from slot 6 */
    float unknown148;   /* +0x148: zero from the constructor; not traced */
    /* +0x14c to +0x154: zero from slot 6 (FUN_0079cbe0); slot 7 eases +0x154 from the first to the
     * second over the length at +0x144, the time gone at +0x148 (0x79d2f8 to 0x79d343) */
    float unknown14c;
    float unknown150;
    float unknown154;

    /* the value at +0x154 eased toward a target, begun again from where it is when the target moves
     * (0x79d28c to 0x79d343); FUN_00b09040 does the same with its record (0xb090e0 to 0xb09173) */
    void easeTo(float target, float elapsed) /* derived name */
    {
        const float difference = unknown150 - target;
        if ((difference > 0.0f ? difference : -difference) > 0.00001f) {
            unknown148 = 0.0f;
            unknown14c = unknown154;
            unknown150 = target;
        }
        unknown148 += elapsed;
        float share;
        if (unknown144 != 0.0f) {
            share = unknown148 / unknown144;
            share = share < 0.0f ? 0.0f : (share < 1.0f ? share : 1.0f);
        } else
            share = 1.0f;
        unknown154 = unknown14c + (unknown150 - unknown14c) * share;
    }

    /* +0x158: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    AtomicRef0045c470<Object016b9108> held158;
    float unknown160;   /* +0x160: -1.0 from the constructor; not traced */
    u8 unknown164[0xc]; /* the rest of the 0x170 bytes the creator allocates; not traced */
};

#endif
