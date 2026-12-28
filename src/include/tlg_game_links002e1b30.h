/* src/include/tlg_game_links002e1b30.h: the chains of links by name of the
 * game's world that FUN_002e1b30 walks and FUN_002e14e0 starts (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_LINKS002E1B30_H
#define TLG_GAME_LINKS002E1B30_H

#include "tlg_game_object016a7978.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a79b0.h"
#include "tlg_game_object016c7d08.h"
#include "tlg_game_objectlist.h"

/* derived names: the object at +0x8f0 of the game's world; the object at
 * +0x430 is what the class at 0x16a96d0 holds at +0x598 (read once before
 * its exchange, 0x3fc21a); not traced further */
struct Keeper057c9390 { /* derived name */
    u8 unknown0[0x430];
    Object016b9108 *unknown430; /* +0x430 */
};

struct Object00481ec0; /* tlg_game_soldiers00481ec0.h */
class SimpleAi2Ext;    /* tlg_game_simpleai2ext.h */
class Object016b2930;  /* tlg_game_object016b2930.h: "Ai2Ext" */

struct World057c9390 { /* derived name */
    u8 unknown0[0x10];
    /* +0x10: the components, each put in by its constructor (FUN_00228490: the head at +0x10, the
     * lock at +0x44); the list's own array, at +0x28, is what FUN_00228980 walks
     * (tlg_game_record00228980.h) */
    ObjectList00ce2900<SimpleAi2Ext> components;
    u8 unknown48[0x810];
    /* +0x858, +0x870, +0x888: the components again, one list for each of three exact types
     * (FUN_002210c0 takes one out, 0x2210c0): PlayerAi2Ext's, which FUN_00645500 reads,
     * CondorAi2Ext's, and those of the type D_57d5980 points to */
    Array05943280<Object016b2930 *> entries858;
    Array05943280<Object016b2930 *> entries870;
    Array05943280<Object016b2930 *> entries888;
    u8 unknown8a0[0x8];
    /* +0x8a8: the heap the 1 MiB block of a heap of its own comes from
     * (0xa8ba5c: its slot 4 with 0x100000, 0x20, 1) */
    Owner05943280 *heap8a8;
    u8 unknown8b0[0x8];
    Object016a79b0 *object8b8; /* +0x8b8: its links by name, its lists of names by name */
    u8 unknown8c0[0x8];
    /* +0x8c8: the pulse manager (registered as "Ai2PulseManager"; read by the
     * script's "Ai2PulseManager_" functions, 0x236ccd and 0x236dad) */
    Object016a7978 *pulseManager8c8;
    u8 unknown8d0[0x20];
    Keeper057c9390 *keeper8f0; /* +0x8f0 */
    u8 unknown8f8[0x8];
    Object00481ec0 *soldiers900; /* +0x900: the soldiers (tlg_game_soldiers00481ec0.h) */
};

/* derived name: a component taken out of the list its exact type selects (leaf_002210c0.cpp);
 * called at 0x226418 and 0x134794c */
void FUN_002210c0(World057c9390 *world, Object016b9108 *object); /* derived name */

/* derived names: a walk along the chain of links from a link: whether the
 * names passed are collected, whether the lengths count negative, the value
 * the first name is chosen by, the link */
struct Walk002e1b30 {     /* derived name */
    int collect;          /* +0x0 */
    int negate;           /* +0x4 */
    int value;            /* +0x8 */
    Object016c72b8 *link; /* +0x10 */
};

/* derived name: the length of up to six links of the chain from the walk's
 * link, the names passed collected when asked (leaf_002e1b30.cpp) */
float FUN_002e1b30(const Walk002e1b30 *walk, Array05943280<Name> *names); /* derived name */

/* derived name: the link a name's index names in the world's table, null
 * without the world's object or the name's entry. Out of line in
 * leaf_002e1b30.cpp; the base has no copy of it: the link inlines it
 * (FUN_003bd570's seven lookups, each the whole search, the object read
 * and tested once) */
Object016c72b8 *linkNamed(unsigned index);

/* derived names: a route along the chain of links: from the link at +0x0
 * and the name at +0x8, toward the side at +0xc (the end of each link
 * read at that index; the walk stops at a link whose kind is the side),
 * the names passed collected at +0x30 when +0x14 is set; the link reached,
 * its signed length and its name are kept at +0x18, +0x20 and +0x28 */
struct Route002e24a0 {         /* derived name */
    Object016c72b8 *link;      /* +0x0 */
    Name name;                 /* +0x8 */
    int side;                  /* +0xc */
    int negate;                /* +0x10: read as a float added to the last length */
    int collect;               /* +0x14 */
    float length;              /* +0x18 */
    Object016c72b8 *reached;   /* +0x20 */
    Name reachedName;          /* +0x28 */
    Array05943280<Name> names; /* +0x30 */
};

/* derived name: the walk of a route over at most four links
 * (leaf_002e24a0.cpp): 1 when it reached a link of its side */
int FUN_002e24a0(Route002e24a0 *route);

#endif
