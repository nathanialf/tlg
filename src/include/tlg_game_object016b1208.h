/* src/include/tlg_game_object016b1208.h: the class whose vtable is at 0x16b1208 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B1208_H
#define TLG_GAME_OBJECT016B1208_H

#include "tlg_game_object016ccdf0.h"

/* derived names: an object an entry below points to at +0x40: slot 13 of
 * its vtable answers an int that slot 23 of the class below tests. */
class Target016b1208 /* derived name */
{
  public:
    virtual void slot0();  /* derived name; not traced */
    virtual void slot1();  /* derived name; not traced */
    virtual void slot2();  /* derived name; not traced */
    virtual void slot3();  /* derived name; not traced */
    virtual void slot4();  /* derived name; not traced */
    virtual void slot5();  /* derived name; not traced */
    virtual void slot6();  /* derived name; not traced */
    virtual void slot7();  /* derived name; not traced */
    virtual void slot8();  /* derived name; not traced */
    virtual void slot9();  /* derived name; not traced */
    virtual void slot10(); /* derived name; not traced */
    virtual void slot11(); /* derived name; not traced */
    virtual void slot12(); /* derived name; not traced */
    virtual int slot13();  /* derived name */
};

/* derived names: an element of the array the class below owns: 0x100 bytes,
 * polymorphic, destroyed in place through slot 0 of its vtable
 * (`mov rax, [rdi]; call [rax]`). Its other members are not traced. */
class Entry016b1208 /* derived name */
{
  public:
    virtual ~Entry016b1208();

    u8 unknown8[0x38];
    Target016b1208 *unknown40; /* +0x40 */
    u8 unknown48[0xb8];
};

/* derived names: the class whose vtable is at 0x16b1208
 * (config/vtables.derived.base.txt), derived from Object016ccdf0: its
 * destructor FUN_00967d40 stores that class's vptr and its member's after
 * its own body. Its own fields from +0x50 are traced only where the
 * destructor reads them. */
class Object016b1208 : public Object016ccdf0 /* derived name */
{
  public:
    /* inlined in the creator FUN_00961bf0 (0x68 bytes, the size registered
     * for AdapterParticleInstanceSet, parent ParticleInstanceSet, at
     * 0x58218b8): after the base's stores, the vptr, the entries and their
     * count cleared, +0x5c one, +0x60 zero (0x961d36 to 0x961d51) */
    Object016b1208(const Name &name)
        : Object016ccdf0(name), entries50(0), count58(0), unknown5c(1), unknown60(0)
    {
    }

    virtual ~Object016b1208();
    void FUN_001af750();        /* derived name: slot 7, 0x968aa0; not traced */
    void slot8();               /* derived name: 0x968d50; not traced */
    virtual void slot9();       /* derived name; not traced */
    virtual void slot10();      /* derived name; not traced */
    virtual void slot11();      /* derived name; not traced */
    virtual void slot12();      /* derived name; not traced */
    virtual void slot13();      /* derived name; not traced */
    virtual void slot14();      /* derived name; not traced */
    virtual void slot15();      /* derived name; not traced */
    virtual void slot16();      /* derived name; not traced */
    virtual void slot17();      /* derived name; not traced */
    virtual void slot18();      /* derived name; not traced */
    virtual void slot19();      /* derived name; not traced */
    virtual void slot20();      /* derived name; not traced */
    virtual void slot21();      /* derived name; not traced */
    virtual void slot22();      /* derived name; not traced */
    virtual int FUN_00968870(); /* derived name: slot 23 */

  private:
    Entry016b1208 *entries50; /* +0x50: destroyed one by one, then cleared */
    u32 count58;              /* +0x58: the number of entries */
    int unknown5c;            /* +0x5c: one from the constructor; not traced */
    int unknown60;            /* +0x60: zero from the constructor; not traced */
};

extern Type00503fb0 *D_58218b8;

#endif
