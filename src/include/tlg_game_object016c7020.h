/* src/include/tlg_game_object016c7020.h: the class whose vtable is at
 * 0x16c7020 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C7020_H
#define TLG_GAME_OBJECT016C7020_H

#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_name.h"

/* derived names: the three ints at +0x8 to +0x10, a non-polymorphic base
 * class: every inline build stores 1, 4 and 0 apart and ahead of the
 * class's vptr (0x7b0871 to 0x7b087f before 0x7b088d; 0xc18b80 to 0xc18ba2
 * before 0xc18caf); as the class's own members after its vptr the first two
 * are joined into one 8-byte store. What they hold is not traced. */
struct Base016c7020 /* derived name */
{
    Base016c7020() : unknown8(1), unknownc(4), count(0) {}

    int unknown8;   /* +0x8 */
    int unknownc;   /* +0xc */
    unsigned count; /* +0x10: the slots in use */
};

/* derived names: the class whose vtable is at 0x16c7020
 * (config/vtables.derived.base.txt, stored by FUN_001bd010 and 42 other
 * functions that build it inline): 32 names from +0x14. Its slots 2 and 3
 * are pure (zero in the vtable, relocated at load), 4 and 5 point at
 * 0x1af750 and 0x21a00. 0x120 bytes. The class has no key function: the
 * unit that builds one emits the vtable and the destructors
 * (leaf_007b0720.cpp). */
class Object016c7020 : public Base016c7020 /* derived name */
{
  public:
    /* inlined where it is built (FUN_007b0720 at +0x40 of Object016cbe98,
     * FUN_00c18b70 for the global at 0x5937540): the base's three ints, the
     * names cleared (one memset), -1 at +0x114 and 0 at +0x118 (`mov qword
     * [rbx+0x154], rax` with rax 0xffffffff), then the words after the
     * names cleared (a second memset, after the -1 and the 0) */
    Object016c7020() : mask114(-1), mask118(0)
    {
        for (int i = 0; i < 32; ++i)
            values[i] = 0;
    }

    /* inline: its body is held by the destructors of the classes that
     * hold one (FUN_0136e990 at +0x40), and its own two sit with the inline
     * functions (the deleting one, FUN_01343010, holds the body); the names
     * are released from the last down */
    virtual ~Object016c7020() {}

    /* FUN_00d0c810 sets a slot (called directly from many of the game's
     * units, and by the type registrations that fill a static one with
     * the named bits of a field, FUN_00be1050 and on); FUN_00d0c9f0 (bits)
     * is called through the pointers at 0x5814670 (leaf_006e1cc0.cpp) and
     * 0x5945e00 (leaf_013668d0.cpp). This was Slots00d0c810, a second model
     * of the same object (its first 0x10 bytes untraced). */
    void set(const Name &name, unsigned index, u32 flags, int value);
    u32 bits(const char *list) const;

    unsigned size() const /* derived name */
    {
        return count;
    }

  private:
    /* the bit of the slot whose name is the text of the length given set
     * in bits, nothing for none: the slots in use walked, an empty one
     * skipped, the length compared before the characters (strlen's result
     * taken as 32 bits: `and rax, rcx` with 0xffffffff at 0xd0caea) */
    void addBit(u32 &bits, const char *start, size_t length) const /* derived name */
    {
        for (unsigned i = 0; i < count; ++i) {
            if (names[i].index == 0)
                continue;
            const char *string = names[i].string();
            const unsigned size = strlen(string);
            if (size == length && strncmp(start, string, length) == 0) {
                bits |= 1u << i;
                return;
            }
        }
    }

    void setName(unsigned index, Name name)
    {
        names[index] = name;
    }

    Name names[32]; /* +0x14 */
    int values[32]; /* +0x94: zeros from the constructor */
    u32 mask114;    /* +0x114: -1 from the constructor; bit 1 of the flags clears the slot's bit */
    u32 mask118;    /* +0x118: 0 from the constructor; bit 0 of the flags sets it */
};

#endif
