/* src/include/tlg_game_files00e70120.h: the game's file system as the
 * script's directory functions use it (FUN_00e70120, FUN_00e6f430; game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_FILES00E70120_H
#define TLG_GAME_FILES00E70120_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_string01331840.h"

/* derived names: what the file system lists for a pattern: a kind (0, a
 * file) and a name; the rest of its 0x28 bytes is not traced */
struct Entry00e70120 { /* derived name */
    int kind;          /* +0x0 */
    Name name;         /* +0x4 */
    u8 unknown8[0x20]; /* +0x8 */
};

/* derived names: the game's file system, as far as the listing (slot 20:
 * the entries a pattern names appended to an array; its second and last
 * arguments are not traced) */
class Files00e70120 /* derived name */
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
    virtual void slot13(); /* derived name; not traced */
    virtual void slot14(); /* derived name; not traced */
    virtual void slot15(); /* derived name; not traced */
    virtual void slot16(); /* derived name; not traced */
    virtual void slot17(); /* derived name; not traced */
    virtual void slot18(); /* derived name; not traced */
    virtual void slot19(); /* derived name; not traced */
    virtual void list(const char *pattern, int unknown2, Array05943280<Entry00e70120> *entries,
                      void *unknown4); /* derived name */
};

class Source00e70120 /* derived name */
{
  public:
    virtual void slot0();  /* derived name; not traced */
    virtual void slot1();  /* derived name; not traced */
    virtual void *slot2(); /* derived name: handed to the listing */
};

struct Holder00e70120 { /* derived name */
    u8 unknown0[0xb8];
    Source00e70120 *unknownB8; /* +0xb8 */
};

struct Record00e70120 { /* derived name */
    u8 unknown0[0x90];
    Name name90; /* +0x90: the data directory, by its use here */
};

struct Object05938c40 { /* derived name: the game object, seen from here */
    u8 unknown0[0x28];
    Files00e70120 *files; /* +0x28 */
    u8 unknown30[0x8];
    Holder00e70120 *unknown38; /* +0x38 */
    u8 unknown40[0xa8];
    Record00e70120 *unknownE8; /* +0xe8 */
};

extern Object05938c40 *D_5938c40;

#endif
