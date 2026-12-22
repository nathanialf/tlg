/* src/include/tlg_game_object016d1dc0.h: the game's command "physics" (game
 * region; docs/TARGETS.md), moved from func_00ce2e60.cpp for its reader
 * FUN_00cd7ee0. Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D1DC0_H
#define TLG_GAME_OBJECT016D1DC0_H

#include "tlg_game_object01388080.h"

/* derived names: the class whose vtable is at 0x16d1dc0
 * (config/vtables.derived.base.txt, stored by FUN_00ce2e60): slots 0 and 1
 * its empty inline destructor's (0x1af750, 0x21a00), slot 2 FUN_013b0f00
 * (not written; it tests its first argument for null). A command: the one
 * object of it is added to the game's commands as "physics" (0xcd86fd,
 * FUN_00c521e0) */
class Object016d1dc0 : public Command05938c40 /* derived name */
{
  public:
    Object016d1dc0() {}

    virtual ~Object016d1dc0() {}

    virtual int run(const char *command); /* derived name; 0x13b0f00 */
};

extern Object016d1dc0 D_5946430; /* func_00ce2e60.cpp */

#endif
