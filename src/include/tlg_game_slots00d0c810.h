/* src/include/tlg_game_slots00d0c810.h: up to 32 named slots and the bits
 * of a list of their names (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_SLOTS00D0C810_H
#define TLG_GAME_SLOTS00D0C810_H

#include "tlg_libc.h"
#include "tlg_game_name.h"

/* derived names: up to 32 slots of a name and an int, in two arrays (+0x14,
 * +0x94), the number in use at +0x10 and two masks of the slots (+0x114,
 * +0x118). FUN_00d0c810 sets a slot; it is called from many of the game's
 * units (FUN_0101b840, FUN_0102d160 and on). FUN_00d0c9f0 (bits) is called
 * through the pointers at 0x5814670 (leaf_006e1cc0.cpp) and 0x5945e00
 * (leaf_013668d0.cpp). Neither the slots' meaning nor the owner is traced. */
class Slots00d0c810 /* derived name */
{
  public:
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

    u8 unknown0[0x10];
    unsigned count; /* +0x10 */
    Name names[32]; /* +0x14 */
    int values[32]; /* +0x94 */
    u32 mask114;    /* +0x114: bit 1 of the flags clears the slot's bit */
    u32 mask118;    /* +0x118: bit 0 of the flags sets it */
};

#endif
