/* src/include/tlg_game_object016b6a28.h: the class whose vtable is at
 * 0x16b6a28 (game region; docs/TARGETS.md), registered "SoundTagSet". Names
 * are derived but where the registration gives them. */
#ifndef TLG_GAME_OBJECT016B6A28_H
#define TLG_GAME_OBJECT016B6A28_H

#include "tlg_game_base016cbbf8.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16b6a28
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00b55320
 * and its complete destructor FUN_00b554d0), over the root class (slots 3
 * and 4 the root's empty bodies), and the link Base016d2068 at +0x28 (the
 * creator clears +0x28 to +0x38 after the root's constructor, 0xb55444, and
 * FUN_00a51240 puts the object in its list through it, `add rax, -0x28` at
 * 0xa513b5): six names from
 * +0x48 (+0x54 not one), a counted reference at +0x68 set by
 * compare-and-swap and an int at +0x38. The destructor, while the int is
 * set: the scene node the name at +0x50 names (when it has one) gives the
 * object at +0x68 up as its child under the world's write lock, the
 * reference is emptied by compare-and-swap and the int cleared; then the
 * members are released and the root's destructor inlined. FUN_00b558f0,
 * slot 1, is the deleting one. The destructor is the class's key function,
 * so leaf_00b554d0.cpp emits the vtable; the other slots are not traced.
 * Registered as "SoundTagSet" (regs.txt: type record 0x58340a8, 0x78
 * bytes; the fields named below). */
class Object016b6a28 : public Object016b9108, public Base016d2068 /* derived name */
{
  public:
    /* defined in leaf_00b55320.cpp, inlined in the creator FUN_00b55320
     * after the root's (0xcb6310): the link at +0x28 (one 16-byte store of
     * zero BEFORE the vptr, 0xb55444), the vptr, the fields (flags 7), then
     * the object handed to the game's sounds when there are any
     * (0xb5544a..0xb55489) */
    Object016b6a28(const Name &name);

    virtual ~Object016b6a28();
    virtual void slot5(); /* derived name */
    virtual void slot6(); /* derived name */

  private:
    int posted; /* +0x38: "posted" */
    u8 unknown3c[0x4];
    u64 unknown40;                             /* +0x40: not traced */
    Name parentGroupName;                      /* +0x48: "parentGroupName" */
    Name parentCommand;                        /* +0x4c: "parent_command" */
    Name node50;                               /* +0x50: the scene node's name */
    unsigned flags;                            /* +0x54: "flags" */
    Name file;                                 /* +0x58: "file" */
    Name request;                              /* +0x5c: "request" */
    Name tagName;                              /* +0x60: "tagname" */
    AtomicRef0045c470<Object016b9108> child68; /* +0x68: "SoundTag" */
    int forceAway;                             /* +0x70: "force_away" */
};

#endif
