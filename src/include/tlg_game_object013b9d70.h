/* src/include/tlg_game_object013b9d70.h: the class whose destructor is
 * 0x13b9d70 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT013B9D70_H
#define TLG_GAME_OBJECT013B9D70_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_mutex.h"
#include "tlg_game_mutex00bed400.h"
#include "tlg_game_name.h"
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

/* derived names: an element of the array at +0xf8, 32 bytes: a counted
 * reference and a name, destroyed name first (0x13b9f12 to 0x13b9fbd) */
struct Named013b9d70 {                        /* derived name */
    AtomicRef0045c470<Object016b9108> object; /* +0x0 */
    Name name;                                /* +0x8 */
    u8 unknownc[0x14];
};

class Object016ba8e0 /* derived name */
{
  public:
    /* FUN_00d5f7d0 (not written): the members in their order, then the
     * mutex at +0x170 made under the name "mutex"; the derived classes'
     * constructors call it (0xeb3ca1) */
    Object016ba8e0();
    virtual ~Object016ba8e0();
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
    Mutex00bed400 mutex8; /* +0x8 */
    u8 unknown18[0x18];
    Array05943280<u32> values30; /* +0x30 */
    u8 unknown48[0x20];
    Array05943280<u32> values68; /* +0x68 */
    u8 unknown80[0x18];

  protected:
    /* +0x98: the sounds Object00eb3c90's slot 24 walks, linked through +0x28 */
    Entry013b9d70 *entries98;

  private:
    Array05943280<u32> valuesA0; /* +0xa0 */
    u8 unknownb8[0x20];
    Array05943280<u32> valuesD8; /* +0xd8 */
    u8 unknownf0[0x8];
    Array05943280<Named013b9d70> namedF8; /* +0xf8 */
    Array05943280<Name> names110;         /* +0x110 */
    u8 unknown128[0x40];

  protected:
    /* +0x168: a counted reference to a heap of the table, another thread
     * may replace it; released by the destructor 0x13b9d70 (`mov r14,
     * [r12+0x168]; mov qword [r12+0x168], 0`), set to a new heap by
     * Object00eb3c90's constructor (0xeb3ee6: `lock cmpxchg qword [r14],
     * r15`) and emptied first by its destructor */
    AtomicRef0045c470<Owner05943280> reference168;

  private:
    Mutex013847e0 mutex170; /* +0x170 */
    u8 unknown188[0x110];
};

#endif
