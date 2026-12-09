/* src/include/tlg_game_object016ba510.h: the class whose vtable is at
 * 0x16ba510 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BA510_H
#define TLG_GAME_OBJECT016BA510_H

#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"

/* the destructor of the five references at +0x240 is instantiated once,
 * in leaf_01346b00.cpp (the base's copy, 0x1346b00): here it is a call
 * when this unit is optimised, so the destructor's loop over the five is
 * unrolled over five calls and the link inlines each (FUN_013b8f60's five
 * releases in line); the reference at +0x288 is of the class whose
 * destructor is inline, released in line before the link, which keeps the
 * complete destructor too large for the deleting one (FUN_013b9290 calls
 * it) */
extern template AtomicRef0045c470<Object016b9108>::~AtomicRef0045c470();

/* derived name: the type of the object the constructor makes and holds at
 * +0x288 (`mov rsi, [0x5948890]` before FUN_00cbc5a0) */
extern Type00503fb0 *D_5948890;

/* derived names: the class of the object the constructor makes, with the
 * making as its own inline function: the name's temporary ends inside it,
 * so its release is gone once the call is known not to change it (the base
 * has none after the call at 0xd487db) */
struct Value00d48670 : Object016b9108 {
    static Value00d48670 *make()
    {
        return static_cast<Value00d48670 *>(FUN_00cbc5a0(D_5945a38, D_5948890, Name(), 0));
    }
};

/* derived names: the class whose vtable is at 0x16ba510
 * (config/vtables.derived.base.txt, stored by FUN_00d48670 FUN_013b8f60), derived from
 * Object016b85e0 (the class whose destructor is 0xc55550): the base's slots and fields are not traced,
 * so the bytes below the first member here are the base's or this class's.
 * Its own fields are traced where its destructor FUN_013b8f60 tears them
 * down (the counted references at +0x288, +0x260, +0x258, +0x250, +0x248,
 * +0x240) and where the creator FUN_00d48670 inlines its constructor; their
 * meaning is not traced. 0x290 bytes (the creator's `mov edi, 0x290`). */
class Object016ba510 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined in the creator FUN_00d48670: the int at +0x238 and the
     * references empty, the indices at +0x26c and +0x270 0 and the length
     * 1.0 (the indices merged into one store: two stores of one type), then
     * an object of the type at 0x5948890 made under the empty name
     * (FUN_00cbc5a0, mode 0) and held at +0x288; the four floats at +0x278
     * are cleared after it (the body: their 16-byte store after the call) */
    Object016ba510(const Name &name)
        : Object016b85e0(name), unknown238(0), current(0), next(0), length(1.0f),
          held288(Value00d48670::make())
    {
        progress = 0.0f;
        unknown27c = 0.0f;
        unknown280 = 0.0f;
        unknown284 = 0.0f;
    }

    virtual ~Object016ba510();

    int unknown238; /* +0x238: zero from the constructor; bit 0 stops the
                     * step of FUN_00d48920 */
    u8 unknown23c[0x4];
    /* +0x240: five counted references, released by the destructor last
     * first (the pointer cleared, `cmp dword [r+8], 0xdeadc0de`, the count
     * dropped); FUN_00d48920 indexes them by +0x26c and +0x270; of the
     * reference class whose destructor is out of line (above) */
    AtomicRef0045c470<Object016b9108> held[5];
    float unknown268; /* +0x268: copied to +0x284 by FUN_00d48920 */
    int current;      /* +0x26c: the index of the reference shown */
    int next;         /* +0x270: the index of the reference blended to */
    float length;     /* +0x274: the time of the blend */
    float progress;   /* +0x278: the blend's fraction, 0 to 1 */
    float unknown27c; /* +0x27c: zero from the constructor; not traced */
    float unknown280; /* +0x280: zero from the constructor; not traced */
    float unknown284; /* +0x284 */
    /* +0x288: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held288;
};

#endif
