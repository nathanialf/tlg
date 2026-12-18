/* src/include/tlg_game_hook00c1b410.h: the hooks run around a step of the
 * state machine and the map that keeps their lists under a type's name
 * (game region; docs/TARGETS.md), moved out of leaf_00c1b410.cpp. Every
 * name here is derived. */
#ifndef TLG_GAME_HOOK00C1B410_H
#define TLG_GAME_HOOK00C1B410_H

#include "tlg_game_array.h"
#include "tlg_game_creation.h"
#include "tlg_game_object00c19c80.h"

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

/* derived names: an entry of the map below: the name it is kept under,
 * the name's hash, the list and the next entry of the bucket (FUN_01343380:
 * `cmp [r12+8], r8d`, `mov rcx, [r12+0x10]`, `mov rax, [r12+0x18]`) */
struct HookEntry00c1b410 { /* derived name */
    const char *name;
    u32 hash;                /* +0x8 */
    HookList00c1b410 *list;  /* +0x10 */
    HookEntry00c1b410 *next; /* +0x18 */
};

/* derived names: the hooks' lists by a type's name: 128 buckets by the
 * name's lookup3 hash under a lock at +0x0 (taken to move a found entry to
 * its bucket's head), the count at +0x408 */
class HookMap00c1b410 /* derived name */
{
  public:
    Lock059458a4 lock;
    HookEntry00c1b410 *buckets[128]; /* +0x8 */
    u32 count;                       /* +0x408 */
};

/* derived name: FUN_01343380 finds the list kept under a string, true
 * when found */
bool FUN_01343380(HookMap00c1b410 *map, const char *key, HookList00c1b410 **list);

#endif
