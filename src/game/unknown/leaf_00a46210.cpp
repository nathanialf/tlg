/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived names: a script C function (no direct caller): the truths of its
 * first two arguments and of its third when there are three (0 otherwise)
 * passed as integers to slot 13 of the sound object at +0x100 of the object
 * the pointer at 0x5938c40 holds (each truth is widened where it is read,
 * 0xa46278, 0xa4627f and 0xa462b7, not at the call); returns 0 (no
 * results). */
class Sound05938c40_100 /* derived name */
{
  public:
    virtual void slot0();                     /* derived name; not traced */
    virtual void slot1();                     /* derived name; not traced */
    virtual void slot2();                     /* derived name; not traced */
    virtual void slot3();                     /* derived name; not traced */
    virtual void slot4();                     /* derived name; not traced */
    virtual void slot5();                     /* derived name; not traced */
    virtual void slot6();                     /* derived name; not traced */
    virtual void slot7();                     /* derived name; not traced */
    virtual void slot8();                     /* derived name; not traced */
    virtual void setPause(bool paused);       /* slot 9, derived name */
    virtual void setPauseSystem(bool paused); /* slot 10, derived name */
    virtual void slot11();                    /* derived name; not traced */
    virtual void slot12();                    /* derived name; not traced */
    virtual void slot13(int a, int b, int c); /* derived name */
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0x100];
    Sound05938c40_100 *unknown100; /* +0x100 */
};

extern Object05938c40 *D_5938c40;

int FUN_00a46210(lua_State *state) /* derived name */
{
    int a = toBoolean(state, 1);
    int b = toBoolean(state, 2);
    int c = argumentCount(state) >= 3 ? toBoolean(state, 3) : 0;
    D_5938c40->unknown100->slot13(a, b, c);
    return 0;
}
