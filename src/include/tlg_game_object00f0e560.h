/* src/include/tlg_game_object00f0e560.h: the game's intrusive list entry
 * over the class at 0x16d3670 (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_OBJECT00F0E560_H
#define TLG_GAME_OBJECT00F0E560_H

#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: a handle of the sound runtime, negative for none: taken
 * from the runtime (FUN_00efc210 in leaf_00f0e560.cpp) and given back
 * through its calls (FUN_00efc330; FUN_00ed7e60, FUN_00ed7180 and
 * FUN_00ed5e10 in Object016beae0's releaseSound below), then set to -1. Its
 * destructor is defined, empty, in leaf_00ebf4d0.cpp: the destructor of a
 * class holding one does not see its body elsewhere, so it keeps its own
 * vtable store, as the base's Object013cd310 does (0x13cd310, and last in
 * 0xf0e0b9, 0xf0e419, 0xf0e591, 0xebf55d), the empty call gone after the
 * link. Held by Object013cd310 (+0xc) and by Object016beae0 (+0x28). */
struct SoundHandle /* derived name */
{
    ~SoundHandle();

    int id;
};

/* derived names: the class whose own destructor 0x13cd310 only stores its
 * vtable (0x16d3670, config/vtables.derived.base.txt), defined inline: the
 * destructors of the classes over it store that vtable last. */
class Object013cd310 /* derived name */
{
  public:
    Object013cd310() : unknown8(0) {}

    virtual ~Object013cd310() {}

    /* the handle of the sound runtime, negative for none (`mov edi,
     * [r15+0xc]` at 0xebef82, 0xebe665) */
    int handle() const /* derived name */
    {
        return sound.id;
    }

  protected:
    /* +0x8: 0 when built (0xeb6d22, 0xebbc54, 0xebe5d5), 1 before the
     * entry is deleted (0xeb6cf6, 0xebe648); read and written as a dword
     * by every user found */
    int unknown8;

    SoundHandle sound; /* +0xc */
};

/* derived names: the class whose vtable is at 0x16bedb8 (its slot 109,
 * FUN_013d2860), an entry of an intrusive list: at +0x10 the address of the
 * pointer that points to it (the list's head or the previous entry's next)
 * and at +0x18 the next entry. Its destructor (FUN_00f0e560, slot 0) takes
 * it out, the next entry given this one's back link first (`mov rax,
 * [rdi+0x18]; test; je; mov rcx, [rdi+0x10]; mov [rax+0x10], rcx`), then
 * the pointer that pointed to it given the next, and clears both links
 * (one 16-byte store); slot 1 (FUN_00f0e5a0) does the same before operator
 * delete, the clearing and the base's vtable dropped. */
class Object00f0e560 : public Object013cd310 /* derived name */
{
  public:
    /* no handle yet (`mov dword [r15+0xc], 0xffffffff` after this class's
     * vtable store, 0xebeefe), then entered at the head of the list whose
     * first entry *head is, the old first given this one's next first (`mov
     * rax, [r13]; test; je; mov [rax+0x10], &next18`), the head read again
     * for the next (0xebef24) */
    explicit Object00f0e560(Object00f0e560 **head)
    {
        sound.id = -1;
        if (*head)
            (*head)->link10 = &next18;
        next18 = *head;
        link10 = head;
        *head = this;
    }

    virtual ~Object00f0e560();

  private:
    Object00f0e560 **link10; /* +0x10 */
    Object00f0e560 *next18;  /* +0x18 */
};

/* derived names: the class whose vtable is at 0x16d3650
 * (config/vtables.derived.base.txt, stored by FUN_00ebbba0), derived from
 * Object00f0e560 and adding nothing to its destructor: its destructor
 * (FUN_013cd2a0, slot 0) and its deleting one (FUN_013cd2e0, slot 1) are
 * Object00f0e560's byte for byte, the base's vtable stored first (its own
 * store dead). */
class Object016d3650 : public Object00f0e560 /* derived name */
{
  public:
    virtual ~Object016d3650();
};

/* derived names: the sound runtime's calls on a handle (the first argument
 * an int, `mov edi, [rbx+0xc]`), defined in src/game/sndx/leaf_00ed7980.cpp;
 * what they do is not traced. */
void FUN_00ed7e60(int handle, u32 xfader);
void FUN_00ed7180(int handle);
void FUN_00ed5e10(int handle);

/* derived names: the owner of the entries below, which counts them at +0x84 */
struct Owner016beae0 { /* derived name */
    u8 unknown0[0x84];
    int count84; /* +0x84 */
};

/* derived names: the class whose vtable is at 0x16beae0
 * (config/vtables.derived.base.txt; built by FUN_00eb6be0), an entry of an
 * intrusive list over Object00f0e560 holding a handle of the sound runtime
 * (+0xc, negative for none) and another at +0x28. Its destructor
 * (0xebf4d0; the deleting one 0xebf580, leaf_00ebf4d0.cpp) gives the handle
 * back, tells its owner (+0x20) there is one fewer, then the base takes it
 * out of its list. */
class Object016beae0 : public Object00f0e560 /* derived name */
{
  public:
    /* The one place that builds an entry is FUN_00eb6be0 (0xeb6d07 to
     * 0xeb6d90): after the list's push, this class's vtable, the owner
     * (0xeb6d6b), one 8-byte store of 0xffffffff at +0x28 (0xeb6d6f: no
     * second handle, and a dword 0 at +0x2c joined to it), a dword 0 at
     * +0x30 (0xeb6d73), the owner's count raised (0xeb6d7b), then four
     * single byte stores at +0x34 to +0x37 (0xeb6d81, 0xeb6d86, 0xeb6d8b,
     * 0xeb6d90), the pair's two bytes each on its own. Inferred, not
     * measured in a caller yet: that the three dwords are written ahead of
     * the count and the four bytes behind it, as the base's order has
     * them; the widths of +0x2c and +0x30 are the stores', their
     * signedness is not shown here. */
    Object016beae0(Object00f0e560 **head, Owner016beae0 *owner) : Object00f0e560(head), owner(owner)
    {
        other28.id = -1;
        unknown2c = 0;
        unknown30 = 0;
        owner->count84++;
        unknown34 = -2;
        unknown35[0] = -1;
        unknown35[1] = -1;
        unknown37 = -1;
    }

    virtual ~Object016beae0();

    /* The handle given back when the entry holds one: the second handed
     * back first when it holds that too, each then marked -1, the four
     * bytes at +0x34 reset. One body at two places of the base: the
     * destructor (0xebf4d0) and FUN_00eb6be0 (0xeb6e16 to 0xeb6e59, there
     * from outside the class: inferred from that site that the member is
     * public). The four bytes at +0x34 are a byte, a pair and a byte. The
     * pair is set in one 16-bit store (a two-byte memset), which the byte
     * stores on either side do not join: `mov byte [rbx+0x34], 0xfe; mov
     * word [rbx+0x35], 0xffff; mov byte [rbx+0x37], 0xff`, the same three
     * stores at 0xeb6e4d, 0xeb7095 and 0xebd6a7 (there with another store
     * between the word and the last byte). A three-byte memset puts the
     * last byte before the word (its two stores are unordered); four byte
     * stores become one 32-bit store. */
    void releaseSound() /* derived name */
    {
        if (sound.id >= 0) {
            if (other28.id >= 0) {
                FUN_00ed7e60(sound.id, other28.id);
                other28.id = -1;
            }
            FUN_00ed7180(sound.id);
            FUN_00ed5e10(sound.id);
            sound.id = -1;
            unknown34 = -2;
            memset(unknown35, -1, sizeof(unknown35));
            unknown37 = -1;
        }
    }

  private:
    Owner016beae0 *owner; /* +0x20 */
    SoundHandle other28;  /* +0x28 */
    int unknown2c;        /* +0x2c */
    int unknown30;        /* +0x30 */
    s8 unknown34;         /* +0x34 */
    s8 unknown35[2];      /* +0x35 */
    s8 unknown37;         /* +0x37 */
};

#endif
