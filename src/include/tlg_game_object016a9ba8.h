/* src/include/tlg_game_object016a9ba8.h: the class whose vtable is at 0x16a9ba8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A9BA8_H
#define TLG_GAME_OBJECT016A9BA8_H

#include "tlg_game_name.h"
#include "tlg_game_object016b2930.h"

class Object016b85e0; /* tlg_game_object016b85e0.h: the scene node */
class Object016a9ba8;

/* derived names: what slot 24 reads (FUN_00a8fd10): an entry's kind at
 * +0x28, the entries of its holder at +0xa8 (the pointer and the count) and
 * the holder at +0x10 of slot 24's argument */
struct Entry00a8fd10 { /* derived name */
    u8 unknown0[0x28];
    int kind; /* +0x28 */
};

struct Holder00a8fd10 { /* derived name */
    u8 unknown0[0xa8];
    Entry00a8fd10 **entries; /* +0xa8 */
    unsigned count;          /* +0xb0 */

    /* the first entry, null for none or when there is no entry */
    Entry00a8fd10 *first() const /* derived name */
    {
        return count && entries[0] ? entries[0] : 0;
    }
};

struct Source00a8fd10 { /* derived name */
    u8 unknown0[0x10];
    Holder00a8fd10 *holder; /* +0x10 */
};

/* derived names: the class whose vtable is at 0x16a9ba8
 * (config/vtables.derived.base.txt, stored by FUN_00471620 FUN_00471830), 0x530 bytes
 * (`mov edi, 0x530` before operator new in its creator FUN_004714c0),
 * derived from Object016b2930 (its destructor ends `jmp 0xa8c1d0`), with no
 * field of its own. Its constructor FUN_00471620 is not written. */
class Object016a9ba8 : public Object016b2930 /* derived name */
{
  public:
    Object016a9ba8(const Name &name); /* FUN_00471620 */
    virtual ~Object016a9ba8();
    /* slots 5 to 9 are inherited: Object01343880's (0x58a0, 0x1343880)
     * and Object016b2930's (0xa8d620, 0xa8d6f0, 0xa8d960) */
    virtual void slot10(); /* derived name; not traced */
    /* slot 11, FUN_00471a40: the controller started or stopped, then the
     * base class's slot 11 */
    virtual void slot11(); /* derived name */
    virtual void slot12(); /* derived name; not traced */
    /* slot 13, FUN_00471ae0: slot 29, then the script function
     * "Ai2.CallPhysicsBgTick" with the pointer at +0x28, the object and the
     * step */
    virtual void callPhysicsBgTick(float step); /* derived name */
    virtual void slot14();                      /* derived name; not traced */
    virtual void slot15();                      /* derived name; not traced */
    virtual void slot16();                      /* derived name; not traced */
    virtual void slot17();                      /* derived name; not traced */
    virtual void slot18();                      /* derived name; not traced */
    /* slot 19, FUN_00a8e010: the script function "Ai2.BeforeInterestTick"
     * with the object's name, unless the int at +0x90 is 1 */
    virtual void beforeInterestTick(); /* derived name */
    virtual void slot20(float step);   /* derived name; not traced */
    virtual void slot21(float step);   /* derived name; not traced */
    virtual void slot22();             /* derived name; not traced */
    virtual void slot23();             /* derived name; not traced */
    /* slot 24, FUN_00a8fd10: the flags at +0x1b0 to +0x1b8 from the
     * argument's holder, then slot 28 */
    virtual void slot24(const Source00a8fd10 *source); /* derived name */
    virtual void slot25();                             /* derived name; not traced */
    virtual void slot26();                             /* derived name; not traced */
    virtual void slot27();                             /* derived name; not traced */
    virtual void slot28();                             /* derived name; not traced */
    /* slot 29, FUN_00471b70: slot 21 between two calls on the record the
     * owner at +0x28 gives */
    virtual void slot29(float step); /* derived name */
};

#endif
