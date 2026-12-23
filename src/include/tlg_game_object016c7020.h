/* src/include/tlg_game_object016c7020.h: the class whose vtable is at
 * 0x16c7020 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C7020_H
#define TLG_GAME_OBJECT016C7020_H

#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_enumeration00e78f90.h"
#include "tlg_game_name.h"

/* derived names: the class whose vtable is at 0x16c7020
 * (config/vtables.derived.base.txt, stored by FUN_001bd010 and 42 other
 * functions that build it inline): the names of a set of flags, one of 32
 * bits each. The vtable holds the two destructors alone. 0x120 bytes. The
 * class has no key function: the unit that builds one emits the vtable and
 * the destructors (leaf_007b0720.cpp). */
class Object016c7020 : public Enumeration00e78f90 /* derived name */
{
  public:
    /* inlined where it is built (FUN_007b0720 at +0x40 of Object016cbe98,
     * FUN_00c18b70 for the global at 0x5937540): the base's three ints, the
     * names cleared (one memset), -1 at +0x114 and 0 at +0x118 (`mov qword
     * [rbx+0x154], rax` with rax 0xffffffff), then the words after the
     * names cleared (a second memset, after the -1 and the 0) */
    Object016c7020() : Enumeration00e78f90(1, sizeof(u32)), mask(-1), mask118(0)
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

    /* the index of the flag a value names, or -1 (enumeration00e78f90.cpp).
     * Read out of line, as scriptKind is: the link inlines it at its calls
     * and the executable keeps no copy of it (FUN_00726360's two loops,
     * made at the unit stage around the call, each hold the search) */
    int indexOf(const int &value) const; /* derived name */

    unsigned size() const /* derived name */
    {
        return count;
    }

    Name names[32]; /* +0x14 */
    int values[32]; /* +0x94: zeros from the constructor */
    /* +0x114: the bits a value read by name may change (FUN_00c781c0,
     * 0xc78b73; FUN_00c727d0, 0xc73591): -1 from the constructor; bit 1 of
     * the flags clears the slot's bit */
    u32 mask;
    u32 mask118; /* +0x118: 0 from the constructor; bit 0 of the flags sets it */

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
};

#endif
