/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the counted object leaf_00a51bc0.cpp's array holds
 * references to */
struct Counted00a51bc0 : Counted00c14bc0 { /* derived name */
};

/* derived names: one of those objects, asked for a value by slot 45 of its
 * vtable (`call [rax+0x168]`, the answer in xmm0); slots 3 to 44 not
 * traced */
struct Object00a53eb0 : Counted00a51bc0 { /* derived name */
    virtual void slot3();                 /* derived name; not traced */
    virtual void slot4();                 /* derived name; not traced */
    virtual void slot5();                 /* derived name; not traced */
    virtual void slot6();                 /* derived name; not traced */
    virtual void slot7();                 /* derived name; not traced */
    virtual void slot8();                 /* derived name; not traced */
    virtual void slot9();                 /* derived name; not traced */
    virtual void slot10();                /* derived name; not traced */
    virtual void slot11();                /* derived name; not traced */
    virtual void slot12();                /* derived name; not traced */
    virtual void slot13();                /* derived name; not traced */
    virtual void slot14();                /* derived name; not traced */
    virtual void slot15();                /* derived name; not traced */
    virtual void slot16();                /* derived name; not traced */
    virtual void slot17();                /* derived name; not traced */
    virtual void slot18();                /* derived name; not traced */
    virtual void slot19();                /* derived name; not traced */
    virtual void slot20();                /* derived name; not traced */
    virtual void slot21();                /* derived name; not traced */
    virtual void slot22();                /* derived name; not traced */
    virtual void slot23();                /* derived name; not traced */
    virtual void slot24();                /* derived name; not traced */
    virtual void slot25();                /* derived name; not traced */
    virtual void slot26();                /* derived name; not traced */
    virtual void slot27();                /* derived name; not traced */
    virtual void slot28();                /* derived name; not traced */
    virtual void slot29();                /* derived name; not traced */
    virtual void slot30();                /* derived name; not traced */
    virtual void slot31();                /* derived name; not traced */
    virtual void slot32();                /* derived name; not traced */
    virtual void slot33();                /* derived name; not traced */
    virtual void slot34();                /* derived name; not traced */
    virtual void slot35();                /* derived name; not traced */
    virtual void slot36();                /* derived name; not traced */
    virtual void slot37();                /* derived name; not traced */
    virtual void slot38();                /* derived name; not traced */
    virtual void slot39();                /* derived name; not traced */
    virtual void slot40();                /* derived name; not traced */
    virtual void slot41();                /* derived name; not traced */
    virtual void slot42();                /* derived name; not traced */
    virtual void slot43();                /* derived name; not traced */
    virtual void slot44();                /* derived name; not traced */
    virtual float value();                /* derived name; slot 45 */
};

/* derived names: what FUN_00a53eb0 gathers into: the objects (+0x10) and
 * their values (+0x18), either absent, and their count (+0x20) */
struct Gather00a53eb0 { /* derived name */
    u8 unknown0[0x10];
    Array05943280<Ref00503fb0<Counted00a51bc0>> *objects; /* +0x10 */
    Array05943280<float> *values;                         /* +0x18 */
    int count;                                            /* +0x20 */
};

void FUN_00a51bc0(Array05943280<Ref00503fb0<Counted00a51bc0>> *array,
                  const Ref00503fb0<Counted00a51bc0> &value); /* derived name */

/* FUN_00a53eb0 (its callers not traced; returns 1 to go on): an object
 * whose value is above zero is counted, a reference to it appended to the
 * objects and its value to the values where they are given */
// NONMATCHING: mini (with leaf_00a51bc0.cpp, whose body tells the link the reference is only read)
// 446 bytes against 443, 99/118. Left: the object and its count's address swap rbx and r13, and the
// drop's first compare reads `[rbx+8]` from the object where the base reads `[rbx]` through the
// address the raise formed (lea kept for both); and the flag's thread-local read is the probe's
// call form (`lea rdi; call`) where the base reads fs:[0] (the whole module's model, not checked).
int FUN_00a53eb0(Object00a53eb0 *object, Gather00a53eb0 *gather) /* derived name */
{
    const float value = object->value();
    if (value > 0) {
        Array05943280<Ref00503fb0<Counted00a51bc0>> *objects = gather->objects;
        Array05943280<float> *values = gather->values;
        if (objects)
            FUN_00a51bc0(objects, Ref00503fb0<Counted00a51bc0>(object));
        if (values)
            values->push(value);
        ++gather->count;
    }
    return 1;
}
