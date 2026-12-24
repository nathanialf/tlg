/* src/include/tlg_game_source00e70120.h: what the resource manager holds at
 * +0xb8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_SOURCE00E70120_H
#define TLG_GAME_SOURCE00E70120_H

#include "tlg_game_array.h"
#include "tlg_types.h"

/* derived names: a kind of file as the source describes it; the int at
 * +0x1c goes into the head of a file of the kind (0xc74889) */
struct FileKind00e70120 { /* derived name */
    u8 unknown0[0x1c];
    int version; /* +0x1c: derived name */
};

/* derived names: one callback of the source, 24 bytes: a kind, a function
 * and a word that is 0 in all eight the start appends (0x1c40bb to 0x1c40c7,
 * 0x1c4177 to 0x1c4183, 0x1d321a to 0x1d35d2). The function's third argument
 * differs with the kind: a string for kind 1 (0x21c600), a record of two
 * pointers for kind 2 (0x21c620), one pointer kept for 3, 5 and 6; one type
 * holds them all, so it is untyped here and each callback reads its own
 * (inferred: no caller was found). That the kind is
 * slot 14's and that the word is an argument of the function is inferred:
 * nothing in the text was found to run them. The constructor is inferred from
 * the two sites: each stores the three members one by one in the slot, the
 * kind first (0x1c40bb, 0x1c40c2, 0x1c40c7; 0x1c4177, 0x1c417e, 0x1c4183),
 * where a record copied from a constant is one 16-byte move */
struct Callback00e70120 { /* derived name */

    Callback00e70120(int kind, void (*function)(void *, void *, void *), void *argument)
        : kind(kind), function(function), argument(argument)
    {
    }

    int kind;                                      /* +0x0 */
    void (*function)(void *, void *, void *value); /* +0x8 */
    void *argument;                                /* +0x10 */
};

/* derived names: null in the retail game unless something sets it (each
 * user tests it: 0xe6f4c2, 0xe7015e, 0xc74855); slot 2 is handed to the
 * listing of files, slot 6 the description of a kind of file by its
 * extension, or null (0xc7485d, "json") */
class Source00e70120 /* derived name */
{
  public:
    virtual void slot0();                                  /* derived name; not traced */
    virtual void slot1();                                  /* derived name; not traced */
    virtual void *slot2();                                 /* derived name: handed to the listing */
    virtual void slot3();                                  /* derived name; not traced */
    virtual void slot4();                                  /* derived name; not traced */
    virtual void slot5();                                  /* derived name; not traced */
    virtual FileKind00e70120 *kind(const char *extension); /* derived name */
    virtual void slot7();                                  /* derived name; not traced */
    virtual void slot8();                                  /* derived name; not traced */
    virtual void slot9();                                  /* derived name; not traced */
    virtual void slot10();                                 /* derived name; not traced */
    virtual void slot11();                                 /* derived name; not traced */
    virtual void slot12();                                 /* derived name; not traced */
    virtual void slot13();                                 /* derived name; not traced */
    /* slot 14: told of a file written, with a kind of it (FUN_00c727d0:
     * 0x11 for a property's data, 0xc73b15) */
    virtual void written(int kind, const char *path); /* derived name */

    void *unknown8; /* +0x8: not traced */
    /* +0x10: the array the start appends eight callbacks to, its block at
     * +0x10, its count at +0x18, its capacity at +0x1c and its heap at +0x20
     * (0x1c4014 to 0x1c40c7), grown through the owner the block names
     * (0x1c4065 to 0x1c4078) */
    Array05943280<Callback00e70120> callbacks; /* derived name */
};

#endif
