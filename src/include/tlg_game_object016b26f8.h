/* src/include/tlg_game_object016b26f8.h: the class whose vtable is at 0x016b26f8 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B26F8_H
#define TLG_GAME_OBJECT016B26F8_H

#include "tlg_game_name.h"
#include "tlg_game_object00c19c80.h"

/* derived names: the class whose vtable is at 0x16b26f8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00a840b0
 * and its complete destructor FUN_00a84240), derived from Object00c19c80:
 * five Names from +0x44. The destructor's body is empty; the Names are
 * released, last first, then the base's destructor 0xc19c80 runs as a tail
 * call. FUN_00a84360, slot 1, is the deleting one. The destructor is the
 * class's key function, so this file emits the vtable. The other members
 * are not traced. */
class Object016b26f8 : public Object00c19c80 /* derived name */
{
  public:
    /* inlined in the creator FUN_00a840b0 (Ai2BhvConditionScript, regs
     * FUN_002370b0 0x23a2e3: 0x58 bytes, over Ai2BhvLuaScript and
     * BhvLuaScript): the base's constructor, the vptr, then the names empty
     * (0xa841b9 to 0xa841d3) */
    Object016b26f8(const Name &name) : Object00c19c80(name) {}

    virtual ~Object016b26f8();

  private:
    Name name44;        /* +0x44 */
    Name runningScript; /* +0x48 */
    Name successScript; /* +0x4c */
    Name failureScript; /* +0x50 */
    Name scriptArg;     /* +0x54 */
};

#endif
