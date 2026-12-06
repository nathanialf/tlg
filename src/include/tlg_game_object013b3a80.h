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

class Object00c324b0 /* derived name */
{
  public:
    explicit Object00c324b0(int mode); /* 0xc32190; derived name */
    virtual ~Object00c324b0();

    unsigned char head08[0x214 - 0x8]; /* +0x8, filled by the constructor */
    int value214;                      /* +0x214, derived name */
    unsigned char rest218[0xf90 - 0x218];
};

class Object013b3a80 : public Object00c324b0 /* derived name */
{
  public:
    Object013b3a80();
    virtual ~Object013b3a80();

    unsigned char blockf90[0x844]; /* +0xf90, derived name */
    void *pointers17d8[4];         /* +0x17d8, derived name */
    unsigned char
        tail17f8[8]; /* +0x17f8, not set by the constructor (main's frame holds 0x1800 bytes) */
};

/* the game object, set by its constructor (0x5938c40) */
extern Object013b3a80 *D_5938c40;

inline Object013b3a80::Object013b3a80() : Object00c324b0(0)
{
    value214 = 0;
    memset(pointers17d8, 0, sizeof(pointers17d8));
    memset(blockf90, 0, sizeof(blockf90));
    D_5938c40 = this;
}

#endif
