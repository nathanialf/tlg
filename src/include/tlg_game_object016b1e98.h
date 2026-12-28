/* src/include/tlg_game_object016b1e98.h: the class whose vtable is at
 * 0x16b1e98, derived from Object016c81c0 (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B1E98_H
#define TLG_GAME_OBJECT016B1E98_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_creation.h"
#include "tlg_game_list0138c3b0.h"
#include "tlg_game_mutex.h"
#include "tlg_game_node.h"
#include "tlg_game_object016c81c0.h"
#include "tlg_game_part0134af20.h"
#include "tlg_game_object016bdb18.h"

/* derived names: the counted objects the array at +0x220 of the class below
 * refers to; nothing of them is traced but their base (the array's
 * destructor is held in line, one call site of its own) */
class Item016b1e98 : public Object016b9108 /* derived name */
{
};

/* the class whose vtable is at 0x16b1e98 ("SoundTaskManager", over "Task":
 * its registration at 0xa31d25)
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00a43660
 * and its complete destructor FUN_00a43ff0), over Object016c81c0 (0x98
 * bytes). The one object is held by the pointer at 0x5827b50, which the
 * destructor clears (the script functions of leaf_00a44f20.cpp,
 * leaf_00a44f70.cpp, leaf_00a45c20.cpp and leaf_00a45c90.cpp read it through
 * views of their own). The fields are typed from the destructor and from the
 * constructor's stores: the records are Member013455b0 (each built by
 * FUN_013455b0 in the constructor, 16-byte aligned in the object: 0x290,
 * 0x390, 0x5c20); the four at +0x5c20 are built by four calls and released
 * as four, the 128 at +0x390 by a loop. The untraced runs are cleared by the
 * constructor and have no destructor. */
class Object016b1e98 : public Object016c81c0 /* derived name */
{
  public:
    Object016b1e98(const Name &name); /* FUN_00a43660 */
    virtual ~Object016b1e98();
    /* its fourteen script functions registered, then its links made
     * (FUN_00a44ab0, leaf_00a44ab0.cpp; called by FUN_001db8b0) */
    void setUp(); /* derived name */

  private:
    int debugFlagChanged; /* +0x98: set by Sound_SetDebugFlag (0xa44f5b) */
    int debugFlag;        /* +0x9c: Sound_SetDebugFlag's argument */
    Mutex013847e0 mutex;  /* +0xa0: "sndtaskmgrMutex" */
    ObjectList00ce2900<LinkedEntity0138c3b0> listb8;  /* +0xb8: emptied by the constructor */
    ObjectList00ce2900<LinkedEntity0138c3b0> listf0;  /* +0xf0 */
    ObjectList00ce2900<LinkedEntity0138c3b0> list128; /* +0x128 */
    ObjectList00ce2900<LinkedEntity0138c3b0> list160; /* +0x160 */
    ObjectList00ce2900<LinkedEntity0138c3b0> list198; /* +0x198 */
    ObjectList00ce2900<LinkedEntity0138c3b0> list1d0; /* +0x1d0: emptied by the constructor */
    Array01343a80<Ref00503fb0<Object016b9108>> references208; /* +0x208 */
    Array01343a80<Ref00503fb0<Item016b1e98>> items220;        /* +0x220 */
    /* +0x238: the links setUp makes, set by compare-and-swap and linked by
     * reference (FUN_00c633b0) */
    AtomicRef0045c470<Object016bdb18> held238;
    Array01343a80<Ref00503fb0<Object016b9108>> references240; /* +0x240 */
    Array01343a80<Ref00503fb0<Object016b9108>> references258; /* +0x258 */
    Array01343a80<Ref00503fb0<Object016b9108>> references270; /* +0x270 */
    u8 unknown288[0x8];
    Member013455b0 member290;                                 /* +0x290 */
    Array01343a80<Ref00503fb0<Object016b9108>> references340; /* +0x340 */
    Array01343a80<Ref00503fb0<Object016b9108>> references358; /* +0x358 */
    Array01343a80<Ref00503fb0<Object016b9108>> references370; /* +0x370 */
    u8 unknown388[0x8];
    Member013455b0 members390[128]; /* +0x390 */
    char *text;                     /* +0x5b90: the file's bytes (Sound_LoadCSV, FUN_00a45980) */
    char *cursor;                   /* +0x5b98: where the next line is cut from */
    int position;                   /* +0x5ba0: Sound_GetCSV's */
    unsigned size;                  /* +0x5ba4: the file's size */
    /* the strings Sound_GetCSV reads (leaf_00a45c20.cpp) */
    Array01343a80<const char *> strings;     /* +0x5ba8 */
    Ref00503fb0<Object016b9108> held5bc0[5]; /* +0x5bc0 */
    /* emptied to no capacity first by the destructor; 8-byte elements
     * with no destructor (the reallocation's alignment of 8) */
    Array01343a80<u64> values5be8; /* +0x5be8 */
    Array01343a80<u64> values5c00; /* +0x5c00 */
    u8 unknown5c18[0x8];
    Member013455b0 members5c20[4]; /* +0x5c20 */
    u8 unknown5ee0[0x40];
    Lock059458a4 lock5f20; /* +0x5f20: taken at 0xa501ec */
    /* +0x5f28: the object "__SoundFileCache", made by the constructor */
    AtomicRef0045c470<Object016b9108> held5f28;
};

#endif
