/* src/include/tlg_game_entry009683f0.h: an entry of the list at +0x50 of
 * Object016b1208 (leaf_009683f0.cpp, leaf_0092d740.cpp) (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_ENTRY009683F0_H
#define TLG_GAME_ENTRY009683F0_H

#include "tlg_types.h"
#include "tlg_game_array.h"

/* derived name: 64 bytes copied whole from an entry's subject to its node
 * (FUN_0092dbc0: two 32-byte moves); a matrix by its size, not traced */
struct Mat0092dbc0 { /* derived name */
    float m[16];
};

/* derived names: the object an entry follows (+0x30): bit 0 of the byte
 * at +0x24 and bit 1 of +0x274 say whether it is ready (FUN_0092da90); its
 * transform at +0xb0; bit 1 of +0x20 set by FUN_0092dbc0; the entry's
 * listeners are handed its member at +0x70 */
struct Subject0092da90 { /* derived name */
    u8 unknown0[0x20];
    u32 flags20; /* +0x20 */
    u8 flags24;  /* +0x24 */
    u8 unknown25[0x4b];
    u8 state70[0x40];      /* +0x70 */
    Mat0092dbc0 transform; /* +0xb0 */
    u8 unknownf0[0x184];
    u8 flags274; /* +0x274 */
};

/* derived names: what the record below holds at +0x18: a word of 8 bytes
 * at +0x10, zero when there is nothing to start (slot 11 of the class at
 * 0x16b1208, `cmp qword [rcx+0x10], 0` at 0x968308); not traced */
struct Data009681e0 { /* derived name */
    u8 unknown0[0x10];
    void *unknown10; /* +0x10 */
};

/* derived names: the record at +0x38 of an entry: bit 0 of +0x10 toggled
 * by FUN_0092dbc0, the id the entry waits for at +0x14 */
struct Source0092da90 { /* derived name */
    u8 unknown0[0x10];
    u32 flags10;        /* +0x10 */
    int id;             /* +0x14 */
    Data009681e0 *data; /* +0x18 */
};

/* derived name: the object at +0x98 of an entry whose slot 2 says (1)
 * that the entry is held (FUN_0092dbc0) */
class Check0092dbc0 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
    virtual int isHeld(); /* derived name */
};

/* derived names: the listeners an entry calls with its subject's state and
 * the time step (+0xa0 and each of the array at +0xa8: slot 0) */
class Listener0092da90 /* derived name */
{
  public:
    virtual void update(void *state, int value, float step); /* derived name */
};

/* derived names: the objects of the array at +0xc0, whose slot 0 is given
 * the address of an int (FUN_0092dbc0); not traced */
class Notified0092dbc0 /* derived name */
{
  public:
    virtual void notify(int *value); /* derived name */
};

/* derived names: the object at +0xd8, slot 1 called with the subject's
 * state and the time step */
class Follower0092da90 /* derived name */
{
  public:
    virtual void slot0();                         /* derived name; not traced */
    virtual void update(void *state, float step); /* derived name */
};

/* derived names: the node at +0x40 of an entry: its flags at +0x38 (bit 0
 * set by FUN_0092d740 before and after FUN_00d24260 empties it); the
 * rest is not traced */
struct Node0092d740 { /* derived name */
    u8 unknown0[0x38];
    int flags38; /* +0x38 */
    u8 unknown3c[0x174];
    Mat0092dbc0 transform; /* +0x1b0: the subject's, copied by FUN_0092dbc0 */
};

/* derived names: the objects an entry holds at +0x68: slot 1 is called on
 * each, last first; not traced */
class Item0092d740 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
};

/* derived names: one 0x100-byte entry of Object016b1208's list at +0x50
 * (leaf_009683f0.cpp): the node at +0x40, the objects at +0x68 and their
 * count at +0x70, an int at +0xe0, the flags at +0xe4 (bit 5 once stopped,
 * bits 0 to 3 cleared on the way) and an int at +0xf0 */
struct Entry009683f0 { /* derived name */
    u8 unknown0[0x30];
    Subject0092da90 *subject; /* +0x30 */
    Source0092da90 *source;   /* +0x38 */
    Node0092d740 *node;       /* +0x40 */
    u8 unknown48[0x20];
    Item0092d740 **items; /* +0x68 */
    u32 count;            /* +0x70 */
    u8 unknown74[0x24];
    Check0092dbc0 *check;                        /* +0x98 */
    Listener0092da90 *listener;                  /* +0xa0 */
    Array05943280<Listener0092da90 *> listeners; /* +0xa8 */
    Array05943280<Notified0092dbc0 *> notified;  /* +0xc0 */
    Follower0092da90 *follower;                  /* +0xd8 */
    int unknowne0;                               /* +0xe0 */
    u32 flags;                                   /* +0xe4 */
    int unknowne8;                               /* +0xe8 */
    int unknownec;                               /* +0xec */
    int unknownf0;                               /* +0xf0: the id FUN_0092da90 waits for */
    int pending;                                 /* +0xf4 */
    u8 unknownf8[0x8];
};

int FUN_0092da90(Entry009683f0 *entry, float step); /* derived name */
void FUN_0092dbc0(Entry009683f0 *entry);            /* derived name */

#endif
