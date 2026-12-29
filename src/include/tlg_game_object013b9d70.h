/* src/include/tlg_game_object013b9d70.h: the class whose destructor is
 * 0x13b9d70 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT013B9D70_H
#define TLG_GAME_OBJECT013B9D70_H

#include "tlg_game_object016b9108.h"

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_mutex.h"
#include "tlg_game_mutex00bed400.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016be370.h"
#include "tlg_game_objectlist.h"
#include "tlg_game_soundlistenerext.h"

class Object016ba7c0; /* tlg_game_object016ba7c0.h */
class Object016ba7f8; /* tlg_game_object016ba7f8.h */
class Object016ba888; /* tlg_game_object016ba888.h */

/* derived names: the class whose destructor is the one at 0x13b9d70 (its
 * row named for it, D15); its constructor FUN_00d5f7d0 stores the vtable at
 * 0x16ba8e0. Slots 2 and 3 are FUN_00d5fad0 and FUN_00d5fb70, the virtuals
 * named by their first implementation; the classes derived from it override
 * them. 0x190 bytes (operator new at 0xcff5b2 and 0xc35d60). Its fields are
 * traced only where a derived class's destructor reaches them. */
/* derived names: an element of the array at +0xf8, 32 bytes: a counted
 * reference and a name, destroyed name first (0x13b9f12 to 0x13b9fbd) */
struct Named013b9d70 {                        /* derived name */
    AtomicRef0045c470<Object016b9108> object; /* +0x0 */
    Name name;                                /* +0x8 */
    u8 unknownc[0x14];
};

/* derived names: the sound manager, what the module "sndx"'s
 * "CreateSoundManager" returns (FUN_00cff180), one of this class itself where
 * the module makes none; the game holds it at +0x100. The objects of four
 * classes add themselves to its lists from their constructors, each under
 * the mutex at +0x8. */
class Object016ba8e0 /* derived name */
{
  public:
    /* 0xd5f7d0 (leaf_013b9d60.cpp): the members in their order, then the
     * mutex at +0x170 made under the name "mutex"; the derived classes'
     * constructors call it (0xeb3ca1) */
    Object016ba8e0();
    virtual ~Object016ba8e0();
    /* derived name; slot 2: the mutex "_sound" made (leaf_00d5fad0.cpp); 0
     * when it fails (0xc35d49) */
    virtual int FUN_00d5fad0();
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

    /* an object put in its class's list under the mutex, which takes a
     * reference of its own (raised with no null test); 1 (leaf_00d62af0.cpp,
     * leaf_00d62c90.cpp, leaf_00d62e30.cpp) */
    int FUN_00d62af0(AtomicRef0045c470<Object016b9108> object); /* derived name */
    int FUN_00d62c90(AtomicRef0045c470<Object016b9108> object); /* derived name */
    int FUN_00d62e30(AtomicRef0045c470<Object016b9108> object); /* derived name */

    /* the same for an Object016be370 (its constructor FUN_00e97960 has it in
     * line: the mutex at 0xe979e0, the list's raise at 0xe979f0, its lock at
     * 0xe97a1a, the unlock at 0xe97b30) */
    void add(const AtomicRef0045c470<Object016be370> &object) /* derived name */
    {
        mutex8.lock();
        list88.add(object);
        mutex8.unlock();
    }

  private:
    Mutex00bed400 mutex8;                      /* +0x8 */
    ObjectList00ce2900<Object016ba888> list18; /* +0x18 */
    ObjectList00ce2900<Object016ba7f8> list50; /* +0x50 */

  protected:
    /* +0x88: Object00eb3c90's slot 24 walks those held elsewhere, from +0x98 */
    ObjectList00ce2900<Object016be370> list88;

  private:
    ObjectList00ce2900<Object016ba7c0> listc0; /* +0xc0 */
    Array01343a80<Named013b9d70> namedF8;      /* +0xf8 */

  protected:
    /* +0x110: the ended emitters, each a pair of names, the emitter's and its
     * parent's: Object00eb3c90's FUN_00eb6660 adds them, FUN_00a45680 hands
     * them to the scripts */
    Array01343a80<Name> names110;

  private:
    int unknown128;   /* +0x128 */
    float unknown12c; /* +0x12c: 1 from the constructor */

  protected:
    /* +0x130 and +0x131: Object00eb3c90's FUN_00eb6be0, a member of the
     * derived class, tests both in line (`cmp byte [r15+0x131], 0` at
     * 0xeb8a63, `cmp byte [r15+0x130], 0` at 0xeb8a6d) */
    bool unknown130;
    bool unknown131;

    /* +0x134: a float at every user read: the constructor's `mov dword
     * [rbx+0x134], 0` (0xd5f9f7), FUN_00eb6be0's `vmovss xmm0, [r15+0x134]`
     * (0xeb8aab, 0xebbadc) and FUN_00ebbba0's `vaddss xmm0, xmm2,
     * [r12+0x134]` and `vmovss [r12+0x134], xmm0` (0xebd2cb, 0xebd2f9). No
     * instruction of the 114 rowed functions whose units read this header
     * (78 units of the round's mini) names it as an integer (round 2544E).
     * Protected: Object00eb3c90's FUN_00eb6be0 reads it in line (0xeb8aab). */
    float unknown134;

    /* +0x138: Object00eb3c90's FUN_00eb6be0 compares it in line with
     * whether +0x131 or +0x130 is set (`movzx ecx, byte [r15+0x138]` at
     * 0xebb5ce, `cmp ecx, edx` at 0xebb5ea): protected for that site */
    bool unknown138;

    /* +0x13c: slots 11 and 12; Object00eb3c90's FUN_00eb6be0 compares it
     * with 0 in line (`cmp dword [r15+0x13c], 0` at 0xebae6d) */
    int unknown13c;

    /* +0x140: slot 20; FUN_00eb6be0 compares it with 0 in line (`cmp dword
     * [r15+0x140], 0` at 0xeb84d6; `mov eax, [r15+0x140]` at 0xeb99a8) */
    int unknown140;

  private:
    float unknown144; /* +0x144: slots 20 and 21; the constructor leaves it */
    float unknown148; /* +0x148: slots 22 and 23; the constructor leaves it */
    int unknown14c;   /* +0x14c: slots 13 and 14 */
    int unknown150;   /* +0x150: slots 13 and 15 */
    int unknown154;   /* +0x154: slots 13 and 16 */
    int unknown158;   /* +0x158: slots 17 and 18 */

  protected:
    /* +0x160: the listener Object00eb3c90's FUN_00eb6be0 takes when the
     * emitter names none (0xeb6db1); the word at the listener's +0x48 is
     * read through it with no adjustment (0xeb6ddb), so it is a
     * SoundListenerExt at its declaration (round 2536E). Reached by that one
     * function, a member of the derived class */
    SoundListenerExt *unknown160;
    /* +0x168: a counted reference to a heap of the table, another thread
     * may replace it; released by the destructor 0x13b9d70 (`mov r14,
     * [r12+0x168]; mov qword [r12+0x168], 0`), set to a new heap by
     * Object00eb3c90's constructor (0xeb3ee6: `lock cmpxchg qword [r14],
     * r15`) and emptied first by its destructor */
    AtomicRef0045c470<Owner05943280> reference168;

  private:
    Mutex013847e0 mutex170; /* +0x170 */

  public:
    /* +0x188: cleared once the mutex is made (0xd5faa8); its address is given
     * to the task "Task:SoundMgr" (0xc4c536) */
    int unknown188;
};

static_assert(sizeof(Object016ba8e0) == 0x190, "Object016ba8e0");

#endif
