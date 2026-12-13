/* src/include/tlg_game_object016bd6a0.h: the class whose vtable is at 0x16bd6a0 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BD6A0_H
#define TLG_GAME_OBJECT016BD6A0_H

#include "tlg_game_object00c1b7f0.h"

/* derived names: the class whose vtable is at 0x16bd6a0, over the one whose
 * destructor is 0xc1b7f0, with four Names of its own at +0x38 to +0x44.
 * Its complete destructor (FUN_00e0de00, slot 0) stores 0x16bd6b0, releases
 * the Names last to first (`mov eax, [rbx+0x44]; ... shl rax, 5; lock
 * xadd`), then tail-calls the base's destructor; slot 1 (FUN_00e0def0)
 * calls it before operator delete. Registered "BhvInputFeedInstance" (0x48
 * bytes, parent BhvNodeInstance): the Names at +0x40 and +0x44 its
 * registered ones; the others' use is not traced. */
class Object016bd6a0 : public Object00c1b7f0 /* derived name */
{
  public:
    /* inlined in the creator FUN_00e0daa0 (the base's constructor by the
     * link): the base's int, Name and pointer zero, the vptr, then the four
     * Names in one 16-byte store (0xe0dbbf to 0xe0dbda) */
    Object016bd6a0(const Name &name) : Object00c1b7f0(name) {}

    virtual ~Object016bd6a0();

  private:
    Name name38;              /* +0x38 */
    Name name3c;              /* +0x3c */
    Name resolvedSource;      /* +0x40: registered */
    Name resolvedDestination; /* +0x44: registered */
};

#endif
