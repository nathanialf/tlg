/* src/game/anzu/external/ps4/src/gnmx/: a file of the graphics
 * library (derived file name: the executable names only gfxcontext.cpp of them). */
#include "tlg_game_commandbuffer.h"
#include "tlg_game_group0132a670.h"
#include "tlg_game_member01313f00.h"
#include "tlg_types.h"

/* derived names: the calls of a stage's special user data slots, entries of the table of member
 * functions at 0x16c55c0 (called by FUN_0132cb90 at 0x132e0f4, the entry the slot's type times two,
 * one more when its place is in the overflow block: entries 20, 26, 27, 48, 49, 52, 53, 54 and 72).
 * Each writes one value for the slot of the record its first argument indexes: an even entry into
 * the stage's user data registers (the packets are the command buffer's, written in
 * command_buffer.cpp and inlined by the link), an odd one into the overflow block, at the slot's
 * register less 16. */

/* entry 20: the stage's own words, the slot's size of dwords */
void Member01313f00::FUN_0132c370(u32 index, Record0132c450 *record)
{
    const UserDataSlot0132c860 &slot = record->slots[index];
    commands->setUserDataRegion(record->stage, slot.startRegister, record->state->constants,
                                slot.sizeLessOne + 1);
}

/* entry 26: four times the product of the 16-bit values at +0xe560 and +0xe562 */
void Member01313f00::FUN_0132c450(u32 index, Record0132c450 *record)
{
    u32 slot = record->slots[index].startRegister;
    commands->setUserData(record->stage, slot, unknowne560 * unknowne562 * 4);
}

/* entry 27: the same, in the overflow block */
void Member01313f00::FUN_0132c500(u32 index, Record0132c450 *record)
{
    u32 *target = &record->userData[record->slots[index].startRegister - 16u];
    *target = unknowne560 * unknowne562 * 4;
}

/* entry 54: the overflow block itself, when there is one; the slot is read first, as in the
 * entries around it (`mov eax, esi` at 0x132c54f stands above the test of the block) */
void Member01313f00::FUN_0132c540(u32 index, Record0132c450 *record)
{
    u32 slot = record->slots[index].startRegister;
    u32 *userData = record->userData;
    if (userData)
        commands->setPointerInUserData(record->stage, slot, userData);
}

/* entry 52: the pointer at +0xe488 */
void Member01313f00::FUN_0132c5e0(u32 index, Record0132c450 *record)
{
    u32 slot = record->slots[index].startRegister;
    commands->setPointerInUserData(record->stage, slot, unknowne488);
}

/* entry 53: the same, in the overflow block */
void Member01313f00::FUN_0132c680(u32 index, Record0132c450 *record)
{
    const UserDataSlot0132c860 *slot = &record->slots[index];
    u32 *words = record->userData;
    void *value = unknowne488;
    u32 position = slot->startRegister - 16u;
    *reinterpret_cast<void **>(&words[position]) = value;
}

/* entry 72: the pointer at +0xe578 */
void Member01313f00::FUN_0132c6b0(u32 index, Record0132c450 *record)
{
    u32 slot = record->slots[index].startRegister;
    commands->setPointerInUserData(record->stage, slot, unknowne578);
}

/* entry 48: the group at +0xe3e8 brought forward, then its block's address */
void Member01313f00::FUN_0132c750(u32 index, Record0132c450 *record)
{
    u32 slot = record->slots[index].startRegister;
    FUN_0132b6d0(&blocke3e8, 1);
    commands->setPointerInUserData(record->stage, slot, blocke3e8.current);
}

/* entry 49: the same, in the overflow block */
void Member01313f00::FUN_0132c800(u32 index, Record0132c450 *record)
{
    void **target =
        reinterpret_cast<void **>(&record->userData[record->slots[index].startRegister - 16u]);
    FUN_0132b6d0(&blocke3e8, 1);
    *target = blocke3e8.current;
    unknowne55f = true;
}
