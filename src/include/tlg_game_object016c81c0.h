/* src/include/tlg_game_object016c81c0.h: the class whose vtable is at 0x16c81c0
 * (game region; docs/TARGETS.md) and the classes its creators build on it.
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C81C0_H
#define TLG_GAME_OBJECT016C81C0_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_array01343a80.h"

/* The render library's utilities as the props units include them (0x15b8147,
 * 0x15b8188: the destructor's reports), unless the including unit gives its
 * own path first. */
#ifndef RENDER_UTIL_DIR
#define RENDER_UTIL_DIR /* derived name */                                                         \
    "D:\\trico\\engine\\anzu\\engine_src\\props\\..\\render/ps4/util/"
#endif

#include "tlg_game_object013bb3f0.h"

class Object016c81c0;
extern __thread Object016c81c0 *D_16dc0b8; /* derived name: the calling thread's current one */

/* derived names: the class whose vtable is at 0x16c81c0, registered as
 * "Task" (0x98 bytes, FUN_00e10cd0 at 0xe16335)
 * (config/vtables.derived.base.txt, stored by its constructor 0xd68470 and
 * its destructor 0xd687e0), derived from Object016b9108 (0xd68470 first
 * calls that class's constructor 0xcb6310). 0x98 bytes: each creator below
 * allocates 0x98 (`mov edi, 0x98` before operator new) and its derived
 * class stores only its vptr. The constructor takes, after the name, a
 * colour (ARGB: 0xff87ceeb, 0xff1e90ff), a group (0 to 0x13) and an id
 * (290 up, one per class); it passes the name on to 0xcb6310 and its body
 * does not read the other three. The constructor is leaf_00d687e0.cpp's; the
 * destructor (0xd687e0, leaf_00d687e0.cpp) names the fields from +0x28. */
class Object016c81c0 : public Object016b9108 /* derived name */
{
  public:
    /* 0xd68470, its row named after it (D15) */
    Object016c81c0(const Name &name, u32 colour, int group, int id);
    virtual ~Object016c81c0(); /* 0xd687e0 */
    /* slot 5: empty in 0x16c81c0 (a pure slot), each creator's class has its
     * own (0x1331f60 in 0x16c5de8); called on the thread's current task by
     * FUN_00d6c040 */
    virtual void slot5(); /* derived name; not traced */
    /* slot 6: the task's run, handed the manager's two arguments (0xd6c84f);
     * nonzero when it is done (0x6d00, answering -1, in 0x16c81c0 and
     * 0x16c5de8) */
    virtual int run(int argument, int resume); /* derived name */

    /* 0xd6b600: made the calling thread's current one in mode 3; with flag
     * 2 of +0x84, a spin until one count is left while the mode stays 3,
     * else the wait for the count to reach zero (the destructor's first
     * part) */
    void enter(); /* derived name */

    /* 0xd68b80 (249 calls in FUN_001db8b0): a reference to a task this one
     * is linked to kept once in array28 (the elements compared first, `cmp
     * [rax+rcx*8], r12; je`), bit 0 of the flags at +0x20 set; nothing for
     * a null one */
    void add(Object016b9108 *object); /* derived name */

    /* done: the count at +0x78 down to zero, or to one in mode 3 (the mode
     * read first, 0xd6bdd0) */
    bool finished() const /* derived name */
    {
        return mode == 3 ? waiter.count == 1 : waiter.count == 0;
    }

    /* every task of the array at +0x40 (the ones this one waits for) done,
     * walked from its first to its end (0xd6bd13: `shl rsi, 3`, then `add
     * rcx, 8; add rsi, -8; jne`) */
    bool waitsFinished() const /* derived name */
    {
        for (const Ref00503fb0<Object016b9108> *wait = array40.begin(); wait != array40.end();
             ++wait) {
            if (!static_cast<const Object016c81c0 *>(wait->get())->finished())
                return false;
        }
        return true;
    }

    /* the fields below: the task manager (tlg_game_object016c8208.h)
     * orders the tasks by them, runs them and links them through `next` */
    /* +0x24: cleared before a run, set from the answer of slot 6 (0xd6c85d) */
    int done; /* derived name */
    /* +0x28, +0x40: arrays of counted references with their locks (the
     * constructor makes each lock free at +0x14, 0xd684d3 and 0xd6850a;
     * the destructor releases each with 0x134f620) */
    Array01343a80<Ref00503fb0<Object016b9108>> array28;
    Array01343a80<Ref00503fb0<Object016b9108>> array40;
    Object013bb3f0 waiter; /* +0x58: a count waited on under a mutex */
    /* +0x80: at 3 the destructor spins until one count is left; volatile:
     * read while other threads run on the object (the base loads it before
     * the compare, `mov eax, [rbx+0x80]; cmp eax, 3`, where a plain int is
     * compared in memory) */
    volatile int mode;
    /* +0x84 (the registered "taskFlags"): cleared by the constructor; flag 2
     * read by enter(), flags 1, 8 and 0x10 by FUN_00d6c040 */
    u32 flags84;
    /* +0x88: cleared by the constructor; handed on as the word at +0x18 of its
     * job's descriptor (0xd6c48a, tlg_game_job00d680b0.h) */
    int *unknown88;
    /* +0x90: the next task of the manager's list it is on (0xd6c6df) */
    Object016c81c0 *next; /* derived name */

  private:
    void link(const Ref00503fb0<Object016b9108> &held) /* derived name */
    {
        if (!array28.contains(held))
            new (array28.append()) Ref00503fb0<Object016b9108>(held);
    }
};

/* derived names: the classes on Object016c81c0 that its creators build, each
 * named by its vtable (config/vtables.base.txt; Object00534610 by
 * config/vtables.derived.base.txt). None has members of its own: the
 * creator stores only the class's vptr after the base's constructor. The
 * three constants each passes are the creator's (`mov edx`, `mov ecx`,
 * `mov r8d` before the call to 0xd68470). */

class Object016c5de8 : public Object016c81c0 /* derived name */
{
  public:
    Object016c5de8(const Name &name) : Object016c81c0(name, 0xffff0000, 8, 290) {}

    virtual ~Object016c5de8();
};

class Object016c5e30 : public Object016c81c0 /* derived name */
{
  public:
    Object016c5e30(const Name &name) : Object016c81c0(name, 0xffffb010, 8, 291) {}

    virtual ~Object016c5e30();
};

class Object016c5e78 : public Object016c81c0 /* derived name */
{
  public:
    Object016c5e78(const Name &name) : Object016c81c0(name, 0xffffb010, 8, 292) {}

    virtual ~Object016c5e78();
};

class Object016c5ec0 : public Object016c81c0 /* derived name */
{
  public:
    Object016c5ec0(const Name &name) : Object016c81c0(name, 0xffffb010, 8, 293) {}

    virtual ~Object016c5ec0();
};

class Object016c5f08 : public Object016c81c0 /* derived name */
{
  public:
    Object016c5f08(const Name &name) : Object016c81c0(name, 0xffffb010, 8, 294) {}

    virtual ~Object016c5f08();
};

class Object016c5f50 : public Object016c81c0 /* derived name */
{
  public:
    Object016c5f50(const Name &name) : Object016c81c0(name, 0xffffb010, 8, 295) {}

    virtual ~Object016c5f50();
};

class Object016c5f98 : public Object016c81c0 /* derived name */
{
  public:
    Object016c5f98(const Name &name) : Object016c81c0(name, 0xff808000, 13, 296) {}

    virtual ~Object016c5f98();
};

class Object016c5fe0 : public Object016c81c0 /* derived name */
{
  public:
    Object016c5fe0(const Name &name) : Object016c81c0(name, 0xff808000, 13, 297) {}

    virtual ~Object016c5fe0();
};

class Object016c6028 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6028(const Name &name) : Object016c81c0(name, 0xff808000, 13, 298) {}

    virtual ~Object016c6028();
};

class Object016c6070 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6070(const Name &name) : Object016c81c0(name, 0xff808000, 13, 299) {}

    virtual ~Object016c6070();
};

class Object016c60b8 : public Object016c81c0 /* derived name */
{
  public:
    Object016c60b8(const Name &name) : Object016c81c0(name, 0xff808000, 13, 300) {}

    virtual ~Object016c60b8();
};

class Object016c6100 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6100(const Name &name) : Object016c81c0(name, 0xff808000, 13, 301) {}

    virtual ~Object016c6100();
};

class Object016c6148 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6148(const Name &name) : Object016c81c0(name, 0xffd2691e, 13, 302) {}

    virtual ~Object016c6148();
    /* slot 5 (FUN_01332270, leaf_01332270.cpp) */
    void slot5();
};

class Object016c6190 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6190(const Name &name) : Object016c81c0(name, 0xffd2691e, 13, 303) {}

    virtual ~Object016c6190();
};

class Object016c61d8 : public Object016c81c0 /* derived name */
{
  public:
    Object016c61d8(const Name &name) : Object016c81c0(name, 0xffc0c0c0, 0, 304) {}

    virtual ~Object016c61d8();
};

class Object016c6220 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6220(const Name &name) : Object016c81c0(name, 0xff87cefa, 0, 305) {}

    virtual ~Object016c6220();
};

class Object016c6268 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6268(const Name &name) : Object016c81c0(name, 0xff00ff00, 16, 306) {}

    virtual ~Object016c6268();
};

class Object016c62b0 : public Object016c81c0 /* derived name */
{
  public:
    Object016c62b0(const Name &name) : Object016c81c0(name, 0xff00ff00, 16, 307) {}

    virtual ~Object016c62b0();
};

class Object016c62f8 : public Object016c81c0 /* derived name */
{
  public:
    Object016c62f8(const Name &name) : Object016c81c0(name, 0xff00ff00, 16, 308) {}

    virtual ~Object016c62f8();
};

class Object016c6340 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6340(const Name &name) : Object016c81c0(name, 0xff00ff00, 16, 309) {}

    virtual ~Object016c6340();
};

class Object016c6388 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6388(const Name &name) : Object016c81c0(name, 0xff00ff00, 16, 310) {}

    virtual ~Object016c6388();
};

class Object016c63d0 : public Object016c81c0 /* derived name */
{
  public:
    Object016c63d0(const Name &name) : Object016c81c0(name, 0xff00ff00, 16, 311) {}

    virtual ~Object016c63d0();
};

class Object016c6418 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6418(const Name &name) : Object016c81c0(name, 0xff774444, 0, 312) {}

    virtual ~Object016c6418();
};

class Object016c6460 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6460(const Name &name) : Object016c81c0(name, 0xff774477, 0, 313) {}

    virtual ~Object016c6460();
};

class Object016c64a8 : public Object016c81c0 /* derived name */
{
  public:
    Object016c64a8(const Name &name) : Object016c81c0(name, 0xff774477, 0, 314) {}

    virtual ~Object016c64a8();
};

class Object016c64f0 : public Object016c81c0 /* derived name */
{
  public:
    Object016c64f0(const Name &name) : Object016c81c0(name, 0xff774477, 0, 315) {}

    virtual ~Object016c64f0();
};

class Object016c6538 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6538(const Name &name) : Object016c81c0(name, 0xff774477, 0, 316) {}

    virtual ~Object016c6538();
};

class Object016c6580 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6580(const Name &name) : Object016c81c0(name, 0xff774477, 17, 317) {}

    virtual ~Object016c6580();
    /* slot 5 (FUN_01338b20, leaf_013396e0.cpp) */
    void slot5();
};

class Object016c65c8 : public Object016c81c0 /* derived name */
{
  public:
    Object016c65c8(const Name &name) : Object016c81c0(name, 0xff77aa77, 17, 318) {}

    virtual ~Object016c65c8();
};

class Object016c6610 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6610(const Name &name) : Object016c81c0(name, 0xff774477, 17, 319) {}

    virtual ~Object016c6610();
    /* slot 5, FUN_01339350 (leaf_01339350.cpp); the type is registered as
     * "DelayProxyPostPhysicsTickTask" (record 0x57c9270, 0x98 bytes,
     * parent "Task"; FUN_001db8b0 at 0x1ede7d) */
    void slot5();
};

class Object016c6658 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6658(const Name &name) : Object016c81c0(name, 0xff774477, 17, 320) {}

    virtual ~Object016c6658();
    /* slot 5 (FUN_01339550, leaf_013396e0.cpp) */
    void slot5();
};

class Object016c66a0 : public Object016c81c0 /* derived name */
{
  public:
    Object016c66a0(const Name &name) : Object016c81c0(name, 0xff774477, 17, 321) {}

    virtual ~Object016c66a0();
    /* slot 5 (FUN_013396e0, leaf_013396e0.cpp) */
    void slot5();
};

class Object016c66e8 : public Object016c81c0 /* derived name */
{
  public:
    Object016c66e8(const Name &name) : Object016c81c0(name, 0xff774422, 0, 326) {}

    virtual ~Object016c66e8();
};

class Object016c6730 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6730(const Name &name) : Object016c81c0(name, 0xff774422, 0, 327) {}

    virtual ~Object016c6730();
};

class Object016c6778 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6778(const Name &name) : Object016c81c0(name, 0xff774422, 0, 328) {}

    virtual ~Object016c6778();
};

class Object016c67c0 : public Object016c81c0 /* derived name */
{
  public:
    Object016c67c0(const Name &name) : Object016c81c0(name, 0xfff433ff, 12, 329) {}

    virtual ~Object016c67c0();
};

class Object016c6808 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6808(const Name &name) : Object016c81c0(name, 0xfff433ff, 12, 330) {}

    virtual ~Object016c6808();
};

class Object016c6850 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6850(const Name &name) : Object016c81c0(name, 0xffffff00, 0, 331) {}

    virtual ~Object016c6850();
};

class Object016c6898 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6898(const Name &name) : Object016c81c0(name, 0xffff4500, 0, 332) {}

    virtual ~Object016c6898();
};

class Object016c68e0 : public Object016c81c0 /* derived name */
{
  public:
    Object016c68e0(const Name &name) : Object016c81c0(name, 0xffadd8e6, 0, 333) {}

    virtual ~Object016c68e0();
};

class Object016c6928 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6928(const Name &name) : Object016c81c0(name, 0xff87ceeb, 0, 334) {}

    virtual ~Object016c6928();
};

class Object016c6970 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6970(const Name &name) : Object016c81c0(name, 0xff1e90ff, 0, 335) {}

    virtual ~Object016c6970();
};

class Object016c69b8 : public Object016c81c0 /* derived name */
{
  public:
    Object016c69b8(const Name &name) : Object016c81c0(name, 0xffffff00, 0, 336) {}

    virtual ~Object016c69b8();
};

class Object016c6a00 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6a00(const Name &name) : Object016c81c0(name, 0xff902020, 0, 340) {}

    virtual ~Object016c6a00();
};

class Object016c6a48 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6a48(const Name &name) : Object016c81c0(name, 0xff902020, 0, 342) {}

    virtual ~Object016c6a48();
    /* slot 5 (FUN_0133fcb0, leaf_0133fcb0.cpp) */
    void slot5();
};

class Object016c6a90 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6a90(const Name &name) : Object016c81c0(name, 0xff902020, 0, 343) {}

    virtual ~Object016c6a90();
};

class Object016c6ad8 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6ad8(const Name &name) : Object016c81c0(name, 0xff404040, 0, 345) {}

    virtual ~Object016c6ad8();
};

class Object016c6b20 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6b20(const Name &name) : Object016c81c0(name, 0xff404040, 0, 346) {}

    virtual ~Object016c6b20();
};

class Object016c6b68 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6b68(const Name &name) : Object016c81c0(name, 0xff774444, 0, 349) {}

    virtual ~Object016c6b68();
};

class Object016c6bb0 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6bb0(const Name &name) : Object016c81c0(name, 0xff774444, 0, 350) {}

    virtual ~Object016c6bb0();
};

class Object016c6bf8 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6bf8(const Name &name) : Object016c81c0(name, 0xff0000ff, 10, 352) {}

    virtual ~Object016c6bf8();
};

class Object016c6c40 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6c40(const Name &name) : Object016c81c0(name, 0xff0000ff, 10, 353) {}

    virtual ~Object016c6c40();
};

class Object016c6c88 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6c88(const Name &name) : Object016c81c0(name, 0xff00ffff, 0, 355) {}

    virtual ~Object016c6c88();
};

class Object016c6cd0 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6cd0(const Name &name) : Object016c81c0(name, 0xffffb010, 1, 357) {}

    virtual ~Object016c6cd0();
};

class Object016c6d18 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6d18(const Name &name) : Object016c81c0(name, 0xffffb010, 1, 359) {}

    virtual ~Object016c6d18();
};

class Object016c6d60 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6d60(const Name &name) : Object016c81c0(name, 0xffffb010, 1, 361) {}

    virtual ~Object016c6d60();
};

class Object016c6da8 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6da8(const Name &name) : Object016c81c0(name, 0xfff0e68c, 1, 362) {}

    virtual ~Object016c6da8();
};

class Object016c6df0 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6df0(const Name &name) : Object016c81c0(name, 0xfff0e68c, 1, 363) {}

    virtual ~Object016c6df0();
};

class Object016c6e38 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6e38(const Name &name) : Object016c81c0(name, 0xff00ff00, 0, 364) {}

    virtual ~Object016c6e38();
};

class Object016c6e80 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6e80(const Name &name) : Object016c81c0(name, 0xffffffff, 12, 366) {}

    virtual ~Object016c6e80();
};

class Object016c6ec8 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6ec8(const Name &name) : Object016c81c0(name, 0xff808000, 13, 368) {}

    virtual ~Object016c6ec8();
};

class Object016c6f10 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6f10(const Name &name) : Object016c81c0(name, 0xff808000, 13, 369) {}

    virtual ~Object016c6f10();
};

class Object016c6f58 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6f58(const Name &name) : Object016c81c0(name, 0xff808080, 19, 371) {}

    virtual ~Object016c6f58();
};

class Object016c6fa0 : public Object016c81c0 /* derived name */
{
  public:
    Object016c6fa0(const Name &name) : Object016c81c0(name, 0xff000000, 0, 373) {}

    virtual ~Object016c6fa0();
};

class Object00534610 : public Object016c81c0 /* derived name */
{
  public:
    Object00534610(const Name &name) : Object016c81c0(name, 0xffffffff, 0, 0) {}

    virtual ~Object00534610();
};

#endif
