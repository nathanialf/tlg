/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00b0ea40: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_libc.h"
#include "tlg_game_object016cc130.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x5831bc8]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5831bc8;

/* derived name: the creator of Object016b4c60, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x80 bytes
 * are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * root's constructor 0xcb6310 a call, Object016cc130's and the class's
 * own inlined after it. */
Object016b9108 *FUN_00b0ea40(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b4c60));
    D_59458a4.lock();
    D_59458a8 = D_5831bc8;
    return new (memory) Object016b4c60(name);
}

/* derived names: the argument of slot 5 of Object016cc130's family, seen
 * from here: its first quad handed on to the children (leaf_00869ec0.cpp),
 * a direction at +0x20 */
struct Argument016cc130 { /* derived name */
    u64 unknown0;         /* +0x0 */
    u8 unknown8[0x18];
    float directionX, directionY, directionZ; /* +0x20 */
};

struct Object05938c40 { /* derived name: the object, seen from here */
    u8 unknown0[0x1a8];
    int unknown1a8; /* +0x1a8 */
};

extern Object05938c40 *D_5938c40;

/* derived names: the objects an Object016cc130 holds counted references to,
 * as leaf_00869ec0.cpp's: slot 5 takes an int and a quad, the int at +0x48
 * is read after it */
class Child00b0ec20 : public Object016b9108 /* derived name */
{
  public:
    virtual void slot5(int value, u64 argument); /* derived name */

    u8 unknown24[0x24];
    int unknown48; /* +0x48 */
};

/* slot 5: the angle of the argument's direction from the y axis picks one of
 * the five nodes, a quarter turn each from straight up (the cosine clamped
 * to -1..1, its arc cosine times 4 / pi rounded); without one 0. The node's
 * children's slot 5 run with the int at +0x1a8 of the object at 0x5938c40
 * and the argument's first quad, noting whether any is on (the int at
 * +0x48) and whether any is off; none on, or mixed while the node's bit 1
 * is set, gives 0; otherwise 1 when its bit 0 is set, else its own slot 5
 * (leaf_00869ec0.cpp's step for one child) */
int Object016b4c60::slot5(Argument016cc130 *argument)
{
    const float length = sqrtf(argument->directionX * argument->directionX +
                               argument->directionY * argument->directionY +
                               argument->directionZ * argument->directionZ);
    float cosine = argument->directionY / length;
    cosine = cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f);
    const int sector = static_cast<int>(acosf(cosine) * (4.0f / 3.14159265f) + 0.5f);
    Object016cc130 *node = static_cast<Object016cc130 *>(unknown58[sector].get());
    if (!node)
        return 0;
    Array01343a80<Ref00503fb0<Object016b9108>> &references = node->references();
    const unsigned number = references.size();
    int on = 0;
    int off = 0;
    for (unsigned j = 0; j < number; ++j) {
        static_cast<Child00b0ec20 *>(references.at(j).get())
            ->slot5(D_5938c40->unknown1a8, argument->unknown0);
        if (static_cast<Child00b0ec20 *>(references.at(j).get())->unknown48)
            on = 1;
        else
            off = 1;
    }
    const int flags = node->flags();
    if (number == 0 || (on && !(off && (flags & 2))))
        return (flags & 1) ? 1 : node->slot5(argument);
    return 0;
}
