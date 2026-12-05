/* src/include/tlg_game_object016b3b08.h: the class whose vtable is at
 * 0x16b3b08 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B3B08_H
#define TLG_GAME_OBJECT016B3B08_H

#include "tlg_game_object016cb108.h"
#include "tlg_game_node.h"

/* derived names: the class whose vtable is at 0x16b3b08
 * (config/vtables.derived.base.txt, stored by FUN_00ad8d30 FUN_00ad8ef0), derived from
 * Object016cb108 (its constructor FUN_00ad8d30 calls FUN_013589f0; the
 * base-object destructor 0x1358d70 ends this one's), 0x188 bytes, so this
 * class's own fields start at +0x188.
 * Its own fields are traced only where its destructor FUN_00ad8ef0 tears them
 * down (the counted references at +0x1b0, +0x190, the Names at +0x1a4, +0x198); the rest are not traced. */
/* derived names: a class between Object016cb108 and Object016b3b08: its
 * word at +0x188 is stored before Object016b3b08's vptr (`mov dword
 * [rbx+0x188], 0` ahead of `mov [rbx], rax` at 0xad8d6c), so it is made by
 * a base's constructor; its own vtable store is overwritten and dropped */
class Base016b3b08 : public Object016cb108 /* derived name */
{
  public:
    Base016b3b08(const Name &name) : Object016cb108(name), unknown188(0) {}

  private:
    int unknown188; /* +0x188: zero */
};

class Object016b3b08 : public Base016b3b08 /* derived name */
{
  public:
    Object016b3b08(const Name &name); /* FUN_00ad8d30 */
    virtual ~Object016b3b08();

  private:
    u8 unknown18c[0x4];
    /* +0x190: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held190;
    Name name198;   /* +0x198: released by the destructor (`mov eax, [rbx+0x198]; shl 5`) */
    int unknown19c; /* +0x19c: zero */
    int unknown1a0; /* +0x1a0: zero */
    Name name1a4;   /* +0x1a4: released by the destructor (`mov eax, [rbx+0x1a4]; shl 5`) */
    int unknown1a8; /* +0x1a8: zero */
    u8 unknown1ac[0x4];
    /* +0x1b0: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held1b0;
};

#endif
