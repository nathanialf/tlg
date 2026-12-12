/* The game object main() builds on its stack (game region; derived names).
 * Object00c324b0 is the base: its constructor 0xc32190 (vtable 0x16c80a0)
 * fills members up to the int at +0xf88, so it is 0xf90 bytes; its
 * destructor is 0xc324b0. Object013b3a80 derives from it (vtable 0x16b9cb0,
 * config/vtables.derived.base.txt): a 0x844-byte block at +0xf90 and four
 * pointers at +0x17d8, all cleared by its constructor, which also clears
 * the base's int at +0x214 and leaves itself in the global at 0x5938c40. */
#ifndef TLG_GAME_OBJECT013B3A80_H
#define TLG_GAME_OBJECT013B3A80_H

#include "tlg_libc.h"
#include "tlg_types.h"

class Dispatcher00c644d0; /* tlg_game_dispatcher00c644d0.h */

class Object00c324b0 /* derived name */
{
  public:
    explicit Object00c324b0(int mode); /* 0xc32190; derived name */
    virtual ~Object00c324b0();
    /* slot 25 of 0x16c80a0 (0x16c8168; slot 24 is the pure-virtual import),
     * FUN_00c51940: handed the time now and the time since the last frame,
     * each scaled by a rate (0xcfeea5, Object013b3a80's slot 24) */
    virtual void slot25(float now, float elapsed); /* derived name */

    unsigned char head08[0xd0 - 0x8]; /* +0x8, filled by the constructor */
    /* +0xd0: the messages' dispatcher (FUN_00c644d0's first argument at
     * 0xcfedb7) */
    Dispatcher00c644d0 *dispatcher;     /* derived name */
    unsigned char headd8[0x214 - 0xd8]; /* +0xd8, filled by the constructor */
    int value214;                       /* +0x214, derived name */
    unsigned char rest218[0xf90 - 0x218];
};

class Object013b3a80 : public Object00c324b0 /* derived name */
{
  public:
    Object013b3a80();
    virtual ~Object013b3a80();
    /* slot 24 (0x16b9d80), FUN_00cfebd0 (leaf_00cfebd0.cpp): a frame's
     * clock and the system screen's messages */
    virtual void slot24(); /* derived name */

    unsigned char blockf90[0x840]; /* +0xf90, derived name */
    /* +0x17d0: whether the system's screen was over the game or the game
     * in the background at the last frame (FUN_00cfebd0) */
    int systemScreen; /* derived name */

    /* derived names: the clock FUN_00cfebd0 keeps: the time stamp counter
     * now and at the last frame, the difference, and a rate the two are
     * scaled by */
    struct Clock013b3a80 {
        u64 now;     /* +0x0 */
        u64 last;    /* +0x8 */
        u64 elapsed; /* +0x10 */
        float rate;  /* +0x18 */
    };

    Clock013b3a80 clock; /* +0x17d8, derived name */
    unsigned char
        tail17f8[8]; /* +0x17f8, not set by the constructor (main's frame holds 0x1800 bytes) */
};

/* the game object, set by its constructor (0x5938c40) */
extern Object013b3a80 *D_5938c40;

inline Object013b3a80::Object013b3a80() : Object00c324b0(0)
{
    value214 = 0;
    memset(&clock, 0, sizeof(clock));
    memset(blockf90, 0, sizeof(blockf90));
    systemScreen = 0;
    D_5938c40 = this;
}

#endif
