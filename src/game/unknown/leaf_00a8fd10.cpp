/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"

/* derived names: what the first entry of a holder's list is doing: the int
 * at +0x28 (0x24 to 0x26 and 1 are what FUN_00a8fd10 asks for) */
struct Entry00a8fd10 { /* derived name */
    u8 unknown0[0x28];
    int state28; /* +0x28 */
};

/* derived names: the object at +0x10 of the argument: a list of entries at
 * +0xa8 */
struct Holder00a8fd10 { /* derived name */
    u8 unknown0[0xa8];
    Array05943280<Entry00a8fd10 *> entries; /* +0xa8 */

    Entry00a8fd10 *first() const /* derived name */
    {
        return entries.size() ? entries.at(0) : 0;
    }

    bool isState24To26() const /* derived name */
    {
        const Entry00a8fd10 *entry = first();
        return entry ? entry->state28 >= 0x24 && entry->state28 <= 0x26 : false;
    }

    bool isState1() const /* derived name */
    {
        const Entry00a8fd10 *entry = first();
        return entry ? entry->state28 == 1 : false;
    }
};

struct Argument00a8fd10 { /* derived name */
    u8 unknown0[0x10];
    Holder00a8fd10 *holder; /* +0x10 */
};

/* derived names: the object: three ints at +0x1b0 (whether the holder's
 * first entry is in the states 0x24 to 0x26 now), +0x1b4 (whether it has
 * just left them) and +0x1b8 (whether it is in the state 1); slot 28 of its
 * vtable is called last */
class Object00a8fd10 /* derived name */
{
  public:
    virtual void slot0();                            /* derived name; not traced */
    virtual void slot1();                            /* derived name; not traced */
    virtual void slot2();                            /* derived name; not traced */
    virtual void slot3();                            /* derived name; not traced */
    virtual void slot4();                            /* derived name; not traced */
    virtual void slot5();                            /* derived name; not traced */
    virtual void slot6();                            /* derived name; not traced */
    virtual void slot7();                            /* derived name; not traced */
    virtual void slot8();                            /* derived name; not traced */
    virtual void slot9();                            /* derived name; not traced */
    virtual void slot10();                           /* derived name; not traced */
    virtual void slot11();                           /* derived name; not traced */
    virtual void slot12();                           /* derived name; not traced */
    virtual void slot13();                           /* derived name; not traced */
    virtual void slot14();                           /* derived name; not traced */
    virtual void slot15();                           /* derived name; not traced */
    virtual void slot16();                           /* derived name; not traced */
    virtual void slot17();                           /* derived name; not traced */
    virtual void slot18();                           /* derived name; not traced */
    virtual void slot19();                           /* derived name; not traced */
    virtual void slot20();                           /* derived name; not traced */
    virtual void slot21();                           /* derived name; not traced */
    virtual void slot22();                           /* derived name; not traced */
    virtual void slot23();                           /* derived name; not traced */
    virtual void slot24();                           /* derived name; not traced */
    virtual void slot25();                           /* derived name; not traced */
    virtual void slot26();                           /* derived name; not traced */
    virtual void slot27();                           /* derived name; not traced */
    virtual void slot28(Argument00a8fd10 *argument); /* derived name */

    u8 unknown8[0x1a8];
    int unknown1b0; /* +0x1b0 */
    int unknown1b4; /* +0x1b4 */
    int unknown1b8; /* +0x1b8 */
};

// NONMATCHING: 171 bytes against 170, 10/47 single-unit (round 908E, 1 compile): both tests of the first entry
// and the tail call are the base's. One residual: the base keeps the new value of +0x1b0 as an int (edx, zero
// without a holder) to the end and chooses there (`test edx, edx; sete cl; test eax, eax; jne; xor ecx, ecx`,
// 0xa8fd9a: a byte select on the old value), where this build inverts the flag inside the holder's block (`xor
// cl, 1`) and ands it with the old value's test. Lead: InstCombine's FoldOpIntoPhi moved the `== 0` into the
// phi here and did not in the base, and the base's select is not an `and`: the last statement's form.
void FUN_00a8fd10(Object00a8fd10 *self, Argument00a8fd10 *argument) /* derived name */
{
    const int before = self->unknown1b0;
    self->unknown1b0 = 0;
    self->unknown1b8 = 0;
    if (const Holder00a8fd10 *holder = argument->holder) {
        self->unknown1b0 = holder->isState24To26();
        self->unknown1b8 = holder->isState1();
    }
    self->unknown1b4 = before && !self->unknown1b0;
    self->slot28(argument);
}
