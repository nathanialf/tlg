/* src/include/tlg_game_object013b9d70.h: the class whose destructor is
 * 0x13b9d70 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT013B9D70_H
#define TLG_GAME_OBJECT013B9D70_H

#include "tlg_types.h"
#include "tlg_game_node.h"

/* derived names: the class whose destructor is the one at 0x13b9d70 (its
 * row named for it, D15); its constructor FUN_00d5f7d0 stores the vtable at
 * 0x16ba8e0. Slots 2 and 3 are FUN_00d5fad0 and FUN_00d5fb70, the virtuals
 * named by their first implementation; the classes derived from it override
 * them. 0x298 bytes (Object00eb3c90's own fields start there). Its fields are
 * traced only where a derived class's destructor reaches them. */
/* derived names: an entry of the list at +0x98: the next at +0x28, its sound
 * at +0x50 (null for none), whose runtime handle is at +0xc (FUN_00ebe2a0) */
struct Sound013b9d70 { /* derived name */
    u8 unknown0[0xc];
    int handle; /* +0xc */
};

struct Entry013b9d70 { /* derived name */
    u8 unknown0[0x28];
    Entry013b9d70 *next; /* +0x28 */
    u8 unknown30[0x20];
    Sound013b9d70 *sound; /* +0x50 */
};

class Object013b9d70 /* derived name */
{
  public:
    virtual ~Object013b9d70();
    virtual void FUN_00d5fad0(); /* derived name; slot 2, not traced */
    virtual void FUN_00d5fb70(); /* derived name; slot 3, not traced */
    /* slots 4 to 24 (vtable 0x16ba8e0), named by their implementation in this
     * vtable; the six that hold the shared empty function FUN_001af750 (6, 7,
     * 9, 10, 19, 24) by Object00eb3c90's (vtable 0x16be9a8). Signatures from
     * the bodies written; void and no parameters where none is traced */
    virtual void FUN_00d61250();                                 /* derived name; slot 4 */
    virtual void FUN_00d62ae0();                                 /* derived name; slot 5 */
    virtual void FUN_00eb52c0();                                 /* derived name; slot 6 */
    virtual void FUN_00ebdeb0(u32 category, float volume);       /* derived name; slot 7 */
    virtual float FUN_0007fac0();                                /* derived name; slot 8 */
    virtual void FUN_00ebe080(bool value);                       /* derived name; slot 9 */
    virtual void FUN_00ebe090(bool value);                       /* derived name; slot 10 */
    virtual void FUN_013ba190(int value);                        /* derived name; slot 11 */
    virtual int FUN_013ba1a0() const;                            /* derived name; slot 12 */
    virtual void FUN_013ba1b0(int first, int second, int third); /* derived name; slot 13 */
    virtual int FUN_013ba1d0() const;                            /* derived name; slot 14 */
    virtual int FUN_013ba1e0() const;                            /* derived name; slot 15 */
    virtual int FUN_013ba1f0() const;                            /* derived name; slot 16 */
    virtual void FUN_013ba200(int value);                        /* derived name; slot 17 */
    virtual int FUN_013ba210() const;                            /* derived name; slot 18 */
    virtual void FUN_00eb6220() const;                           /* derived name; slot 19 */
    virtual void FUN_013ba220(unsigned value);                   /* derived name; slot 20 */
    virtual float FUN_013ba230() const;                          /* derived name; slot 21 */
    virtual void FUN_013ba240(float value);                      /* derived name; slot 22 */
    virtual float FUN_013ba250() const;                          /* derived name; slot 23 */
    virtual void FUN_00ebe2a0(const char *name, float value);    /* derived name; slot 24 */

  private:
    u8 unknown8[0x90];

  protected:
    /* +0x98: the sounds Object00eb3c90's slot 24 walks, linked through +0x28 */
    Entry013b9d70 *entries98;

  private:
    u8 unknowna0[0xc8];

  protected:
    /* +0x168: a counted reference another thread may replace; released by
     * the destructor 0x13b9d70 (`mov r14, [r12+0x168]; mov qword
     * [r12+0x168], 0`), emptied first by Object00eb3c90's */
    AtomicRef0045c470<Object016b9108> reference168;

  private:
    u8 unknown170[0x128];
};

#endif
