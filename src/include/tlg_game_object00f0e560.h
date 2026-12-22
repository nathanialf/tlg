/* src/include/tlg_game_object00f0e560.h: the game's intrusive list entry
 * over the class at 0x16d3670 (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_OBJECT00F0E560_H
#define TLG_GAME_OBJECT00F0E560_H

#include "tlg_types.h"

/* derived names: a handle of the sound runtime, negative for none: taken
 * from the runtime (FUN_00efc210 in leaf_00f0e560.cpp) and given back
 * through its calls (FUN_00efc330; FUN_00ed7e60, FUN_00ed7180 and
 * FUN_00ed5e10 in leaf_00ebf4d0.cpp), then set to -1. Its destructor is
 * defined, empty, in leaf_00ebf4d0.cpp: the destructor of a class holding
 * one does not see its body elsewhere, so it keeps its own vtable store, as
 * the base's Object013cd310 does (0x13cd310, and last in 0xf0e0b9, 0xf0e419,
 * 0xf0e591, 0xebf55d), the empty call gone after the link. Held by
 * Object013cd310 (+0xc) and by Object016beae0 (+0x28). */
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

#endif
