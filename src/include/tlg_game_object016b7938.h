/* src/include/tlg_game_object016b7938.h: the class whose vtable is at 0x16b7938
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B7938_H
#define TLG_GAME_OBJECT016B7938_H

#include "tlg_game_object016b9108.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_block.h"
#include "tlg_game_object016b7a40.h"
#include "tlg_game_readlock.h"
#include "tlg_game_array01343a80.h"

/* derived names: the class whose vtable is at 0x16b7938
 * (config/vtables.derived.base.txt, stored by FUN_0057cf50 FUN_00bde630 FUN_00bdfe70), derived from
 * Object016b9108: its slots 2 to 4 are the base's, slots 5 to 11 its own (declared; their bodies
 * are not written here).
 * Its own fields are traced only where its destructor FUN_00bdfe70 tears them
 * down (the counted references at +0x68, +0x60, +0x58, the Names at +0x2c, +0x28, the array at +0x88, the record at +0x70) and where its creators build it. */
class Object016b7938 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creators FUN_00bde630 and FUN_0057cf50 after the
     * root's constructor: the vptr, the members (+0x24 0, the 16 bytes from
     * +0x28 zero, -1 at +0x38 and +0x3c, 1.0 at +0x48, the lock's dword at
     * +0x50, +0x54 left as it is, the two arrays with their heaps at +0x80
     * and +0x98), then 0x28 at +0x24 (`mov dword [rbx+0x24], 0x28` at
     * 0xbde809, the last store) */
    Object016b7938(const Name &name)
        : Object016b9108(name), unknown24(0), flags30(0), unknown31(), unknown34(0), startFrame(-1),
          endFrame(-1), duration(0.0f), durFrames(0), speed(1.0f), rootIndex(0), lock50()
    {
        unknown24 = 0x28;
    }

    virtual ~Object016b7938();
    virtual void slot5(); /* derived name; FUN_00c1b340, not traced */
    virtual void slot6(); /* derived name; FUN_00c1b350, not traced */
    /* slot 7, FUN_00be0150: the reference at +0x60 set to the
     * Object016b7a40 FUN_00be0220 finds for the name at +0x28 */
    virtual void slot7(); /* derived name */
    /* slot 8, FUN_00be09c0 (leaf_00be09c0.cpp): under the reader lock at
     * +0x50 the references of the record at +0x70 dropped, the two at +0x58
     * and +0x60 emptied by compare-and-swap, the name at +0x2c emptied */
    virtual void slot8(); /* derived name */
    /* slot 9, FUN_00be0c40: the object for the name at +0x28 found again
     * and handed to slot 10, then held at +0x60, the name at +0x2c made the
     * same; 0 when nothing was done */
    virtual int slot9(void *argument); /* derived name */
    /* slot 10, FUN_00be0e20: given the object slot 9 found; not traced */
    virtual void slot10(void *argument, Object016b7a40 *found); /* derived name */
    virtual void slot11(); /* derived name; FUN_00be0c30, not traced */

  protected:
    int unknown24; /* +0x24: 0x28 from the constructor's body */
    Name name28;   /* +0x28: released by the destructor (`mov eax, [rbx+0x28]; shl 5`) */
    Name name2c;   /* +0x2c: released by the destructor (`mov eax, [rbx+0x2c]; shl 5`) */
    /* +0x30: bit 4 keeps the record at +0x70 empty when FUN_0057d360 fills
     * it (`test byte [r13+0x30], 0x10`); the rest not traced */
    u8 flags30;
    u8 unknown31[0x3];
    int unknown34;
    /* +0x38 to +0x4f: registered (AnimationClip, FUN_00bde850) */
    int startFrame; /* +0x38: -1 from the constructor */
    int endFrame;   /* +0x3c: -1 from the constructor */
    float duration; /* +0x40 */
    int durFrames;  /* +0x44 */
    float speed;    /* +0x48: 1.0 from the constructor */
    int rootIndex;  /* +0x4c */
    /* +0x50: a lock a writer holds by exchanging 0 for 0x10000 and gives
     * back by exchanging it for 0 (FUN_0057d360); taken as a reader by
     * slot 8 (FUN_01331c10, the atomic decrement through the address kept) */
    ReadLock01331c10 lock50;
    u8 unknown54[0x4];
    /* +0x58: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held58;
    /* +0x60: a counted reference another thread may replace (slot 7
     * exchanges it by compare-and-swap), released by the destructor (the
     * pointer cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    AtomicRef0045c470<Object016b9108> held60;
    /* +0x68: a counted reference, released by the destructor (the pointer
     * cleared, `cmp dword [r+8], 0xdeadc0de`, the count dropped) */
    Ref00503fb0<Object016b9108> held68;
    /* +0x70: torn down by the destructor (`lea rdi, [rbx+0x70]; call 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> record70; /* registered AnimationMarker */
    /* +0x88: an array of floats: its block released by the destructor (`mov rax, [rbx+0x88];
     * ... cmp ecx, 0xa`), its heap read by the creators (+0x98, 0x57d0f8) */
    Array01343a80<float> ratios; /* registered */
};

/* derived name: the Object016b7a40 for a name, made through its type's
 * record at 0x58b6458 (`mov rsi, [0x58b6458]` before FUN_00cbc5a0) when
 * it is not found (1,942 bytes, not written; its third argument is zero
 * from slot 7) */
Object016b7a40 *FUN_00be0220(Object016b7938 *self, const Name &name, void *argument);

#endif
