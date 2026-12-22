/* src/include/tlg_game_hook00c1b410.h: the hooks run around a step of the
 * state machine and the map that keeps their lists under a type's name
 * (game region; docs/TARGETS.md), moved out of leaf_00c1b410.cpp. Every
 * name here is derived. */
#ifndef TLG_GAME_HOOK00C1B410_H
#define TLG_GAME_HOOK00C1B410_H

#include "tlg_game_array.h"
#include "tlg_game_creation.h"
#include "tlg_game_object00c19c80.h"
#include "tlg_game_table00205f60.h"

/* derived names: what is told of a step's run: slot 3 before it, slot 4
 * after it, each given the holder, the step and its state (`call [rax+0x18]`
 * at 0xc1b4c7, `call [rax+0x20]` at 0xc1b634) */
class Hook00c1b410 /* derived name */
{
  public:
    virtual ~Hook00c1b410();
    virtual void slot2(); /* derived name; not traced */
    virtual void before(Holder00c19e60 *holder, Object016b9108 *step,
                        Item0138e140 *state); /* derived name */
    virtual void after(Holder00c19e60 *holder, Object016b9108 *step,
                       Item0138e140 *state); /* derived name */
};

typedef Array05943280<Hook00c1b410 *> HookList00c1b410; /* derived name */

/* derived names: the hooks' lists by a type's name: the locked table of 128
 * buckets (the count at +0x408: `cmp dword [r15+0x408], 0` at 0x13433b3);
 * its find is FUN_01343380 (leaf_01343380.cpp), the one of every table of
 * pointers, so the lists are kept as plain pointers */
class HookMap00c1b410 : public Table00205f60<void *, 128> /* derived name */
{
};

#endif
