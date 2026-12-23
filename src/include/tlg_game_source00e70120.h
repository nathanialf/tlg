/* src/include/tlg_game_source00e70120.h: what the resource manager holds at
 * +0xb8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_SOURCE00E70120_H
#define TLG_GAME_SOURCE00E70120_H

#include "tlg_types.h"

/* derived names: a kind of file as the source describes it; the int at
 * +0x1c goes into the head of a file of the kind (0xc74889) */
struct FileKind00e70120 { /* derived name */
    u8 unknown0[0x1c];
    int version; /* +0x1c: derived name */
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
};

#endif
