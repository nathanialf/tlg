/* src/include/tlg_game_object016b1208.h: the class whose vtable is at 0x16b1208 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B1208_H
#define TLG_GAME_OBJECT016B1208_H

#include "tlg_game_creation.h"
#include "tlg_game_object016ccdf0.h"

/* derived names: an object an entry below points to at +0x40, a component
 * (Object01343880: slot 24 of the class below hands it to FUN_00c5a160,
 * 0x968a1e): slot 13 of its vtable answers an int that slot 23 of the
 * class below tests; bit 0 of the word at +0x38 is set by slot 24 (`or
 * dword [rsi+0x38], 1` at 0x9689fc) */
class Target016b1208 : public Object01343880 /* derived name */
{
  public:
    virtual void slot9();  /* derived name; not traced */
    virtual void slot10(); /* derived name; not traced */
    virtual void slot11(); /* derived name; not traced */
    virtual void slot12(); /* derived name; not traced */
    virtual int slot13();  /* derived name */

    int unknown34; /* +0x34: not traced */
    int flags38;   /* +0x38: derived name */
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
    u8 unknown48[0x98];
    int unknowne0; /* +0xe0: set to 1 by slot 24 of the class below */
    /* +0xe4: flags, a word of bits: slot 24 tests bit 0 and clears bits 0
     * and 1 in one store, then bits 2 and 3 after the target's bit is set
     * (0x9689e4 to 0x968a00) */
    u32 flagse4; /* derived name */
    u8 unknowne8[0x8];
    int unknownf0; /* +0xf0: cleared by slot 24 of the class below */
    u8 unknownf4[0xc];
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
     * count cleared, +0x5c one, the lock made free (0x961d36 to 0x961d51:
     * three dword stores, the lock's volatile store ending the run) */
    Object016b1208(const Name &name) : Object016ccdf0(name), entries50(0), count58(0), unknown5c(1)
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
    void FUN_009688d0();        /* derived name: slot 24 */

  private:
    Entry016b1208 *entries50; /* +0x50: destroyed one by one, then cleared */
    u32 count58;              /* +0x58: the number of entries */
    /* +0x5c: one from the constructor; slot 24 does its work only while it
     * is zero and sets it */
    int unknown5c;
    /* +0x60: zero from the constructor; slot 24 takes it as a spin lock
     * (`lock cmpxchg [r14+0x60], r13d` with r13d 1 at 0x9688fa, given back
     * with `mov eax, 1; lock cmpxchg` of 0 at 0x968a34) */
    Lock059458a4 lock60;
};

extern Type00503fb0 *D_58218b8;

#endif
