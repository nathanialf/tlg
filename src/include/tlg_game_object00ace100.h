/* src/include/tlg_game_object00ace100.h: a node with a switch in bit 0 of
 * its word at +0x240 (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT00ACE100_H
#define TLG_GAME_OBJECT00ACE100_H

#include "tlg_game_object016b85e0.h"

/* derived names: a node of the class the pointer at 0x593a6c0 holds (its
 * type walked from +0x18, each type's parent at +0), with bit 0 of the word
 * at +0x240 cleared when asked to be on and set otherwise (FUN_00ace100
 * stores it only when it changes, FUN_0048fd50 always) */
class Object00ace100 : public Object016b85e0 /* derived name */
{
  public:
    void setOn(bool on) /* derived name */
    {
        unsigned flags = on ? flags240 & ~1u : flags240 | 1u;
        if (flags240 != flags)
            flags240 = flags;
    }

    /* the same, stored whether it changes or not (one store of the select,
     * `cmovne` at 0x48fe01) */
    void switchOn(int on) /* derived name */
    {
        flags240 = on ? flags240 & ~1u : flags240 | 1u;
    }

  private:
    u8 unknown238[0x8];
    unsigned flags240; /* +0x240 */
};

extern const Type00503fb0 *D_593a6c0; /* derived name: the class of the nodes whose bit is set */

#endif
