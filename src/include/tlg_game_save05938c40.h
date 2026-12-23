/* src/include/tlg_game_save05938c40.h: the saved game's texts and its user
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_SAVE05938C40_H
#define TLG_GAME_SAVE05938C40_H

#include "tlg_types.h"

/* derived names: the save's texts of a language, 0x18 bytes */
struct SaveCaption { /* derived name */
    const char *title;
    const char *subtitle;
    const char *detail;
};

/* derived names: the table of them, a file read whole
 * ("data_trico/game/savetitle/savetitle.dat"): the texts follow the records,
 * and each record holds its texts' places among them until they are made
 * addresses (0xc36457) */
struct SaveCaptions {         /* derived name */
    u32 tag;                  /* +0x0: "TSDL" (0xc36426) */
    int version;              /* +0x4: 1 (0xc3642e) */
    int count;                /* +0x8 */
    int unknownc;             /* +0xc */
    SaveCaption languages[1]; /* +0x10: one for each language */
};

/* derived names: the object at +0xf50 of the game (0xc3397f, 0x10 bytes): the
 * table and the user the save is of */
struct Save05938c40 { /* derived name */

    Save05938c40()
    {
        unknownc = 0;
        captions = 0;
    }

    /* the user asked for, the save's memory set up and the texts read
     * (func_00c32940.cpp; in line at the one place that calls it, 0xc362ef to
     * 0xc3647b); 0 when it fails */
    int start(); /* derived name */

    SaveCaptions *captions; /* +0x0 */
    int user;               /* +0x8: set where the user is asked for (-1 first, 0xc362fa) */
    int unknownc;
};

/* derived name: the image (0xffff8 bytes) written to the user's save memory
 * (leaf_00d45b60.cpp) */
void FUN_00d45b60(Save05938c40 *self, const void *save);

#endif
