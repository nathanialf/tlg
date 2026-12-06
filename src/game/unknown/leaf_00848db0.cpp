/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"

/* derived names: one element of the array the query below carries, 16
 * bytes: a counted reference and 8 bytes copied with it (FUN_0133f400
 * moves them as one quadword, 0x133f5b0); the rest is not traced */
struct Hit00848db0 {                    /* derived name */
    Ref00503fb0<Object016b9108> object; /* +0x0 */
    u8 unknown8[0x8];
};

typedef Array01343a80<Hit00848db0> Hits00848db0; /* derived name */

/* derived names: what FUN_0133f400 hands each entry of the list the
 * pointer at 0x581ce88 holds (FUN_00cb8490): its array and a float */
struct Query00848db0 {  /* derived name */
    Hits00848db0 *hits; /* +0x0 */
    float value;        /* +0x8 */
};

/* derived names: the entry; slot 9 takes an array and the float, the
 * slots before it are not traced */
class Object00848db0 /* derived name */
{
  public:
    virtual void slot0();                                /* derived name; not traced */
    virtual void slot1();                                /* derived name; not traced */
    virtual void slot2();                                /* derived name; not traced */
    virtual void slot3();                                /* derived name; not traced */
    virtual void slot4();                                /* derived name; not traced */
    virtual void slot5();                                /* derived name; not traced */
    virtual void slot6();                                /* derived name; not traced */
    virtual void slot7();                                /* derived name; not traced */
    virtual void slot8();                                /* derived name; not traced */
    virtual void slot9(Hits00848db0 *hits, float value); /* derived name */

    u8 unknown8[0x28];
    int unknown30; /* +0x30 */
    u8 unknown34[0x68];
    u32 flags9c; /* +0x9c: bit 0 tested, bit 8 cleared here */
    u8 unknowna0[0x40];
    int unknowne0; /* +0xe0 */
    int unknowne4; /* +0xe4 */
};

/* derived names: the entry's slot 9 with the query's array and float when
 * +0x30 is set, bit 0 of +0x9c clear and +0xe0 zero; else, when +0xe4 is
 * set, with an array of its own that is dropped after, and bit 8 of +0x9c
 * cleared. Returns 1. Its address is taken by FUN_0133f400. */
int FUN_00848db0(Object00848db0 *self, const Query00848db0 *query) /* derived name */
{
    if (self->unknown30 && !(self->flags9c & 1) && !self->unknowne0) {
        self->slot9(query->hits, query->value);
        return 1;
    }
    if (self->unknowne4) {
        Hits00848db0 hits;
        self->slot9(&hits, query->value);
    }
    self->flags9c &= ~0x100u;
    return 1;
}
