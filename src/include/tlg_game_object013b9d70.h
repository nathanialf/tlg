/* src/include/tlg_game_object013b9d70.h: the class whose destructor is
 * 0x13b9d70 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT013B9D70_H
#define TLG_GAME_OBJECT013B9D70_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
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

/* derived names: one of the four lists from +0x18, 0x38 bytes apart: three
 * pointers, the last (+0x10) the first entry of the one at +0x88, a locked
 * array of pointers to entries (8 bytes each, 0xd61819), and a word with a
 * lock of its own (0xd5feb8, 0xd60397). Built empty (0xd5f811 to 0xd5f94f). */
template <class T> struct SoundList013b9d70 { /* derived name */

    SoundList013b9d70() : unknown0(0), unknown8(0), entries(0), unknown30(0) {}

    void *unknown0;              /* +0x0 */
    void *unknown8;              /* +0x8 */
    T *entries;                  /* +0x10 */
    Array01343a80<T *> values18; /* +0x18 */
    int unknown30;               /* +0x30 */
    Lock059458a4 lock34;         /* +0x34 */
};

static_assert(sizeof(SoundList013b9d70<void>) == 0x38, "SoundList013b9d70");

class Object016ba8e0 /* derived name */
{
  public:
    /* 0xd5f7d0 (leaf_013b9d60.cpp): the members in their order, then the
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
    virtual float FUN_0007fac0(u32 category);                    /* derived name; slot 8 */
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
    Mutex00bed400 mutex8;           /* +0x8 */
    SoundList013b9d70<void> list18; /* +0x18: its entries not traced */
    SoundList013b9d70<void> list50; /* +0x50: its entries not traced */

  protected:
    /* +0x88: its first entry, at +0x98, starts the sounds Object00eb3c90's
     * slot 24 walks, linked through +0x28 */
    SoundList013b9d70<Entry013b9d70> list88;

  private:
    SoundList013b9d70<void> listc0;       /* +0xc0: its entries not traced */
    Array01343a80<Named013b9d70> namedF8; /* +0xf8 */
    Array01343a80<Name> names110;         /* +0x110 */
    int unknown128;                       /* +0x128 */
    float unknown12c;                     /* +0x12c: 1 from the constructor */
    bool unknown130;                      /* +0x130 */
    bool unknown131;                      /* +0x131 */
    int unknown134;                       /* +0x134 */
    bool unknown138;                      /* +0x138 */
    int unknown13c;                       /* +0x13c: slots 11 and 12 */
    int unknown140;                       /* +0x140: slot 20 */
    float unknown144;                     /* +0x144: slots 20 and 21; the constructor leaves it */
    float unknown148;                     /* +0x148: slots 22 and 23; the constructor leaves it */
    int unknown14c;                       /* +0x14c: slots 13 and 14 */
    int unknown150;                       /* +0x150: slots 13 and 15 */
    int unknown154;                       /* +0x154: slots 13 and 16 */
    int unknown158;                       /* +0x158: slots 17 and 18 */
    void *unknown160;                     /* +0x160 */

  protected:
    /* +0x168: a counted reference to a heap of the table, another thread
     * may replace it; released by the destructor 0x13b9d70 (`mov r14,
     * [r12+0x168]; mov qword [r12+0x168], 0`), set to a new heap by
     * Object00eb3c90's constructor (0xeb3ee6: `lock cmpxchg qword [r14],
     * r15`) and emptied first by its destructor */
    AtomicRef0045c470<Owner05943280> reference168;

  private:
    Mutex013847e0 mutex170; /* +0x170 */
    int unknown188;         /* +0x188: cleared once the mutex is made (0xd5faa8) */
    u8 unknown18c[0x10c];
};

#endif
