/* src/include/tlg_game_guide00b10ec0.h: a guide of the guide sets at
 * 0x5831c40 and the functions the sets hold (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_GUIDE00B10EC0_H
#define TLG_GAME_GUIDE00B10EC0_H

#include "tlg_types.h"

/* derived names: the guide shown for a set. FUN_00b10ec0 stores the
 * addresses of its functions in the table of sets, each followed by a zero
 * 8-byte word: pointers to member functions, the adjustment 0. Those that
 * read the guide read the time at +0x70 (FUN_00b0ffe0, FUN_00b10040) and the
 * int at +0x74 (FUN_00b100c0, FUN_00b10180); the rest leave `this` alone.
 * The conditions' flags are the statics of their files. */
class Guide00b10ec0 /* derived name */
{
  public:
    /* the axes moved for a second (leaf_00b0ffe0.cpp) */
    bool FUN_00b0ffe0();
    bool FUN_00b10040();

    /* the script's answer while the guide is shown (leaf_00b100a0.cpp,
     * leaf_00b10160.cpp) */
    void FUN_00b100a0();
    void FUN_00b100b0();
    bool FUN_00b100c0();
    void FUN_00b10160();
    void FUN_00b10170();
    bool FUN_00b10180();

    bool FUN_00b10220(); /* leaf_00b10220.cpp */
    bool FUN_00b10250();
    bool FUN_00b10280(); /* leaf_00b108b0.cpp */
    bool FUN_00b10510(); /* leaf_00b10510.cpp */
    bool FUN_00b105c0(); /* leaf_00b105c0.cpp */
    bool FUN_00b10610(); /* leaf_00b10510.cpp */
    bool FUN_00b10660();
    bool FUN_00b106c0(); /* leaf_00b106c0.cpp */

    /* leaf_00b108b0.cpp */
    void FUN_00b108b0();
    void FUN_00b108c0();
    bool FUN_00b108d0();
    bool FUN_00b108e0();
    bool FUN_00b10a30();
    bool FUN_00b10bf0();
    void FUN_00b10c10();
    bool FUN_00b10c20();
    bool FUN_00b10d20();
    void FUN_00b10d40();

    bool FUN_00b10d50(); /* leaf_00b10d50.cpp */
    bool FUN_00b10d80(); /* leaf_00b10d80.cpp */

  private:
    u8 unknown0[0x70];
    float elapsed; /* +0x70: FUN_00b0ffe0's and FUN_00b10040's time */
    int unknown74; /* +0x74: handed to the script's "GuideSystem.checkDisp" */
};

/* derived names: the files' flags cleared by the guides' reset
 * (FUN_00b127e0, leaf_00b127e0.cpp), which holds them in line; the same
 * clears as the guide's functions named beside them */
void clearFlag58325e9();  /* FUN_00b100b0's */
void clearFlag58325ea();  /* FUN_00b10170's */
void clearFlag58325eb();  /* leaf_00b10220.cpp */
void clearFlags583260c(); /* leaf_00b10510.cpp */
void clearFlag583262c();  /* FUN_00b108c0's */
void clearFlags583265c(); /* FUN_00b10c10's */
void clearFlags583266d(); /* FUN_00b10d40's */

#endif
