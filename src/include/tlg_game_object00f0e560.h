/* src/include/tlg_game_object00f0e560.h: the game's intrusive list entry
 * over the class at 0x16d3670 (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_OBJECT00F0E560_H
#define TLG_GAME_OBJECT00F0E560_H

#include <stddef.h>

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

    /* +0x8: 0 when built (0xeb6d22, 0xebd59b, 0xebbc54, 0xebe5d5), 1 before
     * the entry is deleted; read and written as a dword by every user
     * found. Public: two functions outside the class write the 1 ahead of
     * the deleting call through slot 1, FUN_00eb6be0 (0xeb6cf6) and
     * FUN_00ebe480 (`mov dword [r15+8], 1; mov rdi, r15; mov rax, [r15];
     * call [rax+8]` at 0xebe648) */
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

/* derived name: the state bits of a handle's instance (FUN_00eb6be0 tests
 * bit 8, `test ah, 1` at 0xeb6e0d, and bit 7, `test al, 0x80` at 0xeb8428);
 * defined in src/game/sndx/leaf_00ed7980.cpp */
int FUN_00ed8100(u32 handle);
/* The bits of that state the report prints; defined in the getter's unit
 * (src/game/sndx/leaf_00ed7980.cpp). */
/* a fact: FUN_00eb6be0's print loops run eleven turns and print bit i of
 * the state each turn (`bt rax, rbx` and `cmp rbx, 0xb` at 0xeb9f5f and
 * 0xeb9f72). Inferred: that the count is a named constant of the getter's
 * unit and its name */
extern const u64 kInstanceStateBits; /* derived name */

/* derived names (its definition's, src/game/sndx/leaf_00ed7980.cpp, which
 * traces it as an instance's variable set by id to a float): FUN_00eb6be0
 * calls it with the entry's handle, the owner's handle, the owner's +0x5c
 * and a float in xmm0 (0xeb8430 to 0xeb8443) and tests its answer's sign
 * (`test eax, eax; jns` at 0xeb8448) */
int FUN_00ed7b50(int handle, u32 resource, u32 id, float value);

/* derived names: the owner of the entries below, which counts them at
 * +0x84: what the registered class "Sound" (Object016ba7c0) points to at
 * +0x48 (0xeb6cca). Its class is not traced. */
struct Owner016beae0 { /* derived name; field names derived */
    u8 unknown0[0x8];
    /* +0x8: set to 1 by FUN_00d56ed0 before the sound lets go of it */
    int done8;
    /* +0xc: its handle of the sound runtime, negative for none (`cmp dword
     * [rbx+0xc], 0; js` at 0xeb6cd3) */
    int handle;
    u8 unknown10[0x10];
    /* +0x20: the ids of the resource's variables, each negative for none: an
     * array of ints indexed by FUN_00eb6250's fifth argument (`mov eax, r8d;
     * cmp dword [rsi+rax*4+0x20], 0; js` at 0xeb6283 to 0xeb628f; FUN_00eb6be0
     * calls it with 0x10 to 0x14, 0xeb99fe to 0xeb9a82: twenty-one elements
     * at least). FUN_00eb6be0 reads three in line, each tested for its sign
     * and handed to FUN_00ed7b50 as the id: +0x38 (`cmp dword [rbx+0x38], 0;
     * js` at 0xeba9e4, `mov edx, [rbx+0x38]` at 0xebaacd), +0x3c (0xebabd7,
     * 0xebac37) and +0x5c (0xeb78c2, 0xeb8437). That those three are
     * elements 6, 7 and 15 of the one array is INFERRED from their type,
     * their use and their place inside the range the indexed read reaches;
     * +0x74, element 21, is tested and handed the same way (`cmp dword
     * [rbx+0x74], 0; js` at 0xebad17, `mov edx, [rbx+0x74]` at 0xebad44):
     * +0x80, element 24, likewise (`cmp dword [rax+0x80], 0; js` at
     * 0xeb8d58, `mov edx, [rax+0x80]` at 0xeb8d9d): twenty-five elements, to
     * the count at +0x84; elements 22 and 23 are not shown by any byte read. */
    int variables20[25];
    int count84; /* +0x84 */
};

static_assert(offsetof(Owner016beae0, variables20) == 0x20 &&
                  offsetof(Owner016beae0, count84) == 0x84,
              "Owner016beae0");

/* derived names: the class whose vtable is at 0x16beae0
 * (config/vtables.derived.base.txt), an entry of an intrusive list over
 * Object00f0e560 holding a handle of the sound runtime (+0xc, negative for
 * none) and another at +0x28. Its destructor (0xebf4d0; the deleting one
 * 0xebf580, leaf_00ebf4d0.cpp) gives the handle back, tells its owner
 * (+0x20) there is one fewer, then the base takes it out of its list.
 * 0x40 bytes: both places that build one ask operator new for that (`mov
 * edi, 0x40` at 0xeb6d07 and at 0xebd57a). */
class Object016beae0 : public Object00f0e560 /* derived name */
{
  public:
    /* Two places of the base build an entry, each in line: FUN_00eb6be0
     * (0xeb6d07 to 0xeb6d90) and FUN_00ebbba0 (0xebd57a to 0xebd617), with
     * the same stores in the same order: after the list's push, this
     * class's vtable, the owner (0xeb6d6b, 0xebd5f2), one 8-byte store of
     * 0xffffffff at +0x28 (0xeb6d6f, 0xebd5f6: no second handle, and a
     * dword 0 at +0x2c joined to it), a dword 0 at +0x30 (0xeb6d73,
     * 0xebd5fa), the owner's count raised (0xeb6d7b, 0xebd602), then four
     * single byte stores at +0x34 to +0x37 (0xeb6d81 to 0xeb6d90, 0xebd608
     * to 0xebd617), the pair's two bytes each on its own. Neither place
     * stores at +0x38. The widths of +0x2c and +0x30 are the stores';
     * their signedness is not shown here. */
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

    /* +0x20: compared from outside the class by FUN_00eb6be0 (0xeb6ce3):
     * public, inferred from that one site; a second outside function that
     * reads it is not found */
    Owner016beae0 *owner;

    SoundHandle other28; /* +0x28 */
    /* +0x2c: written from outside the class by two functions: cleared by
     * FUN_00eb6be0 (0xeb6f5f), set to 2 by FUN_00ebbba0 (`mov dword
     * [r15+0x2c], 2` at 0xebd697): public */
    int unknown2c;

  private:
    int unknown30; /* +0x30 */

  public:
    /* +0x34 to +0x37: written from outside the class by FUN_00eb6be0 where
     * it starts a sound (`mov byte [r14+0x34], 0xfe; mov word [r14+0x35],
     * 0xffff; mov byte [r14+0x37], 0xff` at 0xeb7095 to 0xeb70a1, after
     * the new handle's store and the second handle's -1): public from that
     * site */
    s8 unknown34;    /* +0x34 */
    s8 unknown35[2]; /* +0x35 */
    s8 unknown37;    /* +0x37 */

  private:
    /* +0x38: eight bytes neither building place stores (the last store of
     * each is the byte at +0x37, 0xeb6d90 and 0xebd617); no user is read
     * yet, so no type is claimed */
    u8 unknown38[0x8];
};

static_assert(sizeof(Object016beae0) == 0x40, "Object016beae0");

#endif
