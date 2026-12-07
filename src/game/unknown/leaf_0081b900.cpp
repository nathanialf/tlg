/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ba190.h"

/* derived name: the type the listener chains to, the parent of the type
 * whose objects it is told of (`mov rax, [0x5948180]` at 0x81b994) */
extern Type00503fb0 *D_5948180;

/* derived names: one part of the model below; bit 0 of +0x80 set for a
 * shown part (`or byte [rcx+0x80], 1` at 0x81b92b) */
struct Part0081b900 { /* derived name */
    u8 unknown0[0x80];
    unsigned flags; /* +0x80 */
};

/* derived names: a list of parts, its count read again after each store
 * (0x81b98a); taken by an int index (`movsxd rdi, ecx` at 0x81b964 with the
 * unsigned counter kept 32 bits wide) */
struct PartList0081b900 { /* derived name */

    Part0081b900 *operator[](int index) const
    {
        return parts[index];
    }

    Part0081b900 **parts; /* +0x0 */
    unsigned count;       /* +0x8 */
};

/* derived names: the object the class at 0x16ae900 holds at +0x88, or at
 * +0x80 when that one is empty: three parts at +0x48 to +0x58, then the
 * list of parts at +0x60 */
class Model0081b900 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x24];
    Part0081b900 *part48;   /* +0x48 */
    Part0081b900 *part50;   /* +0x50 */
    Part0081b900 *part58;   /* +0x58 */
    PartList0081b900 parts; /* +0x60 */
};

/* the class whose vtable is at 0x16ae900 (config/vtables.base.txt), 0x100
 * bytes over the class at 0x16ba190, made by FUN_0081b200 */
class Object016ae900 : public Object016ba190
{
};

/* derived names: the listener of the type of the class at 0x16ae900, the
 * object at 0x17ac668 (vtable 0x16ae8b8, registered by FUN_0081bb10); slot
 * 0 is 0x1af750 */
class TypeListener016ae8b8 : public TypeListener00cbc5a0 /* derived name */
{
  public:
    void slot1(Object016b9108 *object);
};

/* the flag's select: the hidden value defined first and the shown one
 * assigned under `i < 28` keeps the compare `ult 28` with the shown value
 * the cmov's destination (`or eax, 1; and edx, -2; cmovae eax, edx`,
 * cookbook 36946); a ternary either way round or an if/else does not
 * (round 1136C) */
/* derived name: slot 1, FUN_0081b900: the model's three parts and its
 * first 28 parts shown, the rest hidden; then the parent type's listener
 * told the same */
void TypeListener016ae8b8::slot1(Object016b9108 *object)
{
    Object016ae900 *self = static_cast<Object016ae900 *>(object);
    Model0081b900 *model =
        static_cast<Model0081b900 *>((self->held88.get() ? self->held88 : self->held80).get());
    if (model) {
        if (model->part48)
            model->part48->flags |= 1;
        if (model->part50)
            model->part50->flags |= 1;
        if (model->part58)
            model->part58->flags |= 1;
        for (unsigned i = 0; i < model->parts.count; ++i) {
            if (Part0081b900 *part = model->parts[i]) {
                unsigned flags = part->flags & ~1u;
                if (i < 28)
                    flags = part->flags | 1;
                part->flags = flags;
            }
        }
    }
    D_5948180->listener->slot1(object);
}
